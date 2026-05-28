#include "NotificationWidget.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QTimer>
#include <QFont>

namespace Wavestrap {
namespace UI {

NotificationWidget::NotificationWidget(QWidget* parent)
    : QWidget(parent)
    , m_layout(nullptr)
    , m_messageLabel(nullptr)
    , m_closeButton(nullptr)
    , m_opacityEffect(nullptr)
    , m_animation(nullptr)
    , m_hideTimer(nullptr)
{
    setupUI();
    hide();
}

NotificationWidget::~NotificationWidget()
{
}

void NotificationWidget::setupUI()
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(400, 80);

    m_opacityEffect = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(m_opacityEffect);
    m_opacityEffect->setOpacity(0.0);

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(16, 12, 16, 12);

    m_messageLabel = new QLabel();
    QFont messageFont = m_messageLabel->font();
    messageFont.setPointSize(11);
    m_messageLabel->setFont(messageFont);
    m_messageLabel->setWordWrap(true);
    m_layout->addWidget(m_messageLabel);

    m_hideTimer = new QTimer(this);
    connect(m_hideTimer, &QTimer::timeout, this, [this]() {
        animateOut();
    });
}

void NotificationWidget::showNotification(const QString& message, NotificationType type)
{
    m_messageLabel->setText(message);
    m_messageLabel->setStyleSheet(QString("QLabel { color: %1; }").arg(getTypeColor(type)));

    // Position notification at top-right of parent
    if (parentWidget()) {
        move(parentWidget()->width() - width() - 20, 20);
    }

    show();
    animateIn();

    // Auto-hide after 3 seconds
    m_hideTimer->start(3000);
}

void NotificationWidget::animateIn()
{
    m_animation = new QPropertyAnimation(m_opacityEffect, "opacity");
    m_animation->setDuration(300);
    m_animation->setStartValue(0.0);
    m_animation->setEndValue(1.0);
    m_animation->start(QPropertyAnimation::DeleteWhenStopped);
}

void NotificationWidget::animateOut()
{
    m_animation = new QPropertyAnimation(m_opacityEffect, "opacity");
    m_animation->setDuration(300);
    m_animation->setStartValue(1.0);
    m_animation->setEndValue(0.0);
    
    connect(m_animation, &QPropertyAnimation::finished, this, [this]() {
        hide();
    });
    
    m_animation->start(QPropertyAnimation::DeleteWhenStopped);
}

QString NotificationWidget::getTypeColor(NotificationType type)
{
    switch (type) {
        case NotificationType::Info:
            return "#3B82F6";
        case NotificationType::Success:
            return "#22C55E";
        case NotificationType::Warning:
            return "#EAB308";
        case NotificationType::Error:
            return "#EF4444";
        default:
            return "#FFFFFF";
    }
}

} // namespace UI
} // namespace Wavestrap
