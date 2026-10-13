#include "GeneratorAccount.h"

#include "GradioClient.h"

#include "../AppPaths.h"
#include "../ai/ProviderProfileStore.h"

#include <QCoreApplication>
#include <QSettings>
#include <QStringList>
#include <QUrl>

namespace {

const QString kSharedProfile = QStringLiteral("Generator/token_profile");

QString tr(const char *text) {
    return QCoreApplication::translate("GeneratorAccount", text);
}

// A usable token of a profile that can share it; empty otherwise.
QString profileToken(const QString &name) {
    bool ok = false;
    const ProviderProfileStore::Profile profile = ProviderProfileStore::load(name, &ok);
    const QString key = ProviderProfileStore::apiKeyFor(name).trimmed();
    return ok && GeneratorAccount::canShare(profile.baseUrl) && key.startsWith(QLatin1String("hf_"))
        ? key : QString();
}

} // namespace

bool GeneratorAccount::canShare(const QString &baseUrl) {
    const QString url = baseUrl.trimmed();
    return !url.isEmpty() && GradioClient::isHuggingFaceHost(QUrl::fromUserInput(url));
}

QString GeneratorAccount::sharedProfile() {
    return AppPaths::settings()->value(kSharedProfile).toString();
}

void GeneratorAccount::setSharedProfile(const QString &name) {
    auto s = AppPaths::settings();
    if (name.isEmpty()) {
        s->remove(kSharedProfile);
    } else {
        s->setValue(kSharedProfile, name);
    }
}

QStringList GeneratorAccount::candidateProfiles() {
    QStringList out;
    for (const QString &name : ProviderProfileStore::profileNames()) {
        if (!profileToken(name).isEmpty()) {
            out << name;
        }
    }
    return out;
}

QString GeneratorAccount::token(QString *source) {
    const QString shared = sharedProfile();
    if (!shared.isEmpty()) {
        const QString key = profileToken(shared);
        if (!key.isEmpty()) {
            if (source) *source = tr("profile \"%1\", shared").arg(shared);
            return key;
        }
    }
    auto s = AppPaths::settings();
    if (s->value(QStringLiteral("AI/provider")).toString() == QLatin1String("custom")
        && canShare(s->value(QStringLiteral("AI/api_base_url")).toString())) {
        const QString key = s->value(QStringLiteral("AI/api_key")).toString().trimmed();
        if (key.startsWith(QLatin1String("hf_"))) {
            if (source) *source = tr("MidiPilot's active connection");
            return key;
        }
    }
    const QStringList candidates = candidateProfiles();
    if (!candidates.isEmpty()) {
        if (source) *source = tr("profile \"%1\"").arg(candidates.first());
        return profileToken(candidates.first());
    }
    return QString();
}
