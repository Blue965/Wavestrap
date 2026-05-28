#include "SplashScreen.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QFont>
#include <QTimer>

namespace Wavestrap {
namespace UI {

SplashScreen::SplashScreen(QWidget* parent)
    : QWidget(parent)
    , m_layout(nullptr)
    , m_logoLabel(nullptr)
    , m_statusLabel(nullptr)
    , m_progressBar(nullptr)
    , m_opacityEffect(nullptr)
{
    setupUI();
    animateIn();
}

SplashScreen::~SplashScreen()
{
}

void SplashScreen::setupUI()
{
    setFixedSize(600, 400);
    setWindowFlags(Qt::FramelessWindowHint | Qt::SplashScreen);
    setAttribute(Qt::WA_TranslucentBackground);

    m_opacityEffect = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(m_opacityEffect);
    m_opacityEffect->setOpacity(0.0);

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(40, 40, 40, 40);
    m_layout->setSpacing(20);

    // Logo
    m_logoLabel = new QLabel("🌊 Wavestrap");
    QFont logoFont = m_logoLabel->font();
    logoFont.setPointSize(36);
    logoFont.setBold(true);
    m_logoLabel->setFont(logoFont);
    m_logoLabel->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_logoLabel);

    QLabel* subtitleLabel = new QLabel("FastFlags Manager");
    QFont subtitleFont = subtitleLabel->font();
    subtitleFont.setPointSize(14);
    subtitleLabel->setFont(subtitleFont);
    subtitleLabel->setAlignment(Qt::AlignCenter);
    subtitleLabel->setProperty("secondary", true);
    m_layout->addWidget(subtitleLabel);

    m_layout->addStretch();

    // Status
    m_statusLabel = new QLabel("Initializing...");
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setProperty("secondary", true);
    m_layout->addWidget(m_statusLabel);

    // Progress bar
    m_progressBar = new QProgressBar();
    m_progressBar->setMaximumHeight(6);
    m_progressBar->setTextVisible(false);
    m_progressBar->setValue(0);
    m_layout->addWidget(m_progressBar);

    m_layout->addStretch();
}

void SplashScreen::setProgress(int value)
{
    m_progressBar->setValue(value);
}

void SplashScreen::setStatus(const QString& status)
{
    m_statusLabel->setText(status);
}

void SplashScreen::animateIn()
{
    QPropertyAnimation* animation = new QPropertyAnimation(m_opacityEffect, "opacity");
    animation->setDuration(500);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->start(QPropertyAnimation::DeleteWhenStopped);
}

void SplashScreen::animateOut()
{
    QPropertyAnimation* animation = new QPropertyAnimation(m_opacityEffect, "opacity");
    animation->setDuration(500);
    animation->setStartValue(1.0);
    animation->setEndValue(0.0);
    
    connect(animation, &QPropertyAnimation::finished, this, [this]() {
        close();
    });
    
    animation->start(QPropertyAnimation::DeleteWhenStopped);
}

void SplashScreen::finish()
{
    setProgress(100);
    setStatus("Ready!");
    
    QTimer::singleShot(500, this, &SplashScreen::animateOut);
}

} // namespace UI
} // namespace Wavestrap
