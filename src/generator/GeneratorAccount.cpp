#include "GeneratorAccount.h"

#include "GradioClient.h"

#include "../AppPaths.h"
#include "../ai/HuggingFace.h"
#include "../ai/ProviderProfileStore.h"

#include <QCoreApplication>
#include <QSettings>
#include <QStringList>
#include <QUrl>

namespace {

const QString kSharedProfile = QStringLiteral("Generator/token_profile");
const QString kSharedProvider = QStringLiteral("Generator/token_provider");

// The translation context of this unit's texts (a namespace has no tr() of its
// own; Q_DECLARE_TR_FUNCTIONS also tells lupdate the context).
struct Tr {
    Q_DECLARE_TR_FUNCTIONS(GeneratorAccount)
};

// A usable token of a profile that can share it; empty otherwise.
QString profileToken(const QString &name) {
    bool ok = false;
    const ProviderProfileStore::Profile profile = ProviderProfileStore::load(name, &ok);
    const QString key = ProviderProfileStore::apiKeyFor(name).trimmed();
    return ok && GeneratorAccount::canShare(profile.baseUrl) && key.startsWith(QLatin1String("hf_"))
        ? key : QString();
}

// The usable token kept for the Hugging Face provider of MidiPilot; empty otherwise.
QString providerToken() {
    const QString key = AppPaths::settings()
                            ->value(QStringLiteral("AI/api_key/") + HuggingFace::providerId())
                            .toString().trimmed();
    return key.startsWith(QLatin1String("hf_")) ? key : QString();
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
    s->remove(kSharedProvider);   // one choice: a profile or the provider entry
    if (name.isEmpty()) {
        s->remove(kSharedProfile);
    } else {
        s->setValue(kSharedProfile, name);
    }
}

bool GeneratorAccount::hasProviderToken() {
    return !providerToken().isEmpty();
}

bool GeneratorAccount::providerShared() {
    return HuggingFace::isProvider(AppPaths::settings()->value(kSharedProvider).toString());
}

void GeneratorAccount::shareProvider() {
    auto s = AppPaths::settings();
    s->remove(kSharedProfile);
    s->setValue(kSharedProvider, HuggingFace::providerId());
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
    // Only the profile or the provider entry the user chose. A key that was
    // entered for MidiPilot is never handed to the Space servers on its own:
    // without the choice the runs are anonymous, whatever other Hugging Face
    // connections exist.
    if (providerShared()) {
        const QString key = providerToken();
        if (!key.isEmpty() && source) {
            *source = HuggingFace::displayName();
        }
        return key;
    }
    const QString shared = sharedProfile();
    if (shared.isEmpty()) {
        return QString();
    }
    const QString key = profileToken(shared);
    if (!key.isEmpty() && source) {
        *source = Tr::tr("profile \"%1\", shared").arg(shared);
    }
    return key;
}
