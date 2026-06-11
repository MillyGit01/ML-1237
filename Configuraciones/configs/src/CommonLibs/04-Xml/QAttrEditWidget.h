#ifndef QATTREDITWIDGET_H
#define QATTREDITWIDGET_H

#include <QTableWidget>

class QXmlStreamAttributes;

class QAttrEditWidget : public QTableWidget
{
    Q_OBJECT
private:
    QXmlStreamAttributes* attrs;
public:
    explicit QAttrEditWidget(QXmlStreamAttributes* i_attr,QWidget *parent = 0);
    ~QAttrEditWidget();

    const QXmlStreamAttributes& GetAttrs() const { return *attrs; }
protected:
    void focusOutEvent(QFocusEvent *);
signals:
    void editingFinished();
private slots:
    void OnItemSelChanged();
    void OnCellDoubleClicked(int row,int col);
    void OnValueEditFinished();
};

#endif // QATTREDITWIDGET_H
