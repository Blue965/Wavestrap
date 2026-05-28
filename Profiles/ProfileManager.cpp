#include "ProfileManager.h"
#include "../Core/FileOperations.h"
#include <QDir>
#include <QJsonDocument>
#include <QStandardPaths>
#include <QDebug>

namespace Wavestrap {
namespace Profiles {

ProfileManager::ProfileManager()
{
    QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    m_profilesDir = appData + "/profiles";
    
    Core::FileOperations fileOps;
    fileOps.ensureDirectoryExists(m_profilesDir);
    
    loadAllProfiles();
}

ProfileManager::~ProfileManager()
{
}

bool ProfileManager::savePreset(const QString& name, const QString& description, const QJsonObject& flags)
{
    if (name.isEmpty()) {
        qWarning() << "Profile name cannot be empty";
        return false;
    }

    Profile profile;
    profile.name = name;
    profile.description = description;
    profile.flags = flags;
    profile.created = QDateTime::currentDateTime();
    profile.modified = QDateTime::currentDateTime();
    profile.isDefault = false;

    QString filePath = getProfilePath(name);
    Core::FileOperations fileOps;
    
    QJsonObject profileJson;
    profileJson["name"] = name;
    profileJson["description"] = description;
    profileJson["flags"] = flags;
    profileJson["created"] = profile.created.toString(Qt::ISODate);
    profileJson["modified"] = profile.modified.toString(Qt::ISODate);
    profileJson["isDefault"] = false;

    if (fileOps.writeJsonFile(filePath, profileJson)) {
        m_profiles[name] = profile;
        qDebug() << "Profile saved:" << name;
        return true;
    }

    return false;
}

Profile ProfileManager::loadPreset(const QString& name)
{
    if (!m_profiles.contains(name)) {
        qWarning() << "Profile not found:" << name;
        return Profile();
    }

    return m_profiles[name];
}

bool ProfileManager::deletePreset(const QString& name)
{
    if (!m_profiles.contains(name)) {
        qWarning() << "Profile not found:" << name;
        return false;
    }

    QString filePath = getProfilePath(name);
    QFile file(filePath);
    
    if (file.remove()) {
        m_profiles.remove(name);
        qDebug() << "Profile deleted:" << name;
        return true;
    }

    qWarning() << "Failed to delete profile:" << name;
    return false;
}

QMap<QString, Profile> ProfileManager::getAllProfiles()
{
    return m_profiles;
}

bool ProfileManager::exportPreset(const QString& name, const QString& filePath)
{
    if (!m_profiles.contains(name)) {
        qWarning() << "Profile not found:" << name;
        return false;
    }

    Core::FileOperations fileOps;
    QJsonObject exportJson;
    exportJson["profileName"] = name;
    exportJson["description"] = m_profiles[name].description;
    exportJson["flags"] = m_profiles[name].flags;
    exportJson["exportedAt"] = QDateTime::currentDateTime().toString(Qt::ISODate);

    return fileOps.writeJsonFile(filePath, exportJson);
}

bool ProfileManager::importPreset(const QString& filePath)
{
    Core::FileOperations fileOps;
    QJsonObject importJson = fileOps.readJsonFile(filePath);
    
    if (importJson.isEmpty()) {
        qWarning() << "Failed to read import file";
        return false;
    }

    if (!importJson.contains("profileName") || !importJson.contains("flags")) {
        qWarning() << "Invalid import file format";
        return false;
    }

    QString name = importJson["profileName"].toString();
    QString description = importJson.contains("description") ? 
                         importJson["description"].toString() : "Imported profile";
    QJsonObject flags = importJson["flags"].toObject();

    return savePreset(name, description, flags);
}

void ProfileManager::setDefaultProfile(const QString& name)
{
    // Reset all profiles
    for (auto it = m_profiles.begin(); it != m_profiles.end(); ++it) {
        it.value().isDefault = false;
    }

    // Set new default
    if (m_profiles.contains(name)) {
        m_profiles[name].isDefault = true;
    }
}

QString ProfileManager::getDefaultProfile()
{
    for (auto it = m_profiles.constBegin(); it != m_profiles.constEnd(); ++it) {
        if (it.value().isDefault) {
            return it.key();
        }
    }
    return "";
}

bool ProfileManager::profileExists(const QString& name)
{
    return m_profiles.contains(name);
}

void ProfileManager::loadAllProfiles()
{
    QDir profilesDir(m_profilesDir);
    QStringList jsonFiles = profilesDir.entryList(QStringList() << "*.json", QDir::Files);

    for (const QString& fileName : jsonFiles) {
        QString filePath = m_profilesDir + "/" + fileName;
        Core::FileOperations fileOps;
        QJsonObject json = fileOps.readJsonFile(filePath);

        if (!json.isEmpty() && json.contains("name")) {
            Profile profile;
            profile.name = json["name"].toString();
            profile.description = json.contains("description") ? 
                                 json["description"].toString() : "";
            profile.flags = json.contains("flags") ? json["flags"].toObject() : QJsonObject();
            profile.created = QDateTime::fromString(json["created"].toString(), Qt::ISODate);
            profile.modified = QDateTime::fromString(json["modified"].toString(), Qt::ISODate);
            profile.isDefault = json.contains("isDefault") ? json["isDefault"].toBool() : false;

            m_profiles[profile.name] = profile;
        }
    }

    qDebug() << "Loaded" << m_profiles.size() << "profiles";
}

QString ProfileManager::getProfilePath(const QString& name)
{
    return m_profilesDir + "/" + name + ".json";
}

} // namespace Profiles
} // namespace Wavestrap
