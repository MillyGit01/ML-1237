#include "QAttrEditWidget.h"
#include "ui_QAttrEditWidget.h"
#include <QXmlStreamAttributes>
#include <QFocusEvent>
#include <QDebug>
#include <QLineEdit>

QAttrEditWidget::QAttrEditWidget(QXmlStreamAttributes* i_attr,QWidget *parent) :
    QTableWidget(parent)
{
    attrs=i_attr;
    setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(this,SIGNAL(itemSelectionChanged()),this,SLOT(OnItemSelChanged()));
    connect(this,SIGNAL(cellDoubleClicked(int,int)),this,SLOT(OnCellDoubleClicked(int,int)));

    setColumnCount(2);
    QTableWidgetItem *header;
    header = new QTableWidgetItem(tr("Atributo"));
    setHorizontalHeaderItem(0, header);
    header = new QTableWidgetItem(tr("Valor"));
    setHorizontalHeaderItem(1, header);

    verticalHeader()->hide();

    QTableWidgetItem *newItem;
    clearContents();

    //Leemos la fuente utilizada para calcular el ancho de las columnas.
    QFont fuente = font();
    int tamanio = fuente.pointSize();
    int length_name = horizontalHeaderItem(0)->text().length();
    int length_value = horizontalHeaderItem(1)->text().length();
    int row=0;
    //Leemos y pasamos los atributos a la tabla.

    setRowCount(attrs->count());
    for(int k = 0; k < attrs->count(); k++)
    {
        QXmlStreamAttribute attr = attrs->at(k);

        newItem = new QTableWidgetItem(tr("%1").arg(attr.name().toString()));
        setItem(row, 0, newItem);
        newItem = new QTableWidgetItem(tr("%1").arg(attr.value().toString()));
        setItem(row, 1, newItem);
        if(attr.name().toString().length() > length_name) length_name = attr.name().toString().length();
        if(attr.value().toString().length() > length_value) length_value = attr.value().toString().length();
        row++;
    }

    //Calculamos y fijamos el tamaño de las columnas.
    setColumnWidth(0, tamanio*length_name);
    setColumnWidth(1, tamanio*length_value);
}

QAttrEditWidget::~QAttrEditWidget()
{
}

void QAttrEditWidget::focusOutEvent(QFocusEvent *ev)
{
//   if (ev==nullptr)
//       qDebug() << "FORCE FOCUS OUT";
//   else
//       qDebug() << "FOCUS LOST DUE TO: " << (int) ev->reason();
   if (! this->isAncestorOf(QApplication::focusWidget()))
       emit editingFinished();
}

void QAttrEditWidget::OnItemSelChanged()
{
//    qDebug() << "ITEM SEL CHANGED";
    setFocus(Qt::OtherFocusReason);
}

void QAttrEditWidget::OnCellDoubleClicked(int row, int col)
{
    if (col==1)
    {
        QLineEdit* edit=new QLineEdit(viewport());
        connect(edit,SIGNAL(editingFinished()),this,SLOT(OnValueEditFinished()));
        edit->setGeometry(visualRect(model()->index(row,col)).marginsAdded(QMargins(2,2,2,2)));
        edit->setText(item(row,col)->text());
        edit->show();
        edit->setFocus();
//        qDebug() << "Editing attr: ";
    }
}

void QAttrEditWidget::OnValueEditFinished()
{
//    qDebug() << "Editing finished ";
    QLineEdit* edit=(QLineEdit*) sender();
    this->currentItem()->setText(edit->text());
    int row=currentItem()->row();
    QXmlStreamAttribute new_attr(item(row,0)->text(),currentItem()->text());
    attrs->takeAt(row);
    attrs->insert(row,new_attr);
    edit->deleteLater();
    if (QApplication::focusWidget()!=this && ! this->isAncestorOf(QApplication::focusWidget()))
		focusOutEvent(nullptr);
}
