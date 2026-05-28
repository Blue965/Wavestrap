#include "FileOperations.h"
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QDateTime>
#include <QStandardPaths>
#include <QDebug>

namespace Wavestrap {
namespace Core {

FileOperations::FileOperations()
{
    QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    m_backupDir = appData + "/backups";
    ensureDirectoryExists(m_backupDir);
}

FileOperations::~FileOperations()
{
}

QJsonObject FileOperations::readJsonFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Failed to open file for reading:" << filePath;
        return QJsonObject();
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    
    if (error.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error:" << error.errorString();
        return QJsonObject();
    }

    if (!doc.isObject()) {
        qWarning() << "JSON document is not an object";
        return QJsonObject();
    }

    return doc.object();
}

bool FileOperations::writeJsonFile(const QString& filePath, const QJsonObject& json)
{
    // Ensure directory exists
    QFileInfo fileInfo(filePath);
    ensureDirectoryExists(fileInfo.absolutePath());

    QJsonDocument doc(json);
    QByteArray data = doc.toJson(QJsonDocument::Indented);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Failed to open file for writing:" << filePath;
        return false;
    }

    file.write(data);
    file.close();
    
    return true;
}

bool FileOperations::backupCurrentConfig(const QString& filePath)
{
    QFile originalFile(filePath);
    if (!originalFile.exists()) {
        qWarning() << "Original file does not exist:" << filePath;
        return false;
    }

    // Create backup filename with timestamp
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString backupFileName = QFileInfo(filePath).baseName() + "_backup_" + timestamp + ".json";
    QString backupPath = m_backupDir + "/" + backupFileName;

    // Copy file
    if (QFile::copy(filePath, backupPath)) {
        qDebug() << "Backup created:" << backupPath;
        return true;
    }

    qWarning() << "Failed to create backup";
    return false;
}

bool FileOperations::restoreConfig(const QString& backupPath, const QString& targetPath)
{
    QFile backupFile(backupPath);
    if (!backupFile.exists()) {
        qWarning() << "Backup file does not exist:" << backupPath;
        return false;
    }

    // Create backup of current before restoring
    backupCurrentConfig(targetPath);

    // Copy backup to target
    if (QFile::copy(backupPath, targetPath)) {
        qDebug() << "Configuration restored from:" << backupPath;
        return true;
    }

    qWarning() << "Failed to restore configuration";
    return false;
}

bool FileOperations::ensureDirectoryExists(const QString& path)
{
    QDir dir(path);
    if (!dir.exists()) {
        return dir.mkpath(".");
    }
    return true;
}

QString FileOperations::getBackupDirectory()
{
    return m_backupDir;
}

} // namespace Core
} // namespace Wavestrap
