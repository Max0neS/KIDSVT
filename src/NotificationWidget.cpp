#include "NotificationWidget.h"
#include <QVBoxLayout>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsDropShadowEffect>

NotificationWidget::NotificationWidget(const QString &message, QWidget *parent)
    : QWidget(parent), messageLabel(nullptr), opacityAnimation(nullptr)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setObjectName("NotificationWidget");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    messageLabel = new QLabel(message);
    if (messageLabel) {
        messageLabel->setWordWrap(true);
        messageLabel->setMaximumWidth(350);
        messageLabel->setMinimumWidth(200);
        messageLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        messageLabel->setStyleSheet(
            "QLabel {"
            "  background-color: #2B2D31;"          // Тёмно-серый фон
            "  color: #E0E0E0;"                     // Светлый текст
            "  border: 2px solid #8B5CF6;"          // Фиолетовая рамка
            "  border-radius: 10px;"
            "  padding: 14px 16px;"
            "  font-size: 13px;"
            "  font-weight: 500;"
            "  font-family: 'Inter', 'Segoe UI', sans-serif;"
            "}"
            );

        // Добавляем тень для современного вида
        auto *shadowEffect = new QGraphicsDropShadowEffect(this);
        shadowEffect->setBlurRadius(25);                      // Увеличено для тёмной темы
        shadowEffect->setXOffset(0);
        shadowEffect->setYOffset(5);                          // Чуть больше
        shadowEffect->setColor(QColor(0, 0, 0, 120));        // Чёрная тень с прозрачностью
        messageLabel->setGraphicsEffect(shadowEffect);

        layout->addWidget(messageLabel);
    }

    setLayout(layout);
    adjustSize();

    // Анимация появления
    auto *fadeInAnimation = new QPropertyAnimation(this, "windowOpacity");
    fadeInAnimation->setDuration(250);                        // Немного медленнее
    fadeInAnimation->setStartValue(0.0);
    fadeInAnimation->setEndValue(1.0);
    fadeInAnimation->setEasingCurve(QEasingCurve::OutCubic); // Плавная кривая
    fadeInAnimation->start(QAbstractAnimation::DeleteWhenStopped);

    // Анимация исчезновения
    opacityAnimation = new QVariantAnimation(this);
    opacityAnimation->setDuration(400);
    opacityAnimation->setStartValue(1.0);
    opacityAnimation->setEndValue(0.0);
    opacityAnimation->setEasingCurve(QEasingCurve::InCubic); // Плавная кривая
    connect(opacityAnimation, &QVariantAnimation::valueChanged, this, &NotificationWidget::onOpacityChanged);

    // Автоматическое закрытие через 4 секунды
    QTimer::singleShot(4000, this, &NotificationWidget::onTimeout);
}

void NotificationWidget::onTimeout()
{
    if (opacityAnimation) {
        opacityAnimation->start();
    }
}

void NotificationWidget::onOpacityChanged(const QVariant &value)
{
    double opacity = value.toDouble();
    setWindowOpacity(opacity);

    if (opacity <= 0.0) {
        deleteLater();
    }
}
