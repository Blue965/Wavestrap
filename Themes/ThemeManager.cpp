#include "ThemeManager.h"
#include <QWidget>
#include <QApplication>

namespace Wavestrap {
namespace Themes {

ThemeManager::ThemeManager()
    : m_currentTheme(Theme::Dark)
{
    initializeThemeColors();
    m_colors = getThemeColors(m_currentTheme);
}

ThemeManager::~ThemeManager()
{
}

void ThemeManager::setTheme(Theme theme)
{
    m_currentTheme = theme;
    m_colors = getThemeColors(theme);
}

Theme ThemeManager::getCurrentTheme() const
{
    return m_currentTheme;
}

ThemeColors ThemeManager::getColors() const
{
    return m_colors;
}

QString ThemeManager::getThemeName(Theme theme)
{
    switch (theme) {
        case Theme::Dark:
            return "Dark";
        case Theme::Light:
            return "Light";
        case Theme::Cyberpunk:
            return "Cyberpunk";
        case Theme::Midnight:
            return "Midnight";
        default:
            return "Unknown";
    }
}

QList<Theme> ThemeManager::getAllThemes()
{
    return {
        Theme::Dark,
        Theme::Light,
        Theme::Cyberpunk,
        Theme::Midnight
    };
}

void ThemeManager::applyThemeToWidget(QWidget* widget)
{
    if (widget) {
        widget->setStyleSheet(getStylesheet());
    }
}

QString ThemeManager::getStylesheet() const
{
    QString css;
    
    // Main window
    css += "QWidget { background-color: " + m_colors.background.name() + "; color: " + m_colors.text.name() + "; }\n";
    
    // Buttons
    css += "QPushButton { background-color: " + m_colors.primary.name() + "; color: " + m_colors.text.name() + "; border-radius: 8px; padding: 8px 16px; border: none; }\n";
    css += "QPushButton:hover { background-color: " + m_colors.accent.name() + "; }\n";
    css += "QPushButton:pressed { background-color: " + m_colors.secondary.name() + "; }\n";
    
    // Line edits
    css += "QLineEdit { background-color: " + m_colors.surface.name() + "; color: " + m_colors.text.name() + "; border: 1px solid " + m_colors.border.name() + "; border-radius: 6px; padding: 6px; }\n";
    css += "QLineEdit:focus { border: 2px solid " + m_colors.accent.name() + "; }\n";
    
    // Combo boxes
    css += "QComboBox { background-color: " + m_colors.surface.name() + "; color: " + m_colors.text.name() + "; border: 1px solid " + m_colors.border.name() + "; border-radius: 6px; padding: 6px; }\n";
    
    // Scroll bars
    css += "QScrollBar:vertical { background-color: " + m_colors.surface.name() + "; width: 12px; border-radius: 6px; }\n";
    css += "QScrollBar::handle:vertical { background-color: " + m_colors.border.name() + "; border-radius: 6px; }\n";
    css += "QScrollBar::handle:vertical:hover { background-color: " + m_colors.accent.name() + "; }\n";
    
    // Group boxes
    css += "QGroupBox { background-color: " + m_colors.surface.name() + "; border: 1px solid " + m_colors.border.name() + "; border-radius: 8px; margin-top: 12px; padding-top: 12px; }\n";
    css += "QGroupBox::title { subcontrol-origin: margin; subcontrol-position: top left; padding: 0 8px; color: " + m_colors.textSecondary.name() + "; }\n";
    
    // Check boxes
    css += "QCheckBox { color: " + m_colors.text.name() + "; }\n";
    css += "QCheckBox::indicator { width: 18px; height: 18px; border: 2px solid " + m_colors.border.name() + "; border-radius: 4px; background-color: " + m_colors.surface.name() + "; }\n";
    css += "QCheckBox::indicator:checked { background-color: " + m_colors.primary.name() + "; border-color: " + m_colors.primary.name() + "; }\n";
    
    // Labels
    css += "QLabel { color: " + m_colors.text.name() + "; }\n";
    css += "QLabel[secondary=\"true\"] { color: " + m_colors.textSecondary.name() + "; }\n";
    
    // Progress bars
    css += "QProgressBar { background-color: " + m_colors.surface.name() + "; border: 1px solid " + m_colors.border.name() + "; border-radius: 6px; text-align: center; }\n";
    css += "QProgressBar::chunk { background-color: " + m_colors.primary.name() + "; border-radius: 6px; }\n";
    
    // Tool tips
    css += "QToolTip { background-color: " + m_colors.surface.name() + "; color: " + m_colors.text.name() + "; border: 1px solid " + m_colors.border.name() + "; border-radius: 4px; padding: 4px; }\n";
    
    return css;
}

void ThemeManager::initializeThemeColors()
{
    // Colors will be initialized when theme is set
}

ThemeColors ThemeManager::getThemeColors(Theme theme) const
{
    ThemeColors colors;
    
    switch (theme) {
        case Theme::Dark:
            colors.background = QColor(18, 18, 24);
            colors.surface = QColor(28, 28, 36);
            colors.primary = QColor(59, 130, 246);
            colors.secondary = QColor(99, 102, 241);
            colors.accent = QColor(139, 92, 246);
            colors.text = QColor(255, 255, 255);
            colors.textSecondary = QColor(163, 163, 170);
            colors.border = QColor(51, 51, 61);
            colors.success = QColor(34, 197, 94);
            colors.warning = QColor(234, 179, 8);
            colors.error = QColor(239, 68, 68);
            break;
            
        case Theme::Light:
            colors.background = QColor(255, 255, 255);
            colors.surface = QColor(243, 244, 246);
            colors.primary = QColor(59, 130, 246);
            colors.secondary = QColor(99, 102, 241);
            colors.accent = QColor(139, 92, 246);
            colors.text = QColor(17, 24, 39);
            colors.textSecondary = QColor(107, 114, 128);
            colors.border = QColor(229, 231, 235);
            colors.success = QColor(34, 197, 94);
            colors.warning = QColor(234, 179, 8);
            colors.error = QColor(239, 68, 68);
            break;
            
        case Theme::Cyberpunk:
            colors.background = QColor(10, 10, 20);
            colors.surface = QColor(20, 20, 40);
            colors.primary = QColor(0, 255, 255);
            colors.secondary = QColor(255, 0, 255);
            colors.accent = QColor(255, 255, 0);
            colors.text = QColor(0, 255, 255);
            colors.textSecondary = QColor(150, 150, 200);
            colors.border = QColor(0, 255, 255);
            colors.success = QColor(0, 255, 128);
            colors.warning = QColor(255, 255, 0);
            colors.error = QColor(255, 0, 128);
            break;
            
        case Theme::Midnight:
            colors.background = QColor(8, 8, 16);
            colors.surface = QColor(16, 16, 32);
            colors.primary = QColor(100, 100, 255);
            colors.secondary = QColor(150, 100, 255);
            colors.accent = QColor(200, 100, 255);
            colors.text = QColor(220, 220, 255);
            colors.textSecondary = QColor(150, 150, 200);
            colors.border = QColor(50, 50, 100);
            colors.success = QColor(100, 255, 150);
            colors.warning = QColor(255, 200, 100);
            colors.error = QColor(255, 100, 100);
            break;
    }
    
    return colors;
}

} // namespace Themes
} // namespace Wavestrap
