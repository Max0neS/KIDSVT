#include "MemoryCell.h"

MemoryCell::MemoryCell(int idx, QWidget *parent)
    : QLabel(parent), index(idx)
{
    setText(QString::number(idx));
    setCursor(Qt::PointingHandCursor);
}

void MemoryCell::setIndex(int idx)
{
    index = idx;
    setText(QString::number(idx));
}

void MemoryCell::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        emit cellClicked(index);
    }
    QLabel::mousePressEvent(event);
}
