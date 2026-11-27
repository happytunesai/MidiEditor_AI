// AgentStepLimit: the Agent's step limit is off unless it is ticked; the number
// is kept (and bounded) while it is off.

#include <QtTest/QtTest>
#include <QTemporaryDir>

#include "../src/ai/AgentStepLimit.h"

class TestAgentStepLimit : public QObject {
    Q_OBJECT

private:
    QTemporaryDir _dir;

    QString iniPath(const char *name) const { return _dir.filePath(QString::fromLatin1(name) + ".ini"); }

private slots:
    void freshSettings_noLimit()
    {
        QSettings s(iniPath("fresh"), QSettings::IniFormat);
        QCOMPARE(AgentStepLimit::enabled(s), false);
        QCOMPARE(AgentStepLimit::configured(s), 0);
        QCOMPARE(AgentStepLimit::steps(s), AgentStepLimit::kDefaultSteps);
    }

    // A number saved before the checkbox existed does not switch the limit on.
    void oldNumberAlone_staysOff()
    {
        QSettings s(iniPath("old"), QSettings::IniFormat);
        s.setValue(AgentStepLimit::stepsKey(), 99);
        QCOMPARE(AgentStepLimit::configured(s), 0);
        QCOMPARE(AgentStepLimit::steps(s), 99);
    }

    void ticked_usesTheNumber()
    {
        QSettings s(iniPath("on"), QSettings::IniFormat);
        s.setValue(AgentStepLimit::enabledKey(), true);
        s.setValue(AgentStepLimit::stepsKey(), 250);
        QCOMPARE(AgentStepLimit::configured(s), 250);
    }

    void numberIsBounded()
    {
        QSettings s(iniPath("bounds"), QSettings::IniFormat);
        s.setValue(AgentStepLimit::enabledKey(), true);
        s.setValue(AgentStepLimit::stepsKey(), 5000);
        QCOMPARE(AgentStepLimit::configured(s), AgentStepLimit::kMaxSteps);
        s.setValue(AgentStepLimit::stepsKey(), 0);
        QCOMPARE(AgentStepLimit::configured(s), AgentStepLimit::kMinSteps);
        s.setValue(AgentStepLimit::stepsKey(), -3);
        QCOMPARE(AgentStepLimit::configured(s), AgentStepLimit::kMinSteps);
    }
};

QTEST_GUILESS_MAIN(TestAgentStepLimit)
#include "test_agent_step_limit.moc"
