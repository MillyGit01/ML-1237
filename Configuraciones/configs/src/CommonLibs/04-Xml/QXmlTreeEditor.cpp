#include "QXmlTreeEditor.h"
#include "ui_QXmlTreeEditor.h"
#include <QDebug>
#include <QFile>
#include <QMenu>
#include "iostream"
#include "treemodelxml.h"
#include "procesaconfiguracionxml.h"

#include <QLineEdit>
#include "QAttrEditWidget.h"

using namespace std;

QXmlTreeEditor::QXmlTreeEditor(QWidget *parent) :
    QWidget(parent),
    item_selected(nullptr),
    model(nullptr),
    ui(new Ui::QXmlTreeEditor)
{
    isReadOnly=true;
    ui->setupUi(this);
}

QXmlTreeEditor::~QXmlTreeEditor()
{
    delete ui;
}

/**
 * @brief QXmlTreeEditor::Initialize Carga los datos de un documento XML, se comprueba si input corresponde a un nombre de archivo, si es así se carga la información desde el archivo,
 * si no se corresponde a un nombre de archivo de intenta cargar la información suponiendo que input es el documento XML en si mismo.
 * @param input
 * @param root_index
 * @return
 */
bool QXmlTreeEditor::Initialize(const QString& input,int root_index)
{
    filename=input;
    if(model != nullptr)
        delete model;
    if(input.length() == 0)
    {
        this->xml = CProcesaConfiguracionXml::factoryProcesaConfiguracion();
    }else{
        this->xml = new CProcesaConfiguracionXml();
        if(QFile::exists(input))
            this->xml->LoadFile(input);
        else
            this->xml->LoadData(input);
    }
    model = new TreeModelXml(this->xml->GetRootNode(root_index),this);
    modified=false;
    ui->pushButtonSave->setEnabled(false);

    return true;
}

/**
 * @brief QXmlTreeEditor::ShowHideCloseButton Oculta y  desactiva o muestra y activa el botón de cerrar el diálogo.
 * @param value
 */
void QXmlTreeEditor::ShowHideCloseButton(bool value)
{
    if(value)
    {
        this->ui->pushButtonClose->show();
        this->ui->pushButtonClose->setEnabled(true);
    }else{
        this->ui->pushButtonClose->hide();
        this->ui->pushButtonClose->setEnabled(false);
    }
}

/**
 * @brief QXmlTreeEditor::ShowHideSaveButton Oculta y  desactiva o muestra y activa el botón de guardar los datos.
 * @param value
 */
void QXmlTreeEditor::ShowHideSaveButton(bool value)
{
    if(value)
    {
        this->ui->pushButtonSave->show();
        this->ui->pushButtonSave->setEnabled(true);
    }else{
        this->ui->pushButtonSave->hide();
        this->ui->pushButtonSave->setEnabled(false);
    }
}

void QXmlTreeEditor::on_pushButtonClose_clicked()
{
    this->close();
}

bool QXmlTreeEditor::SaveFile(const QString& filenameIn)
{
    if (! filenameIn.isEmpty())
        filename=filenameIn;
    QFile archivo(filename);
    archivo.copy(filename+"_back");
    archivo.open(QIODevice::WriteOnly | QFile::Text);
    QXmlStreamWriter writer(&archivo);
    writer.setAutoFormatting(true);
    writer.writeStartDocument();
    const DomNode* root = this->model->GetRootNode();
    this->WriteNode(root, &writer,0);
    writer.writeEndDocument();
    archivo.close();
    modified=false;
    ui->pushButtonSave->setEnabled(false);
    return 0;
}

QString QXmlTreeEditor::GetDocument() const
{
    QByteArray output;
    QXmlStreamWriter writer(&output);
    writer.setAutoFormatting(true);
    writer.writeStartDocument();
    const DomNode* root = this->model->GetRootNode();
    this->WriteNode(root, &writer,0);
    writer.writeEndDocument();
    return output;
}

/**
 * @brief QXmlTreeEditor::WriteNodes Método recursivo para escribir la estructura del archivo xml.
 * @param nodos
 * @param writer
 * @return
 */
int QXmlTreeEditor::WriteNode(const DomNode* nodo, QXmlStreamWriter *writer,int indent) const
{
    writer->writeStartElement(nodo->GetTag(false));
    writer->writeAttributes(nodo->GetAttributes(true));
    writer->writeCharacters(nodo->GetText());
    if (nodo->GetText().isEmpty())
    {
        writer->writeCharacters("\r\n"+QString((indent+(nodo->GetChildren().count()>0 ? 1 : 0)) *writer->autoFormattingIndent(),QChar(' ')));
    }

    NodePtrList::const_iterator itnodo = nodo->GetChildren().begin();
    while(itnodo != nodo->GetChildren().end())
    {

        this->WriteNode((*itnodo), writer,indent+1);
        itnodo++;
    }
    writer->writeEndElement();
    return 0;
}

