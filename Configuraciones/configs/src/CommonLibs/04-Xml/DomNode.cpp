#include "DomNode.h"



DomNode::DomNode(DomNode *i_parent)
{
    parent=i_parent;
    Clear();
}

DomNode::~DomNode()
{
    for (int i=0;i<children.count();i++)
        delete children[i];
}

void DomNode::Clear()
{
    is_writable=is_visible=true;
    has_translation=false;
    tag = "";
    translated_tag="";
    all_attrs.clear();
    hidden_attrs.clear();
    visible_attrs.clear();
    text = "";
    can_append_child="";
    for (int i=0;i<children.count();i++)
        delete children[i];
    children.clear();
}

const DomNode *DomNode::GetChild(int index) const
{
    if (index>=0 && index<children.count())
        return children[index];
    return nullptr;
}

void DomNode::SetChildren(const NodePtrList &i_children)
{
    for (int i=0;i<children.count();i++)
        delete children[i];
    children.clear();
    children=i_children;
}

DomNode *DomNode::GetChild(int index)
{
    if (index>=0 && index<children.count())
        return children[index];
    return nullptr;
}

int DomNode::MyIndexInParent() const
{
    if (parent==nullptr)
        return 0;
    for (int i=0;i<parent->children.count();i++)
    {
        if (parent->children[i]==this)
            return i;
    }
    return -1;
}


const QString &DomNode::GetTag(bool translated) const
{
    if (translated && has_translation)
        return translated_tag;
    return tag;
}

const QXmlStreamAttributes &DomNode::GetAttributes(bool also_hidden) const
{
    if (also_hidden)
        return all_attrs;
    else
        return visible_attrs;
}

QString DomNode::GetAttributesAsText() const
{
    QString attr;
    for (int i=0;i<visible_attrs.count();i++)
    {
        attr += visible_attrs[i].name().toString() +"=\""+visible_attrs[i].value().toString() +"\" ";
    }
    return attr;
}

void DomNode::SetAttributes(const QXmlStreamAttributes &i_attr,bool also_hidden)
{
    all_attrs.clear();
    visible_attrs.clear();
    if (also_hidden)
    {
        hidden_attrs.clear();
        is_writable=true;
        is_visible=true;
        has_translation=false;
        can_append_child="";
    }

    for (int i=0;i<i_attr.count();i++)
    {
        if (also_hidden)
        {
            if (i_attr[i].name()=="show")
            {
                is_visible=(i_attr[i].value()=="true");
                hidden_attrs << i_attr[i];
                continue;
            }
            if (i_attr[i].name()=="edit")
            {
                is_writable=(i_attr[i].value()=="true");
                hidden_attrs << i_attr[i];
                continue;
            }
            if (i_attr[i].name()=="trans")
            {
                has_translation=true;
                translated_tag=i_attr[i].value().toString();
                hidden_attrs << i_attr[i];
                continue;
            }
            if (i_attr[i].name()=="append")
            {
                can_append_child=i_attr[i].value().toString();
                hidden_attrs << i_attr[i];
                continue;
            }
            if (i_attr[i].name()=="tooltip")
            {
                tooltip=i_attr[i].value().toString();
                hidden_attrs << i_attr[i];				
                continue;
            }
        }

        visible_attrs << i_attr[i];
    }

    all_attrs=hidden_attrs;
    for (int i=0;i<visible_attrs.count();i++)
       all_attrs.append(visible_attrs[i]);

    if (parent)
    {
        is_visible &=  parent->is_visible;
        is_writable &= parent->is_writable;
    }

//    if (also_hidden)
//    {
//        if (! is_visible)
//            SetNotVisible();
//        if (! is_writable)
//            SetNotWritable();
//    }
}

bool DomNode::IsWritable()
{
    return is_writable;
}

bool DomNode::IsVisible()
{
    return is_visible;
}

//void DomNode::SetNotVisible()
//{
//    is_visible=false;
//    for (int i=0;i<children.count();i++)

//}

