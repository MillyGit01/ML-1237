#ifndef DOMNODE_H
#define DOMNODE_H

#include <QString>
#include <QXmlStreamAttributes>
#include "treemodelxml.h"

class CProcesaConfiguracionXml;
class DomNode;

typedef QList<DomNode*> NodePtrList;


class DomNode
{
public:
    friend bool TreeModelXml::setData(const QModelIndex & index, const QVariant & value, int /* role */);
    friend class CProcesaConfiguracionXml;
    friend class QXmlTreeEditor;
    friend class TreeModelXml;

//    friend class ProcesaConfiguracionXml;
//    friend class TreeModelXml;
private:
    QString tag,translated_tag;

    QXmlStreamAttributes all_attrs,hidden_attrs,visible_attrs;
    QString text;
    NodePtrList children;
    DomNode* parent;
    bool is_writable,is_visible,has_translation;
    QString can_append_child;
    QString tooltip;
public:
    DomNode(DomNode* i_parent);
    ~DomNode();
    void Clear();

    const DomNode* GetParent() const { return parent; }
    const DomNode* GetChild(int index) const;
    const NodePtrList& GetChildren() const { return children; }
    int MyIndexInParent() const;

    const QString& GetText() const { return text; }
    const QString& GetTag(bool translated=true) const;
    const QXmlStreamAttributes& GetAttributes(bool also_hidden=false) const;
    QString GetAttributesAsText() const;
    bool IsWritable();
    bool IsVisible();
    bool HasTranslation() { return has_translation; }
    void SetAttributes(const QXmlStreamAttributes& i_attr,bool also_hidden=false);

private:
    DomNode* GetParent() { return parent; }
    void SetChildren(const NodePtrList& i_children);
    NodePtrList& GetChildren() { return children; }
    DomNode* GetChild(int index);
    void SetText(const QString& i_text) { text=i_text; }
    void SetTag(const QString& i_tag) { tag=i_tag; }
    QXmlStreamAttributes* GetAttributesPtr() { return &visible_attrs; }

    bool CanAppend() const  { return ! can_append_child.isEmpty(); }
    const QString& AppendableItem() const { return can_append_child; }
};

#endif // DOMNODE_H