/**
 * @brief QXmlTreeEditor::execute Carga el árbol del documento xml y muestra el diálogo.
 */
void QXmlTreeEditor::execute(bool i_isReadOnly)
{
    isReadOnly=i_isReadOnly;
    //Creamos el modelo de arbol con las etiquetas.
    //TreeModel model(&this->xmlReader);
    this->ui->arbolVariables->setModel(this->model);
    this->ui->arbolVariables->HideInvisibleItems();
    this->ui->arbolVariables->setAlternatingRowColors(true);
//    this->ui->arbolVariables->setColumnWidth(0, -1);
    this->ui->arbolVariables->setColumnWidth(0, 350);
    this->ui->arbolVariables->setColumnWidth(1, 100);
    this->ui->arbolVariables->setColumnWidth(2, 100);
    this->ui->arbolVariables->expandAll();
    on_arbolVariables_clicked(QModelIndex());

    //    this->exec();
}

bool QXmlTreeEditor::SetReadOnly(bool i_isReadOnly)
{
    this->isReadOnly=i_isReadOnly;
    ui->pushButtonSave->setEnabled(modified && ! isReadOnly);

    return isReadOnly;
}

NodePtrList QXmlTreeEditor::Find(const QString &tag)
{
    NodePtrList list=model->FindTags(tag);
    return list;
}

bool QXmlTreeEditor::Modify(DomNode *node, const QString &value)
{
    node->SetText(value);
    modified=true;

    return true;
}

void QXmlTreeEditor::on_arbolVariables_clicked(const QModelIndex &index)
{
    DomNode *item = static_cast<DomNode*>(index.internalPointer());
    this->item_selected = item;
}

bool QXmlTreeEditor::CanEdit(QObject* ptThis)
{
    return ((QXmlTreeEditor*) ptThis)->CanEdit();
}

bool QXmlTreeEditor::CanEdit()
{
    return !isReadOnly;
}

void QXmlTreeEditor::on_pushButtonSave_clicked()
{
    this->SaveFile(filename);
}

void QXmlTreeEditor::on_arbolVariables_pressed(const QModelIndex &index)
{
    if (QApplication::mouseButtons()==Qt::RightButton)
    {
        DomNode *node = static_cast<DomNode*>(index.internalPointer());
        this->item_selected = node;
        if (node->CanAppend())
        {
            QMenu contextMenu(this);
            contextMenu.addAction("Añadir "+node->AppendableItem()+" ...");

            QAction *action=contextMenu.exec(QCursor::pos());
//            if (action!=nullptr)
//            {
//                qDebug() << "Appending to node: " << node->GetTag() << "item = " << node->AppendableItem();
//            }
        }
    }
}


void QXmlTreeEditor::on_arbolVariables_doubleClicked(const QModelIndex &index)
{

    DomNode *node = static_cast<DomNode*>(index.internalPointer());
    this->item_selected = node;
    if (! node->IsWritable()  || IsReadOnly())
        return;

    if (index.column()==I_COL_TAG_VALUE &&  ! node->GetText().isEmpty())
    {
        QLineEdit* edit=new QLineEdit(ui->arbolVariables->viewport());
        connect(edit,SIGNAL(editingFinished()),this,SLOT(OnValueEditFinished()));
        edit->setGeometry(ui->arbolVariables->visualRect(index).marginsAdded(QMargins(2,2,2,2)));
        edit->setText(node->GetText());
        edit->show();
        edit->setFocus();
//        qDebug() << "Editing node: " << node->GetTag();
    }
    if (index.column()==I_COL_TAG_MODIF && node->GetAttributes().count()>0)
    {
        QAttrEditWidget* modif=new QAttrEditWidget(node->GetAttributesPtr(),ui->arbolVariables->viewport());
        connect(modif,SIGNAL(editingFinished()),this,SLOT(OnModifEditFinished()));
        QRect geom=ui->arbolVariables->visualRect(index).marginsAdded(QMargins(2,2,2,22+node->GetAttributes().count()*ui->arbolVariables->visualRect(index).height()));
        if (geom.right()>=ui->arbolVariables->rect().width())
            geom.translate(ui->arbolVariables->rect().width()-geom.right(),0);
        if (geom.bottom()>=ui->arbolVariables->rect().height())
            geom.translate(0,ui->arbolVariables->rect().height()-geom.bottom());
        modif->setGeometry(geom);
        modif->setFocus();
        modif->show();
    }

}

void QXmlTreeEditor::OnValueEditFinished()
{
    QLineEdit* edit=(QLineEdit*) sender();
    this->item_selected->SetText(edit->text());
    modified=true;
    ui->pushButtonSave->setEnabled(true);
    edit->deleteLater();
}

void QXmlTreeEditor::OnModifEditFinished()
{
    QAttrEditWidget* edit=(QAttrEditWidget*) sender();
    modified=true;
    ui->pushButtonSave->setEnabled(true);
    edit->deleteLater();
}



