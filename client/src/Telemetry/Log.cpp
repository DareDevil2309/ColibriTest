#include "Telemetry/Log.h"
#include <QStringList>
#include <QRandomGenerator>
#include "Protocol.h"

QByteArray telemetry::Log::Generate() const
{
    static const QStringList severities = {
        QStringLiteral("INFO"),
        QStringLiteral("WARN"),
        QStringLiteral("ERROR")
    };
    static const QStringList messages = {
        QStringLiteral("Interface eth0 restarted"),
        QStringLiteral("Link flapping on eth1"),
        QStringLiteral("High latency detected"),
    };

    QRandomGenerator* random = QRandomGenerator::global();
    const QString& severity = severities.at(random->bounded(severities.size()));
    const QString& message = messages.at(random->bounded(messages.size()));
    return protocol::MakeLog(message, severity);
}