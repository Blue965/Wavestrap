#pragma once

#include <QString>
#include <QJsonObject>

namespace Wavestrap {
namespace FastFlags {

/**
 * @brief Validates FastFlags JSON structure
 * 
 * Ensures FastFlags configuration is valid before applying.
 */
class FastFlagsValidator {
public:
    FastFlagsValidator();
    ~FastFlagsValidator();

    /**
     * @brief Validate JSON structure
     * @param json JSON object to validate
     * @return true if valid
     */
    bool validate(const QJsonObject& json);

    /**
     * @brief Validate JSON string
     * @param jsonString JSON string to validate
     * @return true if valid
     */
    bool validateString(const QString& jsonString);

    /**
     * @brief Get last error message
     * @return Error description
     */
    QString getLastError() const;

    /**
     * @brief Validate flag value
     * @param value Flag value to validate
     * @return true if valid
     */
    bool validateFlagValue(const QString& value);

private:
    QString m_lastError;

    bool validateFFlags(const QJsonObject& fFlags);
    bool validateFInt(const QJsonObject& fInt);
};

} // namespace FastFlags
} // namespace Wavestrap
