#include <QApplication>
#include <QStyleFactory>
#include <QFont>
#include <QDir>
#include "UI/MainWindow.h"
#include "UI/SplashScreen.h"
#include "Utils/Logger.h"

using namespace Wavestrap;

int main(int argc, char *argv[])
{
    // Enable high DPI scaling
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication app(argc, argv);

    // Set application info
    app.setApplicationName("Wavestrap FastFlags Manager");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("Wavestrap");

    // Set fusion style for consistent look across platforms
    app.setStyle(QStyleFactory::create("Fusion"));

    // Set default font
    QFont appFont("Segoe UI", 10);
    app.setFont(appFont);

    // Create splash screen
    UI::SplashScreen splash;
    splash.show();
    splash.setStatus("Loading application...");
    splash.setProgress(20);

    // Process events to show splash screen
    app.processEvents();

    // Initialize logger
    Utils::Logger* logger = Utils::Logger::instance();
    logger->info("Wavestrap FastFlags Manager v1.0.0");
    logger->info("Initializing...");

    splash.setProgress(40);
    splash.setStatus("Detecting Roblox installation...");
    app.processEvents();

    splash.setProgress(60);
    splash.setStatus("Loading UI components...");
    app.processEvents();

    // Create main window
    UI::MainWindow mainWindow;
    
    splash.setProgress(80);
    splash.setStatus("Finalizing...");
    app.processEvents();

    splash.setProgress(100);
    splash.finish();

    // Show main window after splash
    QTimer::singleShot(600, &mainWindow, &UI::MainWindow::show);

    logger->success("Application started successfully");

    return app.exec();
}
