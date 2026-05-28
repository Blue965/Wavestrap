#include "MainWindow.h"
#include "Sidebar.h"
#include "FastFlagsEditor.h"
#include "NotificationWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QDesktopWidget>
#include <QScreen>

namespace Wavestrap {
namespace UI {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_sidebar(nullptr)
    , m_flagsEditor(nullptr)
    , m_notificationWidget(nullptr)
    , m_stackWidget(nullptr)
    , m_logWidget(nullptr)
    , m_themeManager(nullptr)
    , m_robloxDetector(nullptr)
    , m_flagsManager(nullptr)
    , m_profileManager(nullptr)
    , m_logger(nullptr)
    , m_centralWidget(nullptr)
    , m_mainLayout(nullptr)
    , m_contentLayout(nullptr)
{
    // Initialize managers
    m_themeManager = new Themes::ThemeManager();
    m_robloxDetector = new Core::RobloxDetector();
    m_flagsManager = new FastFlags::FastFlagsManager();
    m_profileManager = new Profiles::ProfileManager();
    m_logger = Utils::Logger::instance();

    // Setup window properties
    setWindowTitle("Wavestrap FastFlags Manager");
    setMinimumSize(1200, 800);
    resize(1400, 900);

    // Setup UI
    setupUI();
    setupConnections();
    applyAcrylicEffect();
    loadSettings();

    // Apply theme
    m_themeManager->applyThemeToWidget(this);

    // Detect Roblox
    QString robloxPath = m_robloxDetector->detectRobloxInstall();
    if (!robloxPath.isEmpty()) {
        m_logger->success("Roblox detected at: " + robloxPath);
        onRobloxDetected(robloxPath);
    } else {
        m_logger->warning("Roblox installation not detected");
    }
}

MainWindow::~MainWindow()
{
    saveSettings();

    delete m_themeManager;
    delete m_robloxDetector;
    delete m_flagsManager;
    delete m_profileManager;
}

void MainWindow::setupUI()
{
    // Create central widget
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);

    // Create main layout
    m_mainLayout = new QHBoxLayout(m_centralWidget);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);

    // Create sidebar
    m_sidebar = new Sidebar(this);
    m_sidebar->setFixedWidth(280);
    m_mainLayout->addWidget(m_sidebar);

    // Create content area
    QWidget* contentWidget = new QWidget();
    m_contentLayout = new QVBoxLayout(contentWidget);
    m_contentLayout->setContentsMargins(20, 20, 20, 20);
    m_contentLayout->setSpacing(20);

    // Create stacked widget for pages
    m_stackWidget = new QStackedWidget();
    m_contentLayout->addWidget(m_stackWidget);

    // Create FastFlags editor
    m_flagsEditor = new FastFlagsEditor(m_flagsManager, this);
    m_stackWidget->addWidget(m_flagsEditor);

    // Create log widget
    m_logWidget = new QTextEdit();
    m_logWidget->setReadOnly(true);
    m_logWidget->setMaximumHeight(200);
    m_logWidget->setProperty("secondary", true);
    m_logger->setLogOutput(m_logWidget);
    m_contentLayout->addWidget(m_logWidget);

    // Add content widget to main layout
    m_mainLayout->addWidget(contentWidget, 1);

    // Create notification widget
    m_notificationWidget = new NotificationWidget(this);
}

void MainWindow::setupConnections()
{
    // Sidebar connections
    connect(m_sidebar, &Sidebar::pageChanged, m_stackWidget, &QStackedWidget::setCurrentIndex);
    connect(m_sidebar, &Sidebar::applyFlagsClicked, this, &MainWindow::onApplyFlags);
    connect(m_sidebar, &Sidebar::restoreDefaultClicked, this, &MainWindow::onRestoreDefault);
    connect(m_sidebar, &Sidebar::savePresetClicked, this, &MainWindow::onSavePreset);
    connect(m_sidebar, &Sidebar::importPresetClicked, this, &MainWindow::onImportPreset);
    connect(m_sidebar, &Sidebar::exportPresetClicked, this, &MainWindow::onExportPreset);
    connect(m_sidebar, &Sidebar::themeChanged, this, &MainWindow::onThemeChanged);

    // Flags editor connections
    connect(m_flagsEditor, &FastFlagsEditor::flagsChanged, m_logger, [this]() {
        m_logger->info("Flags modified");
    });
}

