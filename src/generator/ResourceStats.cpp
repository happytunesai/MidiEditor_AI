#include "ResourceStats.h"

#include <QHash>
#include <QHostAddress>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>

#include <algorithm>

namespace ResourceStats {

namespace {

QString adapterFrom(const QString &high, const QString &low) {
    bool okHigh = false;
    bool okLow = false;
    const quint32 h = high.toUInt(&okHigh, 16);
    const quint32 l = low.toUInt(&okLow, 16);
    return okHigh && okLow ? adapterKey(h, l) : QString();
}

} // namespace

EngineInstance parseEngine(const QString &instance) {
    static const QRegularExpression re(QStringLiteral(
        "^pid_(\\d+)_luid_0x([0-9a-fA-F]+)_0x([0-9a-fA-F]+)_phys_\\d+_eng_(\\d+)_engtype_(.*)$"));
    EngineInstance out;
    const QRegularExpressionMatch m = re.match(instance);
    if (!m.hasMatch()) {
        return out;
    }
    out.pid = m.captured(1).toUInt();
    out.adapter = adapterFrom(m.captured(2), m.captured(3));
    out.engine = m.captured(4).toInt();
    out.type = m.captured(5);
    out.ok = !out.adapter.isEmpty();
    return out;
}

MemoryInstance parseMemory(const QString &instance) {
    static const QRegularExpression re(QStringLiteral(
        "^(?:pid_(\\d+)_)?luid_0x([0-9a-fA-F]+)_0x([0-9a-fA-F]+)_phys_\\d+$"));
    MemoryInstance out;
    const QRegularExpressionMatch m = re.match(instance);
    if (!m.hasMatch()) {
        return out;
    }
    out.pid = m.captured(1).toUInt();
    out.adapter = adapterFrom(m.captured(2), m.captured(3));
    out.ok = !out.adapter.isEmpty();
    return out;
}

QString adapterKey(quint32 highPart, quint32 lowPart) {
    return QStringLiteral("0x%1_0x%2")
        .arg(highPart, 8, 16, QLatin1Char('0'))
        .arg(lowPart, 8, 16, QLatin1Char('0'));
}

double gpuUtilization(const QList<EngineValue> &values, const QString &adapter,
                      const QSet<quint32> &pids, QString *busiestType) {
    // An engine is shared by all processes: its load is their sum.
    QHash<QString, double> load;
    QHash<QString, QString> typeOf;
    for (const EngineValue &v : values) {
        if (!v.instance.ok || (!adapter.isEmpty() && v.instance.adapter != adapter)
            || (!pids.isEmpty() && !pids.contains(v.instance.pid))) {
            continue;
        }
        const QString engine = v.instance.adapter + QLatin1Char('#') + QString::number(v.instance.engine);
        load[engine] += std::max(0.0, v.percent);
        typeOf.insert(engine, v.instance.type);
    }
    double best = 0.0;
    QString type;
    for (auto it = load.constBegin(); it != load.constEnd(); ++it) {
        const double value = std::min(100.0, it.value());
        if (value > best) {
            best = value;
            type = typeOf.value(it.key());
        }
    }
    if (busiestType) *busiestType = type;
    return best;
}

QString engineLabel(const QString &type) {
    if (type.compare(QLatin1String("Cuda"), Qt::CaseInsensitive) == 0) {
        return QStringLiteral("CUDA");
    }
    QString label = type;
    label.replace(QLatin1Char('_'), QLatin1Char(' '));
    return label;
}

bool isLocalHost(const QString &host) {
    const QString h = host.trimmed().toLower();
    if (h.isEmpty()) return false;
    if (h == QLatin1String("localhost") || h.endsWith(QLatin1String(".localhost"))) return true;
    const QHostAddress address(h);
    return !address.isNull()
        && (address.isLoopback() || address == QHostAddress(QHostAddress::AnyIPv4)
            || address == QHostAddress(QHostAddress::AnyIPv6));
}

int localPort(const QUrl &url) {
    if (!url.isValid() || !isLocalHost(url.host())) {
        return -1;
    }
    const int port = url.port();
    if (port > 0) return port;
    return url.scheme().compare(QLatin1String("https"), Qt::CaseInsensitive) == 0 ? 443 : 80;
}

QString formatBytes(qint64 bytes) {
    constexpr double kMiB = 1024.0 * 1024.0;
    constexpr double kGiB = kMiB * 1024.0;
    const double b = static_cast<double>(std::max<qint64>(0, bytes));
    if (b >= kGiB) {
        return QStringLiteral("%1 GB").arg(b / kGiB, 0, 'f', 1);
    }
    return QStringLiteral("%1 MB").arg(qRound64(b / kMiB));
}

QList<LoadedModel> parseOllamaPs(const QByteArray &json, bool *ok) {
    QList<LoadedModel> out;
    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson(json, &error);
    const bool valid = error.error == QJsonParseError::NoError && doc.isObject()
                       && doc.object().value(QStringLiteral("models")).isArray();
    if (ok) *ok = valid;
    if (!valid) return out;
    for (const QJsonValue &value : doc.object().value(QStringLiteral("models")).toArray()) {
        const QJsonObject o = value.toObject();
        LoadedModel model;
        model.name = o.value(QStringLiteral("name")).toString();
        if (model.name.isEmpty()) model.name = o.value(QStringLiteral("model")).toString();
        model.size = static_cast<qint64>(o.value(QStringLiteral("size")).toDouble());
        model.vram = static_cast<qint64>(o.value(QStringLiteral("size_vram")).toDouble());
        if (!model.name.isEmpty()) out << model;
    }
    return out;
}

QUrl ollamaRoot(const QUrl &baseUrl) {
    QUrl root = baseUrl;
    QString path = root.path();
    while (path.endsWith(QLatin1Char('/'))) path.chop(1);
    if (path.endsWith(QLatin1String("/v1"))) path.chop(3);
    root.setPath(path);
    root.setQuery(QString());
    root.setFragment(QString());
    return root;
}

} // namespace ResourceStats
