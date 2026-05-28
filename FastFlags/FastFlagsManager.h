#pragma once

#include <QString>
#include <QJsonObject>
#include <QMap>
#include <QStringList>

namespace Wavestrap {
namespace FastFlags {

enum class FlagCategory {
    FPSBoost,
    Graphics,
    Network,
    Rendering,
    Debug,
    Experimental
};

struct FastFlag {
    QString name;
    QString value;
    FlagCategory category;
    QString description;
    bool enabled;
};

/**
 * @brief Manages FastFlags configuration
 * 
 * Handles loading, saving, and modifying FastFlags with category support.
 */
class FastFlagsManager {
public:
    FastFlagsManager();
    ~FastFlagsManager();

    /**
     * @brief Load FastFlags from file
     * @param filePath Path to ClientAppSettings.json
     * @return true if successful
     */
    bool loadFromFile(const QString& filePath);

    /**
     * @brief Save FastFlags to file
     * @param filePath Path to save
     * @return true if successful
     */
    bool saveToFile(const QString& filePath);

    /**
     * @brief Apply FastFlags to configuration
     * @return true if successful
     */
    bool applyFastFlags();

    /**
     * @brief Get all flags
     * @return Map of flag name to FastFlag
     */
    QMap<QString, FastFlag> getAllFlags();

    /**
     * @brief Get flags by category
     * @param category Flag category
     * @return List of flags in category
     */
    QList<FastFlag> getFlagsByCategory(FlagCategory category);

    /**
     * @brief Set flag value
     * @param name Flag name
     * @param value Flag value
     * @return true if successful
     */
    bool setFlag(const QString& name, const QString& value);

    /**
     * @brief Enable/disable flag
     * @param name Flag name
     * @param enabled Enable state
     */
    void setFlagEnabled(const QString& name, bool enabled);

    /**
     * @brief Search flags
     * @param query Search query
     * @return List of matching flags
     */
    QList<FastFlag> searchFlags(const QString& query);

    /**
     * @brief Reset to default flags
     */
    void resetToDefaults();

    /**
     * @brief Get category name as string
     * @param category Flag category
     * @return Category name
     */
    static QString getCategoryName(FlagCategory category);

    /**
     * @brief Get all categories
     * @return List of all categories
     */
    static QList<FlagCategory> getAllCategories();

private:
    QJsonObject m_jsonObject;
    QMap<QString, FastFlag> m_flags;
    QString m_currentFilePath;

    void parseJsonObject(const QJsonObject& json);
    QJsonObject buildJsonObject();
    void initializeDefaultFlags();
};

} // namespace FastFlags
} // namespace Wavestrap