void MainWindow::applyAcrylicEffect()
{
    // Windows 10/11 acrylic blur effect
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);

    // For Windows 11, enable backdrop
#ifdef Q_OS_WIN
    // This would require Windows API calls for true acrylic effect
    // For now, we'll use semi-transparent background
#endif
}

void MainWindow::loadSettings()
{
    // Load theme preference
    // Load window size and position
    // Load last used profile
}

void MainWindow::saveSettings()
{
    // Save theme preference
    // Save window size and position
    // Save last used profile
}

void MainWindow::onApplyFlags()
{
    m_logger->info("Applying FastFlags...");

    if (m_flagsManager->applyFastFlags()) {
        m_logger->success("FastFlags applied successfully!");
        m_notificationWidget->showNotification("FastFlags applied successfully!", NotificationWidget::Success);
    } else {
        m_logger->error("Failed to apply FastFlags");
        m_notificationWidget->showNotification("Failed to apply FastFlags", NotificationWidget::Error);
    }
}

void MainWindow::onRestoreDefault()
{
    m_logger->info("Restoring default FastFlags...");

    m_flagsManager->resetToDefaults();

    if (m_flagsManager->applyFastFlags()) {
        m_logger->success("Default FastFlags restored!");
        m_notificationWidget->showNotification("Default FastFlags restored!", NotificationWidget::Success);
    } else {
        m_logger->error("Failed to restore default FastFlags");
        m_notificationWidget->showNotification("Failed to restore default FastFlags", NotificationWidget::Error);
    }
}

void MainWindow::onSavePreset()
{
    m_logger->info("Saving preset...");

    // This would open a dialog to get preset name and description
    // For now, we'll use a default name
    QString name = "Custom Preset " + QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString description = "Custom FastFlags preset";

    QJsonObject flags = m_flagsManager->buildJsonObject();

    if (m_profileManager->savePreset(name, description, flags)) {
        m_logger->success("Preset saved: " + name);
        m_notificationWidget->showNotification("Preset saved successfully!", NotificationWidget::Success);
    } else {
        m_logger->error("Failed to save preset");
        m_notificationWidget->showNotification("Failed to save preset", NotificationWidget::Error);
    }
}

void MainWindow::onImportPreset()
{
    m_logger->info("Importing preset...");

    // This would open a file dialog to select preset file
    // For now, we'll just log
    m_notificationWidget->showNotification("Import feature coming soon!", NotificationWidget::Info);
}

void MainWindow::onExportPreset()
{
    m_logger->info("Exporting preset...");

    // This would open a file dialog to save preset file
    // For now, we'll just log
    m_notificationWidget->showNotification("Export feature coming soon!", NotificationWidget::Info);
}

void MainWindow::onThemeChanged()
{
    // Cycle through themes
    QList<Themes::Theme> themes = Themes::ThemeManager::getAllThemes();
    Themes::Theme current = m_themeManager->getCurrentTheme();
    int currentIndex = themes.indexOf(current);
    int nextIndex = (currentIndex + 1) % themes.size();
    
    Themes::Theme nextTheme = themes[nextIndex];
    m_themeManager->setTheme(nextTheme);
    m_themeManager->applyThemeToWidget(this);
    
    m_logger->info("Theme changed to: " + Themes::ThemeManager::getThemeName(nextTheme));
}

void MainWindow::onRobloxDetected(const QString& path)
{
    QString fastFlagsPath = m_robloxDetector->getFastFlagsPath();
    if (!fastFlagsPath.isEmpty()) {
        m_flagsManager->loadFromFile(fastFlagsPath);
        m_logger->success("FastFlags loaded from: " + fastFlagsPath);
    }
}

} // namespace UI
} // namespace Wavestrap
