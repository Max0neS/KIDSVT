#pragma once

#include <QWidget>
#include <QLabel>
#include <QVariantAnimation>

class NotificationWidget : public QWidget {
    Q_OBJECT

public:
    NotificationWidget(const QString &message, QWidget *parent = nullptr);

private slots:
    void onTimeout();
    void onOpacityChanged(const QVariant &value);

private:
    QLabel *messageLabel;
    QVariantAnimation *opacityAnimation;
};
