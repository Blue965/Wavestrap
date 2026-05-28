#include "Logger.h"
#include <QDateTime>
#include <QDebug>

namespace Wavestrap {
namespace Utils {

Logger* Logger::m_instance = nullptr;

Logger::Logger()
    : m_logWidget(nullptr)
{
}

Logger::~Logger()
{
}

Logger* Logger::instance()
{
    if (!m_instance) {
        m_instance = new Logger();
    }
    return m_instance;
}

void Logger::info(const QString& message)
{
    log(message, LogLevel::Info);
}

void Logger::warning(const QString& message)
{
    log(message, LogLevel::Warning);
}

void Logger::error(const QString& message)
{
    log(message, LogLevel::Error);
}

void Logger::success(const QString& message)
{
    log(message, LogLevel::Success);
}

void Logger::setLogOutput(QTextEdit* widget)
{
    m_logWidget = widget;
}

void Logger::clear()
{
    if (m_logWidget) {
        m_logWidget->clear();
    }
}

void Logger::log(const QString& message, LogLevel level)
{
    QString formatted = formatMessage(message, level);
    
    // Output to qDebug for console
    qDebug() << formatted;
    
    // Output to widget if set
    if (m_logWidget) {
        QString color = getLevelColor(level);
        m_logWidget->append(QString("<span style='color: %1;'>%2</span>").arg(color, formatted));
    }
    
    // Emit signal
    emit logMessage(formatted, level);
}

QString Logger::formatMessage(const QString& message, LogLevel level)
{
    QString timestamp = QDateTime::currentDateTime().toString("HH:mm:ss");
    QString levelStr = getLevelString(level);
    return QString("[%1] [%2] %3").arg(timestamp, levelStr, message);
}

QString Logger::getLevelString(LogLevel level)
{
    switch (level) {
        case LogLevel::Info:
            return "INFO";
        case LogLevel::Warning:
            return "WARN";
        case LogLevel::Error:
            return "ERROR";
        case LogLevel::Success:
            return "SUCCESS";
        default:
            return "UNKNOWN";
    }
}

QString Logger::getLevelColor(LogLevel level)
{
    switch (level) {
        case LogLevel::Info:
            return "#3B82F6"; // Blue
        case LogLevel::Warning:
            return "#EAB308"; // Yellow
        case LogLevel::Error:
            return "#EF4444"; // Red
        case LogLevel::Success:
            return "#22C55E"; // Green
        default:
            return "#FFFFFF"; // White
    }
}

} // namespace Utils
} // namespace Wavestrap
