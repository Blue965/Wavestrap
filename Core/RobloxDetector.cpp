#include "RobloxDetector.h"
#include <QDir>
#include <QSettings>
#include <QStandardPaths>
#include <QDebug>

namespace Wavestrap {
namespace Core {

RobloxDetector::RobloxDetector()
    : m_robloxPath("")
    , m_fastFlagsPath("")
{
}

RobloxDetector::~RobloxDetector()
{
}

QString RobloxDetector::detectRobloxInstall()
{
    // Try registry first (most reliable)
    m_robloxPath = findInRegistry();
    if (!m_robloxPath.isEmpty()) {
        m_fastFlagsPath = m_robloxPath + "/ClientSettings/ClientAppSettings.json";
        return m_robloxPath;
    }

    // Try Program Files
    m_robloxPath = findInProgramFiles();
    if (!m_robloxPath.isEmpty()) {
        m_fastFlagsPath = m_robloxPath + "/ClientSettings/ClientAppSettings.json";
        return m_robloxPath;
    }

    // Try LocalAppData (for Microsoft Store version)
    QString localAppData = QStandardPaths::writableLocation(QStandardPaths::LocalAppLocation);
    QString msStorePath = localAppData + "/Packages/ROBLOXCorporation.ROBLOX_55nm5k3b3kq6b/LocalState";
    if (QDir(msStorePath).exists()) {
        m_robloxPath = msStorePath;
        m_fastFlagsPath = msStorePath + "/ClientAppSettings.json";
        return m_robloxPath;
    }

    return "";
}

QString RobloxDetector::getFastFlagsPath()
{
    if (m_fastFlagsPath.isEmpty()) {
        detectRobloxInstall();
    }
    return m_fastFlagsPath;
}

bool RobloxDetector::isRobloxInstalled()
{
    return !detectRobloxInstall().isEmpty();
}

QStringList RobloxDetector::getPossiblePaths()
{
    QStringList paths;
    
    // Program Files paths
    paths << "C:/Program Files/Roblox";
    paths << "C:/Program Files (x86)/Roblox";
    paths << "C:/Program Files/Roblox/Versions";
    paths << "C:/Program Files (x86)/Roblox/Versions";
    
    // LocalAppData for Microsoft Store
    QString localAppData = QStandardPaths::writableLocation(QStandardPaths::LocalAppLocation);
    paths << localAppData + "/Packages/ROBLOXCorporation.ROBLOX_55nm5k3b3kq6b/LocalState";
    
    // AppData/Local
    QString appDataLocal = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    paths << appDataLocal + "/Roblox";
    
    return paths;
}

bool RobloxDetector::checkPath(const QString& path)
{
    QDir dir(path);
    return dir.exists();
}

QString RobloxDetector::findInRegistry()
{
    QSettings settings("HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall", QSettings::NativeFormat);
    
    QStringList groups = settings.childGroups();
    for (const QString& group : groups) {
        settings.beginGroup(group);
        QString displayName = settings.value("DisplayName").toString();
        if (displayName.contains("Roblox", Qt::CaseInsensitive)) {
            QString installLocation = settings.value("InstallLocation").toString();
            settings.endGroup();
            if (!installLocation.isEmpty() && checkPath(installLocation)) {
                return installLocation;
            }
        }
        settings.endGroup();
    }
    
    return "";
}

QString RobloxDetector::findInProgramFiles()
{
    QStringList programPaths = {
        "C:/Program Files/Roblox",
        "C:/Program Files (x86)/Roblox"
    };
    
    for (const QString& basePath : programPaths) {
        QDir baseDir(basePath);
        if (baseDir.exists()) {
            // Check for Versions folder
            QDir versionsDir(basePath + "/Versions");
            if (versionsDir.exists()) {
                QStringList versionFolders = versionsDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
                if (!versionFolders.isEmpty()) {
                    // Get the latest version
                    QString latestVersion = versionFolders.last();
                    return basePath + "/Versions/" + latestVersion;
                }
            }
            return basePath;
        }
    }
    
    return "";
}

} // namespace Core
} // namespace Wavestrap
