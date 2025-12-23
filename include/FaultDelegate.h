#ifndef FAULTDELEGATE_H
#define FAULTDELEGATE_H

#include <QStyledItemDelegate>

class FaultDelegate : public QStyledItemDelegate {
    Q_OBJECT
public:
    explicit FaultDelegate(QObject* parent = nullptr);

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;
};

#endif // FAULTDELEGATE_H
