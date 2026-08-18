#pragma once
#include <QByteArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QString>

// JSON line protocol: one compact object + '\n' per message.
namespace protocol {
  inline constexpr const char* kTypeConnectionAck = "ConnectionAck";
  inline constexpr const char* kTypeStart = "Start";
  inline constexpr const char* kTypeStop = "Stop";
  inline constexpr const char* kTypeNetworkMetrics = "NetworkMetrics";
  inline constexpr const char* kTypeDeviceStatus = "DeviceStatus";
  inline constexpr const char* kTypeLog = "Log";
  
  inline QByteArray ToLine(const QJsonObject& obj) {
    return QJsonDocument(obj).toJson(QJsonDocument::Compact) + "\n";
  }
  
  inline QByteArray MakeConnectionAck(quint64 clientId) {
    return ToLine(QJsonObject{
      {QStringLiteral("type"), QString::fromUtf8(kTypeConnectionAck)},
      {QStringLiteral("client_id"), QString::number(clientId)},
      {QStringLiteral("status"), QStringLiteral("ok")}
    });
  }

  inline QByteArray MakeStart() {
    return ToLine(QJsonObject{
      {QStringLiteral("type"), QString::fromUtf8(kTypeStart)}
    });
  }

  inline QByteArray MakeStop() {
    return ToLine(QJsonObject{
      {QStringLiteral("type"), QString::fromUtf8(kTypeStop)}
    });
  }

  inline QByteArray MakeNetworkMetrics(const double bandwidth, const double latency, const double packetLoss) {
    return ToLine(QJsonObject{
      {QStringLiteral("type"), QString::fromUtf8(kTypeNetworkMetrics)},
      {QStringLiteral("bandwidth"), bandwidth},
      {QStringLiteral("latency"), latency},
      {QStringLiteral("packet_loss"), packetLoss}
    });
  }

  inline QByteArray MakeDeviceStatus(const double uptime, const double cpuUsage, const double memoryUsage) {
    return ToLine(QJsonObject{
      {QStringLiteral("type"), QString::fromUtf8(kTypeDeviceStatus)},
      {QStringLiteral("uptime"), uptime},
      {QStringLiteral("cpu_usage"), cpuUsage},
      {QStringLiteral("memory_usage"), memoryUsage}
    });
  }

  inline QByteArray MakeLog(const QString& message, const QString& severity) {
    return ToLine(QJsonObject{
      {QStringLiteral("type"), QString::fromUtf8(kTypeLog)},
      {QStringLiteral("message"), message},
      {QStringLiteral("severity"), severity}
    });
  }

  inline bool ParseLine(const QByteArray& line, QJsonObject* out, QString* error = nullptr) {
    QJsonParseError err{};
    
    const QJsonDocument doc = QJsonDocument::fromJson(line.trimmed(), &err);

    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
      if (error)
        *error = err.errorString();
      return false;
    }

    *out = doc.object();
    return true;
  }

  inline QString TypeOf(const QJsonObject& obj) {
    return obj.value(QStringLiteral("type")).toString();
  }
}