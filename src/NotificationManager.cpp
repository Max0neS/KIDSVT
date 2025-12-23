#include "NotificationManager.h"
#include "NotificationWidget.h"
#include <QWidget>

NotificationManager::NotificationManager(QWidget *parentWindow)
    : QObject(nullptr), parentWindow(parentWindow)
{
}

NotificationManager::~NotificationManager()
{
    for (NotificationWidget *notif : activeNotifications) {
        if (notif) {
            notif->deleteLater();
        }
    }
    activeNotifications.clear();
}

void NotificationManager::showNotification(const QString &message)
{
    if (!parentWindow) return;

    // УБРАНО: Жёсткое ограничение на MAX_NOTIFICATIONS
    // Теперь ограничение только по размеру экрана в updatePositions()

    NotificationWidget *notification = new NotificationWidget(message, nullptr);
    if (!notification) return;

    activeNotifications.append(notification);

    connect(notification, &QObject::destroyed, this, [this, notification]() {
        activeNotifications.removeAll(notification);
        updatePositions();
    });

    notification->show();
    notification->adjustSize();
    updatePositions();
}

void NotificationManager::updatePositions()
{
    if (!parentWindow) return;

    // Получаем глобальную позицию и размеры родительского окна
    QPoint parentPos = parentWindow->mapToGlobal(QPoint(0, 0));
    int parentWidth = parentWindow->width();
    int parentHeight = parentWindow->height();

    // Начальная позиция Y: отступ от верха (80px - под кнопками)
    int startY = 80;

    // Отступ справа
    int rightOffset = 20;

    // Отступ снизу (небольшой, чтобы не обрезалось)
    int bottomOffset = 10;

    int yPos = startY;

    for (NotificationWidget *notification : activeNotifications) {
        if (notification) {
            // Позиционируем справа
            int x = parentPos.x() + parentWidth - notification->width() - rightOffset;
            int y = parentPos.y() + yPos;

            // Проверяем, чтобы не выходило за пределы окна (оставляем только 10px снизу)
            int maxY = parentPos.y() + parentHeight - bottomOffset - notification->height();

            if (y > maxY) {
                // Если не влезает, скрываем это уведомление (но не удаляем!)
                notification->hide();
            } else {
                notification->move(x, y);
                notification->show();
                yPos += notification->height() + 12;  // Отступ между уведомлениями
            }
        }
    }
}
