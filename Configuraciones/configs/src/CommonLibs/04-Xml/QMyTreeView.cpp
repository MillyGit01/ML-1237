#include "QMyTreeView.h"
#include "DomNode.h"
#include "treemodelxml.h"

QMyTreeView::QMyTreeView(QWidget *parent) : QTreeView(parent)
{
    setEditTriggers(QAbstractItemView::DoubleClicked);
    setExpandsOnDoubleClick(false);
}

void QMyTreeView::HideInvisibleItems(const QModelIndex& parent)
{
    TreeModelXml* modelPtr=(TreeModelXml*) model();
    int rows=modelPtr->rowCount(parent);
    for (int i=0;i<rows;i++)
    {
        DomNode *item = (DomNode*) modelPtr->index(i,0,parent).internalPointer();
        if (! item->IsVisible())
            setRowHidden(i,parent,true);
        HideInvisibleItems(modelPtr->index(i,0,parent));
    }
}

void QMyTreeView::drawRow(QPainter *painter, const QStyleOptionViewItem &options, const QModelIndex &index) const
{
    DomNode *item = (DomNode*)index.internalPointer();
    if (! item->IsVisible())
    {
        return;
    }
    QStyleOptionViewItem optionsModif(options);
    bool canEdit=item->IsWritable();
    optionsModif.font.setItalic(! canEdit);
    QTreeView::drawRow(painter,optionsModif,index);
}

