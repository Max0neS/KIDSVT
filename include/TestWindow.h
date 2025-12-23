#ifndef TESTWINDOW_H
#define TESTWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include "Memory.h"

class InfoWindow;
class NotificationManager;

class TestWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit TestWindow(Memory *mem, QWidget *parent = nullptr);

private slots:
    void showTestInfo();
    void runSelectedTest();
    void showTestHistory();

private:
    void addLogItem(const QString &text);
    void addStyledLogItem(const QString &text, const QString &color = "#E0E0E0", bool bold = false, int fontSize = 10);  // ДОБАВЛЕНО
    void addHistoryItem(const QString &testName, bool passed, int errors);

    QString getTestTitle(const QString &testName);
    QString getTestDescription(const QString &testName);

    Memory *memory;
    QComboBox *testComboBox;
    QPushButton *infoBtn;
    QPushButton *runBtn;
    QPushButton *historyBtn;
    QListWidget *logView;
    QListWidget *testHistory;
    InfoWindow *infoWindow;
    NotificationManager *notificationManager;
};

#endif // TESTWINDOW_H
