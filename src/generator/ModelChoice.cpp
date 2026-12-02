#include "ModelChoice.h"

#include "../AppPaths.h"

#include <QCoreApplication>
#include <QSettings>

namespace {

// The translation context of this unit's texts (a namespace has no tr() of its
// own; Q_DECLARE_TR_FUNCTIONS also tells lupdate the context).
struct Tr {
    Q_DECLARE_TR_FUNCTIONS(ModelChoice)
};

QString settingsKey(ModelChoice::Purpose purpose) {
    return purpose == ModelChoice::Purpose::Build ? QStringLiteral("Generator/song_midi_model")
                                                  : QStringLiteral("Generator/model");
}

struct Held {
    bool reported = false;
    QString model;
};

Held &held(ModelChoice::Purpose purpose) {
    static Held generate, build;
    return purpose == ModelChoice::Purpose::Build ? build : generate;
}

// An Orpheus model, judged like OrpheusBackend::isOrpheusModel but against a
// given list of installed models (so the decision can be made - and tested -
// without looking at the disk).
bool isOrpheus(const QString &model, const QList<NativeModels::Model> &installed) {
    if (NativeModels::isNativeName(model)) {
        for (const NativeModels::Model &m : installed) {
            if (NativeModels::answersTo(m, model)) return m.family == NativeModels::Family::Orpheus;
        }
        return false;
    }
    return model.trimmed().startsWith(QLatin1String("Orpheus"), Qt::CaseInsensitive);
}

} // namespace

void ModelChoice::setChosen(Purpose purpose, const QString &model) {
    Held &h = held(purpose);
    h.reported = true;
    h.model = model;
    AppPaths::settings()->setValue(settingsKey(purpose), model);
}

QString ModelChoice::chosen(Purpose purpose) {
    const Held &h = held(purpose);
    return h.reported ? h.model : AppPaths::settings()->value(settingsKey(purpose)).toString();
}

QString ModelChoice::resolve(Purpose purpose, const QString &asked) {
    const QString named = asked.trimmed();
    return named.isEmpty() ? chosen(purpose) : named;
}

void ModelChoice::forgetChosenForTests() {
    held(Purpose::Generate) = Held();
    held(Purpose::Build) = Held();
}

bool ModelChoice::runsOnThisPc(const QString &model) {
    return NativeModels::isNativeName(model);
}

ModelChoice::Companion ModelChoice::companionFor(const QString &model,
                                                 const QList<NativeModels::Model> &installed) {
    Companion c;
    if (!isOrpheus(model, installed)) {
        c.model = model;
        return c;
    }
    if (!runsOnThisPc(model)) {
        return c; // Orpheus on its Space: midi-composer on its Space
    }
    for (const NativeModels::Model &m : installed) {
        if (m.family == NativeModels::Family::MidiComposer) {
            c.model = m.name;
            return c;
        }
    }
    c.refusal = Tr::tr("\"%1\" runs on this PC, but new material and bars with drums only are written by a "
                   "midi-composer model, and none is installed here. Install a midi-composer model for this PC "
                   "in Models..., or choose a Space model.").arg(model);
    return c;
}

ModelChoice::Companion ModelChoice::companionFor(const QString &model) {
    return companionFor(model, NativeModels::installed());
}
