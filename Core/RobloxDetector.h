#pragma once

#include <QString>
#include <QStringList>

namespace Wavestrap {
namespace Core {

/**
 * @brief Detects Roblox installation directory on Windows
 * 
 * This class provides functionality to automatically detect the Roblox
 * installation folder and locate the FastFlags configuration file.
 */
class RobloxDetector {
public:
    RobloxDetector();
    ~RobloxDetector();

    /**
     * @brief Detect Roblox installation directory
     * @return Path to Roblox installation, empty string if not found
     */
    QString detectRobloxInstall();

    /**
     * @brief Get FastFlags file path
     * @return Path to ClientAppSettings.json
     */
    QString getFastFlagsPath();

    /**
     * @brief Check if Roblox is installed
     * @return true if Roblox installation detected
     */
    bool isRobloxInstalled();

    /**
     * @brief Get all possible Roblox installation paths
     * @return List of potential installation paths
     */
    QStringList getPossiblePaths();

private:
    QString m_robloxPath;
    QString m_fastFlagsPath;

    bool checkPath(const QString& path);
    QString findInRegistry();
    QString findInProgramFiles();
};

} // namespace Core
} // namespace Wavestrap
