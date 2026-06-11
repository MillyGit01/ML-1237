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

#ifndef TREEMODEL_H
#define TREEMODEL_H

#include <QAbstractItemModel>
#include <QModelIndex>
#include <QVariant>
#include <QXmlStreamReader>

class DomNode;


#define I_COL_TAG_NAME      0
#define I_COL_TAG_VALUE     1
#define I_COL_TAG_MODIF     2



class TreeModelXml : public QAbstractItemModel
{
 Q_OBJECT
private:
    friend class QMyTreeView;
    bool globalCanEdit;
public:
    TreeModelXml(DomNode* i_root,QObject *parent = 0);
    ~TreeModelXml();

	QVariant data(const QModelIndex &index, int role) const;
	Qt::ItemFlags flags(const QModelIndex &index) const;
	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;
	QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const;
	QModelIndex parent(const QModelIndex &index) const;
	int rowCount(const QModelIndex &parent = QModelIndex()) const;
	int columnCount(const QModelIndex &parent = QModelIndex()) const;
    bool hasChildren(const QModelIndex &parent) const;
	bool setData(const QModelIndex & index, const QVariant & value, int role = Qt::EditRole);
    QList<DomNode*> FindTags(const QString& tag_name,DomNode* from=nullptr) const;
    const DomNode* GetRootNode() const { return rootNode; }
private:
    void setupModelData(DomNode* curNode, int position);
    DomNode* rootNode;
private slots:
    void OnGlobalCanEditChange(bool i_globalCanEdit);
};

#endif
