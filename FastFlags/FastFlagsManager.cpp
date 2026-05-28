#include "FastFlagsManager.h"
#include "../Core/FileOperations.h"
#include <QJsonArray>
#include <QDebug>

namespace Wavestrap {
namespace FastFlags {

FastFlagsManager::FastFlagsManager()
{
    initializeDefaultFlags();
}

FastFlagsManager::~FastFlagsManager()
{
}

bool FastFlagsManager::loadFromFile(const QString& filePath)
{
    Core::FileOperations fileOps;
    m_jsonObject = fileOps.readJsonFile(filePath);
    
    if (m_jsonObject.isEmpty()) {
        qWarning() << "Failed to load FastFlags from file";
        return false;
    }

    m_currentFilePath = filePath;
    parseJsonObject(m_jsonObject);
    return true;
}

bool FastFlagsManager::saveToFile(const QString& filePath)
{
    Core::FileOperations fileOps;
    QJsonObject json = buildJsonObject();
    
    return fileOps.writeJsonFile(filePath, json);
}

bool FastFlagsManager::applyFastFlags()
{
    if (m_currentFilePath.isEmpty()) {
        qWarning() << "No file path set";
        return false;
    }

    Core::FileOperations fileOps;
    
    // Backup current config
    fileOps.backupCurrentConfig(m_currentFilePath);
    
    // Save new config
    return saveToFile(m_currentFilePath);
}

QMap<QString, FastFlag> FastFlagsManager::getAllFlags()
{
    return m_flags;
}

QList<FastFlag> FastFlagsManager::getFlagsByCategory(FlagCategory category)
{
    QList<FastFlag> result;
    
    for (auto it = m_flags.constBegin(); it != m_flags.constEnd(); ++it) {
        if (it.value().category == category) {
            result.append(it.value());
        }
    }
    
    return result;
}

bool FastFlagsManager::setFlag(const QString& name, const QString& value)
{
    if (!m_flags.contains(name)) {
        qWarning() << "Flag not found:" << name;
        return false;
    }

    m_flags[name].value = value;
    return true;
}

void FastFlagsManager::setFlagEnabled(const QString& name, bool enabled)
{
    if (m_flags.contains(name)) {
        m_flags[name].enabled = enabled;
    }
}

QList<FastFlag> FastFlagsManager::searchFlags(const QString& query)
{
    QList<FastFlag> result;
    QString lowerQuery = query.toLower();
    
    for (auto it = m_flags.constBegin(); it != m_flags.constEnd(); ++it) {
        FastFlag flag = it.value();
        if (flag.name.toLower().contains(lowerQuery) ||
            flag.description.toLower().contains(lowerQuery)) {
            result.append(flag);
        }
    }
    
    return result;
}

void FastFlagsManager::resetToDefaults()
{
    initializeDefaultFlags();
}

QString FastFlagsManager::getCategoryName(FlagCategory category)
{
    switch (category) {
        case FlagCategory::FPSBoost:
            return "FPS Boost";
        case FlagCategory::Graphics:
            return "Graphics";
        case FlagCategory::Network:
            return "Network";
        case FlagCategory::Rendering:
            return "Rendering";
        case FlagCategory::Debug:
            return "Debug";
        case FlagCategory::Experimental:
            return "Experimental";
        default:
            return "Other";
    }
}

QList<FlagCategory> FastFlagsManager::getAllCategories()
{
    return {
        FlagCategory::FPSBoost,
        FlagCategory::Graphics,
        FlagCategory::Network,
        FlagCategory::Rendering,
        FlagCategory::Debug,
        FlagCategory::Experimental
    };
}

void FastFlagsManager::parseJsonObject(const QJsonObject& json)
{
    // Parse FFlags and FInt flags
    if (json.contains("FFlags")) {
        QJsonObject fFlags = json["FFlags"].toObject();
        for (auto it = fFlags.constBegin(); it != fFlags.constEnd(); ++it) {
            if (m_flags.contains(it.key())) {
                m_flags[it.key()].value = it.value().toString();
                m_flags[it.key()].enabled = true;
            }
        }
    }

    if (json.contains("FInt")) {
        QJsonObject fInt = json["FInt"].toObject();
        for (auto it = fInt.constBegin(); it != fInt.constEnd(); ++it) {
            if (m_flags.contains(it.key())) {
                m_flags[it.key()].value = QString::number(it.value().toInt());
                m_flags[it.key()].enabled = true;
            }
        }
    }
}

QJsonObject FastFlagsManager::buildJsonObject()
{
    QJsonObject json;
    QJsonObject fFlags;
    QJsonObject fInt;

    for (auto it = m_flags.constBegin(); it != m_flags.constEnd(); ++it) {
        FastFlag flag = it.value();
        if (flag.enabled) {
            // Determine if it's a boolean or integer
            bool isBool = flag.value.compare("true", Qt::CaseInsensitive) == 0 ||
                         flag.value.compare("false", Qt::CaseInsensitive) == 0;
            
            bool isInt = false;
            int intValue = flag.value.toInt(&isInt);

            if (isBool) {
                fFlags[flag.name] = flag.value;
            } else if (isInt) {
                fInt[flag.name] = intValue;
            } else {
                fFlags[flag.name] = flag.value;
            }
        }
    }

    if (!fFlags.isEmpty()) {
        json["FFlags"] = fFlags;
    }
    if (!fInt.isEmpty()) {
        json["FInt"] = fInt;
    }

    return json;
}

void FastFlagsManager::initializeDefaultFlags()
{
    // FPS Boost flags
    m_flags["FFlagDebugGraphicsDisable"] = {
        "FFlagDebugGraphicsDisable",
        "False",
        FlagCategory::FPSBoost,
        "Disables debug graphics for better performance",
        false
    };
    
    m_flags["FFlagRenderSort"] = {
        "FFlagRenderSort",
        "False",
        FlagCategory::FPSBoost,
        "Optimizes render sorting",
        false
    };

    m_flags["FFlagDisableOptimizations"] = {
        "FFlagDisableOptimizations",
        "False",
        FlagCategory::FPSBoost,
        "Disables certain optimizations",
        false
    };

    // Graphics flags
    m_flags["FFlagDebugGraphicsPreferD3D11"] = {
        "FFlagDebugGraphicsPreferD3D11",
        "True",
        FlagCategory::Graphics,
        "Prefer DirectX 11 for graphics",
        false
    };

    m_flags["FFlagDirect3D11Enabled"] = {
        "FFlagDirect3D11Enabled",
        "True",
        FlagCategory::Graphics,
        "Enable DirectX 11",
        false
    };

    // Network flags
    m_flags["FFlagDebugNetworkReplication"] = {
        "FFlagDebugNetworkReplication",
        "False",
        FlagCategory::Network,
        "Debug network replication",
        false
    };

    m_flags["FFlagNetworkOwnerEnabled"] = {
        "FFlagNetworkOwnerEnabled",
        "True",
        FlagCategory::Network,
        "Enable network ownership",
        false
    };

    // Rendering flags
    m_flags["FFlagDebugRenderForceVSync"] = {
        "FFlagDebugRenderForceVSync",
        "False",
        FlagCategory::Rendering,
        "Force VSync for rendering",
        false
    };

    m_flags["FFlagRenderShadow"] = {
        "FFlagRenderShadow",
        "True",
        FlagCategory::Rendering,
        "Enable shadow rendering",
        false
    };

    // Debug flags
    m_flags["FFlagDebugEnableProfiling"] = {
        "FFlagDebugEnableProfiling",
        "False",
        FlagCategory::Debug,
        "Enable profiling for debugging",
        false
    };

    m_flags["FFlagDebugLog"] = {
        "FFlagDebugLog",
        "False",
        FlagCategory::Debug,
        "Enable debug logging",
        false
    };

    // Experimental flags
    m_flags["FFlagNewPhysicsEngine"] = {
        "FFlagNewPhysicsEngine",
        "True",
        FlagCategory::Experimental,
        "Enable new physics engine (experimental)",
        false
    };

    m_flags["FFlagExperimentalRenderer"] = {
        "FFlagExperimentalRenderer",
        "False",
        FlagCategory::Experimental,
        "Enable experimental renderer",
        false
    };
}

} // namespace FastFlags
} // namespace Wavestrap
