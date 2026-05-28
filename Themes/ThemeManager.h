#pragma once

#include <QString>
#include <QColor>
#include <QMap>

namespace Wavestrap {
namespace Themes {

enum class Theme {
    Dark,
    Light,
    Cyberpunk,
    Midnight
};

struct ThemeColors {
    QColor background;
    QColor surface;
    QColor primary;
    QColor secondary;
    QColor accent;
    QColor text;
    QColor textSecondary;
    QColor border;
    QColor success;
    QColor warning;
    QColor error;
};

/**
 * @brief Manages application themes
 * 
 * Handles theme switching and color scheme management.
 */
class ThemeManager {
public:
    ThemeManager();
    ~ThemeManager();

    /**
     * @brief Set current theme
     * @param theme Theme to set
     */
    void setTheme(Theme theme);

    /**
     * @brief Get current theme
     * @return Current theme
     */
    Theme getCurrentTheme() const;

    /**
     * @brief Get theme colors
     * @return Current theme color palette
     */
    ThemeColors getColors() const;

    /**
     * @brief Get theme name
     * @param theme Theme
     * @return Theme name as string
     */
    static QString getThemeName(Theme theme);

    /**
     * @brief Get all available themes
     * @return List of all themes
     */
    static QList<Theme> getAllThemes();

    /**
     * @brief Apply theme to widget
     * @param widget Widget to apply theme to
     */
    void applyThemeToWidget(QWidget* widget);

    /**
     * @brief Get stylesheet for current theme
     * @return CSS stylesheet
     */
    QString getStylesheet() const;

private:
    Theme m_currentTheme;
    ThemeColors m_colors;

    void initializeThemeColors();
    ThemeColors getThemeColors(Theme theme) const;
};

} // namespace Themes
} // namespace Wavestrap
