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
    // короткая (<50)
    QStringLiteral("Interface eth0 restarted"),
    // средняя (50–200)
    QStringLiteral("Link flapping on eth1: 12 up/down events in 60s, last neighbour 192.168.0.1"),
    // длинная (200+)
    QStringLiteral(
      "Diagnostic dump: iface=eth0 state=UP mtu=1500 rx_packets=1842201 tx_packets=1729934 "
      "rx_errors=0 tx_errors=3 collisions=0 rx_dropped=12 tx_dropped=0 "
      "last_link_change=2026-08-18T14:02:11Z reason=carrier_lost "
      "routing: default via 192.168.0.1 dev eth0 metric 100; "
      "note=auto-generated long log payload for ColibriTest length check (>200 chars)")
  };
  
  QRandomGenerator* random = QRandomGenerator::global();
  const QString& severity = severities.at(random->bounded(severities.size()));
  const QString& message = messages.at(random->bounded(messages.size()));
  return protocol::MakeLog(message, severity);
}