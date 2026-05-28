#pragma once

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QProgressBar>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

namespace Wavestrap {
namespace UI {

/**
 * @brief Premium splash screen
 * 
 Animated splash screen with logo and loading progress.
 */
class SplashScreen : public QWidget {
    Q_OBJECT

public:
    SplashScreen(QWidget* parent = nullptr);
    ~SplashScreen();

    void setProgress(int value);
    void setStatus(const QString& status);

public slots:
    void finish();

private:
    void setupUI();
    void animateIn();
    void animateOut();

    QVBoxLayout* m_layout;
    QLabel* m_logoLabel;
    QLabel* m_statusLabel;
    QProgressBar* m_progressBar;
    QGraphicsOpacityEffect* m_opacityEffect;
};

} // namespace UI
} // namespace Wavestrap
