/********************************************************************
============================================================================
 Name        : treemodel.h
 Author      : Jorge Marina (DSI+)
 Version     : 1.0
 Date		 : 2012-06-04
 Copyright   : 2012 DSI+
 WEB		 : http://www.dsiplus.es
 Description : Estructura de un árbol de visualización para mostrar las
 diferentes variables de un archivo de configuración
============================================================================
http://www.dsiplus.es

Copyright (c) 2012, DSI+

All rights reserved.

Redistribution and use in source and/or binary forms, with or without
modification, are NOT permitted without specific prior written permission.

Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

Neither the name of DSI+ nor the names of its contributors
may be used to endorse or promote products derived from this
software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

********************************************************************/

#include <QtGui>

#include "treemodelxml.h"
#include "iostream"
#include "procesaconfiguracionxml.h"

using namespace std;
TreeModelXml::TreeModelXml(DomNode* i_root, QObject *parent)
    : QAbstractItemModel(parent)
{
    rootNode=i_root;
    globalCanEdit=false;

    setupModelData(rootNode, 0);
}

TreeModelXml::~TreeModelXml()
{
}

int TreeModelXml::columnCount(const QModelIndex &parent) const
{
    return 3;

    if (parent.isValid())
    {
        DomNode* node=static_cast<DomNode*>(parent.internalPointer());
        if (node->GetText().isEmpty())
            return 1;
        if (node->GetAttributes().count()>0)
            return 3;
        return 2;
    }
    else
        return 1;
}

bool TreeModelXml::hasChildren(const QModelIndex &parent) const
{
    const DomNode *parentNode;
    if (!parent.isValid())
        parentNode = rootNode;
    else
        parentNode = static_cast<DomNode*>(parent.internalPointer());

    return parentNode->GetChildren().count() > 0;
}

QVariant TreeModelXml::data(const QModelIndex &index, int role) const
{
	if (!index.isValid())
		return QVariant();

	DomNode* node=static_cast<DomNode*>(index.internalPointer());

	if (role == Qt::ToolTipRole)
		return QVariant(node->tooltip);



    if (role != Qt::DisplayRole)
        return QVariant();



    switch (index.column())
    {
    case I_COL_TAG_NAME:
        return QVariant(node->GetTag());
    case I_COL_TAG_VALUE:
        return QVariant(node->GetText());
    case I_COL_TAG_MODIF:
        return QVariant(node->GetAttributesAsText());
    }
    return QVariant(QString());

}

Qt::ItemFlags TreeModelXml::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return 0;
    DomNode* node=static_cast<DomNode*>(index.internalPointer());

    if (globalCanEdit && node->IsWritable())
        return Qt::ItemIsEnabled | Qt::ItemIsSelectable  | Qt::ItemIsEditable;

    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

QVariant TreeModelXml::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
    {
        switch (section)
        {
        case I_COL_TAG_NAME:
            return QVariant("Tag");
        case I_COL_TAG_VALUE:
            return QVariant("Valor");
        case I_COL_TAG_MODIF:
            return QVariant("Modificadores");
        }
    }
    return QVariant();
}

QModelIndex TreeModelXml::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    const DomNode* parentNode;

    if (!parent.isValid())
        parentNode = rootNode;
    else
        parentNode = static_cast<DomNode*>(parent.internalPointer());

    const DomNode *childNode = parentNode->GetChild(row);
    if (childNode)
        return createIndex(row, column,(void*) childNode);
    else
        return QModelIndex();
}

QModelIndex TreeModelXml::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    const DomNode *childNode = static_cast<DomNode*>(index.internalPointer());
    if (childNode==nullptr)
        return QModelIndex();

    const DomNode *parentNode = childNode->GetParent();

    if (parentNode == nullptr)
        return QModelIndex();
    if (parentNode == rootNode)
        return QModelIndex();

    return createIndex(parentNode->MyIndexInParent(), 0,(void*) parentNode);
}

int TreeModelXml::rowCount(const QModelIndex &parent) const
{
    const DomNode *parentNode;
    if (!parent.isValid())
        parentNode = rootNode;
    else
        parentNode = static_cast<DomNode*>(parent.internalPointer());

    return parentNode->GetChildren().count();
}

bool TreeModelXml::setData(const QModelIndex & index, const QVariant & value, int /* role */)
{
    DomNode *node = static_cast<DomNode*>(index.internalPointer());

    switch (index.column())
    {
    case I_COL_TAG_NAME:
        node->SetTag(value.toString());
        break;
    case I_COL_TAG_VALUE:
        node->SetText(value.toString());
        break;
    }
	emit dataChanged(index, index);
    return true;
}

NodePtrList TreeModelXml::FindTags(const QString &tag_name,DomNode* from) const
{
    NodePtrList result;
    if (from==nullptr)
        from=rootNode;
    if (from->GetTag(false).compare(tag_name, Qt::CaseInsensitive) == 0)
        result << from;
    for (int i=0;i<from->GetChildren().count();i++)
        result << FindTags(tag_name,from->GetChildren().at(i));
    return result;
}

void TreeModelXml::setupModelData(DomNode* curNode,int position)
{
}

void TreeModelXml::OnGlobalCanEditChange(bool i_globalCanEdit)
{

}

