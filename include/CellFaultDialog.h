#pragma once

#include <QDialog>
#include <QListWidget>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include "Memory.h"

class InfoWindow;

class CellFaultDialog : public QDialog {
    Q_OBJECT

public:
    CellFaultDialog(Memory* mem, int cellAddress, QWidget *parent = nullptr);
    ~CellFaultDialog();

private slots:
    void onAddFaultClicked();
    void onFaultTypeChanged(int index);
    void onDeleteFault(int faultIndex);
    void showFaultInfo();
    void refreshFaultList();

private:
    Memory* memory;
    int address;
    FaultType currentType;

    QListWidget* faultListWidget;
    QComboBox* faultTypeBox;
    QSpinBox* auxBox;
    QLabel* auxLabel;
    QPushButton* infoBtn;
    QPushButton* addBtn;
    InfoWindow* infoWindow;

    void updateFields();
    QString getFaultDescription(FaultType type);
    QString faultToString(const Fault& f);
};
