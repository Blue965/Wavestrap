#pragma once

#include <QString>
#include <QJsonObject>
#include <QMap>
#include <QDateTime>

namespace Wavestrap {
namespace Profiles {

struct Profile {
    QString name;
    QString description;
    QJsonObject flags;
    QDateTime created;
    QDateTime modified;
    bool isDefault;
};

/**
 * @brief Manages FastFlags profiles/presets
 * 
 * Handles saving, loading, importing, and exporting flag presets.
 */
class ProfileManager {
public:
    ProfileManager();
    ~ProfileManager();

    /**
     * @brief Save current flags as a profile
     * @param name Profile name
     * @param description Profile description
     * @param flags Flags to save
     * @return true if successful
     */
    bool savePreset(const QString& name, const QString& description, const QJsonObject& flags);

    /**
     * @brief Load profile
     * @param name Profile name
     * @return Profile data
     */
    Profile loadPreset(const QString& name);

    /**
     * @brief Delete profile
     * @param name Profile name
     * @return true if successful
     */
    bool deletePreset(const QString& name);

    /**
     * @brief Get all profiles
     * @return Map of profile name to Profile
     */
    QMap<QString, Profile> getAllProfiles();

    /**
     * @brief Export profile to JSON file
     * @param name Profile name
     * @param filePath Export path
     * @return true if successful
     */
    bool exportPreset(const QString& name, const QString& filePath);

    /**
     * @brief Import profile from JSON file
     * @param filePath Import path
     * @return true if successful
     */
    bool importPreset(const QString& filePath);

    /**
     * @brief Set default profile
     * @param name Profile name
     */
    void setDefaultProfile(const QString& name);

    /**
     * @brief Get default profile
     * @return Default profile name
     */
    QString getDefaultProfile();

    /**
     * @brief Check if profile exists
     * @param name Profile name
     * @return true if exists
     */
    bool profileExists(const QString& name);

private:
    QString m_profilesDir;
    QMap<QString, Profile> m_profiles;

    void loadAllProfiles();
    QString getProfilePath(const QString& name);
};

} // namespace Profiles
} // namespace Wavestrap
