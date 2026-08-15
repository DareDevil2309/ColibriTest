#pragma once
#include <QByteArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QString>

namespace protocol {
  inline constexpr const char* kTypeConnectionAck = "ConnectionAck";
  inline constexpr const char* kTypeStart = "Start";
  inline constexpr const char* kTypeStop = "Stop";
  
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