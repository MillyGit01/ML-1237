#ifndef QXMLTREEVIEWER_H
#define QXMLTREEVIEWER_H

#include <QWidget>
#include <QXmlStreamReader>
#include "04-Xml/procesaconfiguracionxml.h"
#include "DomNode.h"

class TreeModelXml;

namespace Ui {
class QXmlTreeEditor;
}

class QXmlTreeEditor : public QWidget
{
    Q_OBJECT

public:
    explicit QXmlTreeEditor(QWidget *parent = 0);
    ~QXmlTreeEditor();
    bool Initialize(const QString& i_filename,int root_index);
    bool SaveFile(const QString& filenameIn);
    QString GetDocument() const;
    void execute(bool i_isReadOnly);
    bool isModified(){return this->modified;}
    bool IsReadOnly() { return this->isReadOnly; }
    bool SetReadOnly(bool i_isReadOnly);
    NodePtrList Find(const QString& tag);
    bool Modify(DomNode* node,const QString& value);
    void ShowHideCloseButton(bool);
    void ShowHideSaveButton(bool);
private:
    int WriteNode(const DomNode*, QXmlStreamWriter*,int) const;
private slots:
    void on_arbolVariables_clicked(const QModelIndex &index);

    void on_pushButtonSave_clicked();
    void on_pushButtonClose_clicked();
    void on_arbolVariables_pressed(const QModelIndex &index);

    void on_arbolVariables_doubleClicked(const QModelIndex &index);
    void OnValueEditFinished();
    void OnModifEditFinished();

private:
    DomNode *item_selected;
    TreeModelXml *model;
    bool modified;
    bool isReadOnly;
    QString filename;

    Ui::QXmlTreeEditor *ui;
    CProcesaConfiguracionXml *xml;
public:
    static bool CanEdit(QObject* ptThis);
private:
    bool CanEdit();
};

#endif // QXMLTREEVIEWER_H
