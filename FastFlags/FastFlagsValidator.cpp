#include "FastFlagsValidator.h"
#include <QJsonParseError>
#include <QJsonDocument>
#include <QRegularExpression>
#include <QDebug>

namespace Wavestrap {
namespace FastFlags {

FastFlagsValidator::FastFlagsValidator()
    : m_lastError("")
{
}

FastFlagsValidator::~FastFlagsValidator()
{
}

bool FastFlagsValidator::validate(const QJsonObject& json)
{
    m_lastError = "";

    // Check if JSON is empty
    if (json.isEmpty()) {
        m_lastError = "JSON object is empty";
        return false;
    }

    // Validate FFlags if present
    if (json.contains("FFlags")) {
        if (!json["FFlags"].isObject()) {
            m_lastError = "FFlags must be an object";
            return false;
        }
        if (!validateFFlags(json["FFlags"].toObject())) {
            return false;
        }
    }

    // Validate FInt if present
    if (json.contains("FInt")) {
        if (!json["FInt"].isObject()) {
            m_lastError = "FInt must be an object";
            return false;
        }
        if (!validateFInt(json["FInt"].toObject())) {
            return false;
        }
    }

    return true;
}

bool FastFlagsValidator::validateString(const QString& jsonString)
{
    m_lastError = "";

    if (jsonString.isEmpty()) {
        m_lastError = "JSON string is empty";
        return false;
    }

    QJsonParseError error;
    QJsonDocument::fromJson(jsonString.toUtf8(), &error);

    if (error.error != QJsonParseError::NoError) {
        m_lastError = "JSON parse error: " + error.errorString();
        return false;
    }

    return true;
}

QString FastFlagsValidator::getLastError() const
{
    return m_lastError;
}

bool FastFlagsValidator::validateFlagValue(const QString& value)
{
    // Check for boolean values
    if (value.compare("true", Qt::CaseInsensitive) == 0 ||
        value.compare("false", Qt::CaseInsensitive) == 0) {
        return true;
    }

    // Check for integer values
    bool isInt;
    value.toInt(&isInt);
    if (isInt) {
        return true;
    }

    // Check for string values (alphanumeric and some special chars)
    QRegularExpression regex("^[a-zA-Z0-9_\\-\\.]+$");
    if (regex.match(value).hasMatch()) {
        return true;
    }

    return false;
}

bool FastFlagsValidator::validateFFlags(const QJsonObject& fFlags)
{
    for (auto it = fFlags.constBegin(); it != fFlags.constEnd(); ++it) {
        QString key = it.key();
        QJsonValue value = it.value();

        // Check key format
        if (!key.startsWith("F")) {
            m_lastError = "Invalid flag key format: " + key;
            return false;
        }

        // Check value type
        if (!value.isString() && !value.isBool()) {
            m_lastError = "Invalid value type for flag: " + key;
            return false;
        }

        // Validate value content
        QString valueStr = value.isString() ? value.toString() : 
                          (value.toBool() ? "true" : "false");
        
        if (!validateFlagValue(valueStr)) {
            m_lastError = "Invalid flag value: " + valueStr;
            return false;
        }
    }

    return true;
}

bool FastFlagsValidator::validateFInt(const QJsonObject& fInt)
{
    for (auto it = fInt.constBegin(); it != fInt.constEnd(); ++it) {
        QString key = it.key();
        QJsonValue value = it.value();

        // Check key format
        if (!key.startsWith("F")) {
            m_lastError = "Invalid flag key format: " + key;
            return false;
        }

        // Check value type (must be integer)
        if (!value.isDouble()) {
            m_lastError = "Invalid value type for integer flag: " + key;
            return false;
        }

        // Check if it's actually an integer
        double num = value.toDouble();
        if (num != static_cast<int>(num)) {
            m_lastError = "Value must be integer for flag: " + key;
            return false;
        }
    }

    return true;
}

} // namespace FastFlags
} // namespace Wavestrap
