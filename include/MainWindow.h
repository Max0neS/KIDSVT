#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QSpinBox>
#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <vector>
#include "Memory.h"
#include "Tests.h"
#include "MemoryCell.h"

class TestWindow;
class CellFaultDialog;
class NotificationManager;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void generateRandomFaults();
    void openTestWindow();
    void clearAllFaults();
    void changeMemorySize();
    void onCellClicked(int index);
    void goToPrevPage();
    void goToNextPage();

private:
    Memory memory;
    TestWindow* testWindow;
    CellFaultDialog* cellFaultDialog;
    NotificationManager* notificationManager;
    QWidget* gridWidget;
    std::vector<MemoryCell*> memoryLabels;
    QSpinBox* sizeBox;
    QPushButton* clearFaultsBtn;
    int currentPage;
    int pageSize;
    int totalPages;
    QPushButton* prevPageBtn;
    QPushButton* nextPageBtn;
    QLabel* pageLabel;

    QString faultTypeToString(FaultType t);
    void refreshMemoryGrid();
    void createMemoryGrid();
    void showCellInfo(int index);
    QFrame* createVerticalSeparator();
    QIcon createBlackIcon(const QString& svgPath);
};
