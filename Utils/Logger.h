#pragma once

#include <QString>
#include <QObject>
#include <QTextEdit>

namespace Wavestrap {
namespace Utils {

enum class LogLevel {
    Info,
    Warning,
    Error,
    Success
};

/**
 * @brief Logging utility for real-time logs
 * 
 * Provides logging functionality with different severity levels.
 */
class Logger : public QObject {
    Q_OBJECT

public:
    static Logger* instance();
    
    /**
     * @brief Log info message
     * @param message Message to log
     */
    void info(const QString& message);
    
    /**
     * @brief Log warning message
     * @param message Message to log
     */
    void warning(const QString& message);
    
    /**
     * @brief Log error message
     * @param message Message to log
     */
    void error(const QString& message);
    
    /**
     * @brief Log success message
     * @param message Message to log
     */
    void success(const QString& message);
    
    /**
     * @brief Set log output widget
     * @param widget Text widget for log output
     */
    void setLogOutput(QTextEdit* widget);
    
    /**
     * @brief Clear logs
     */
    void clear();

signals:
    void logMessage(const QString& message, LogLevel level);

private:
    Logger();
    ~Logger();
    
    static Logger* m_instance;
    QTextEdit* m_logWidget;
    
    void log(const QString& message, LogLevel level);
    QString formatMessage(const QString& message, LogLevel level);
    QString getLevelString(LogLevel level);
    QString getLevelColor(LogLevel level);
};

} // namespace Utils
} // namespace Wavestrap
