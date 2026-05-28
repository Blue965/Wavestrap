#pragma once

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

namespace Wavestrap {
namespace UI {

enum class NotificationType {
    Info,
    Success,
    Warning,
    Error
};

/**
 * @brief Modern notification widget
 * 
 * Displays notifications with smooth animations.
 */
class NotificationWidget : public QWidget {
    Q_OBJECT

public:
    NotificationWidget(QWidget* parent = nullptr);
    ~NotificationWidget();

    void showNotification(const QString& message, NotificationType type);

private:
    void setupUI();
    void animateIn();
    void animateOut();
    QString getTypeColor(NotificationType type);

    QVBoxLayout* m_layout;
    QLabel* m_messageLabel;
    QPushButton* m_closeButton;
    QGraphicsOpacityEffect* m_opacityEffect;
    QPropertyAnimation* m_animation;
    QTimer* m_hideTimer;
};

} // namespace UI
} // namespace Wavestrap
