#pragma once

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include "../Themes/ThemeManager.h"
#include "../Core/RobloxDetector.h"
#include "../FastFlags/FastFlagsManager.h"
#include "../Profiles/ProfileManager.h"
#include "../Utils/Logger.h"

namespace Wavestrap {
namespace UI {

class Sidebar;
class FastFlagsEditor;
class NotificationWidget;

/**
 * @brief Main application window
 * 
 * Premium gaming-style interface with sidebar navigation and modern design.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onApplyFlags();
    void onRestoreDefault();
    void onSavePreset();
    void onImportPreset();
    void onExportPreset();
    void onThemeChanged();
    void onRobloxDetected(const QString& path);

private:
    void setupUI();
    void setupConnections();
    void applyAcrylicEffect();
    void loadSettings();
    void saveSettings();

    // UI Components
    Sidebar* m_sidebar;
    FastFlagsEditor* m_flagsEditor;
    NotificationWidget* m_notificationWidget;
    QStackedWidget* m_stackWidget;
    QTextEdit* m_logWidget;

    // Core Components
    Themes::ThemeManager* m_themeManager;
    Core::RobloxDetector* m_robloxDetector;
    FastFlags::FastFlagsManager* m_flagsManager;
    Profiles::ProfileManager* m_profileManager;
    Utils::Logger* m_logger;

    // Layouts
    QWidget* m_centralWidget;
    QHBoxLayout* m_mainLayout;
    QVBoxLayout* m_contentLayout;
};

} // namespace UI
} // namespace Wavestrap
