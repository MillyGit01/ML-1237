#ifndef QMYTREEVIEW_H
#define QMYTREEVIEW_H

#include <QTreeView>

class QMyTreeView : public QTreeView
{
    Q_OBJECT
public:
    explicit QMyTreeView(QWidget *parent = 0);
    void HideInvisibleItems(const QModelIndex& parent=QModelIndex());
protected:
    virtual void drawRow(QPainter *painter, const QStyleOptionViewItem &options, const QModelIndex &index) const;
signals:

public slots:
};

#endif // QMYTREEVIEW_H
