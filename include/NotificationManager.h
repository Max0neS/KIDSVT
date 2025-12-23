#pragma once

#include <QObject>
#include <QList>

class NotificationWidget;
class QWidget;

class NotificationManager : public QObject {
    Q_OBJECT

public:
    explicit NotificationManager(QWidget *parentWindow);
    ~NotificationManager();
    
    void showNotification(const QString &message);

private:
    void updatePositions();
    
    QWidget *parentWindow;
    QList<NotificationWidget*> activeNotifications;
    static const int MAX_NOTIFICATIONS = 6;
    static const int OFFSET_X = 15;
    static const int OFFSET_Y = 15;
};
