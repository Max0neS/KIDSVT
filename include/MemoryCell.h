#pragma once

#include <QLabel>
#include <QMouseEvent>

class MemoryCell : public QLabel {
    Q_OBJECT

public:
    MemoryCell(int index, QWidget *parent = nullptr);
    void setIndex(int idx);
    int getIndex() const { return index; }

protected:
    void mousePressEvent(QMouseEvent *event) override;

signals:
    void cellClicked(int index);

private:
    int index;
};
