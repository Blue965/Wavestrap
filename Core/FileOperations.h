#pragma once

#include <QString>
#include <QJsonObject>
#include <QJsonDocument>

namespace Wavestrap {
namespace Core {

/**
 * @brief Handles file operations for FastFlags
 * 
 * Provides methods to read, write, backup, and restore FastFlags configuration files.
 */
class FileOperations {
public:
    FileOperations();
    ~FileOperations();

    /**
     * @brief Read JSON file
     * @param filePath Path to JSON file
     * @return QJsonObject containing the data
     */
    QJsonObject readJsonFile(const QString& filePath);

    /**
     * @brief Write JSON to file
     * @param filePath Path to write
     * @param json JSON object to write
     * @return true if successful
     */
    bool writeJsonFile(const QString& filePath, const QJsonObject& json);

    /**
     * @brief Backup current configuration
     * @param filePath Path to backup
     * @return true if successful
     */
    bool backupCurrentConfig(const QString& filePath);

    /**
     * @brief Restore configuration from backup
     * @param backupPath Path to backup file
     * @param targetPath Path to restore to
     * @return true if successful
     */
    bool restoreConfig(const QString& backupPath, const QString& targetPath);

    /**
     * @brief Create directory if it doesn't exist
     * @param path Directory path
     * @return true if successful
     */
    bool ensureDirectoryExists(const QString& path);

    /**
     * @brief Get backup directory path
     * @return Path to backups folder
     */
    QString getBackupDirectory();

private:
    QString m_backupDir;
};

} // namespace Core
} // namespace Wavestrap
