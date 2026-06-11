/********************************************************************
============================================================================
 Name        :
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 25/9/2015
 Copyright   : 2015 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2015, DSI+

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

#ifndef CPROCESACONFIGURACIONXML_H
#define CPROCESACONFIGURACIONXML_H

#include <QString>
#include <QMap>
#include <QList>
#include "DomNode.h"

#ifdef Q_OS_WIN
#include <stdint.h>
#endif

#define PARAM_SEPARATOR "#"

class CProcesaConfiguracionXml
{
	public:
		static CProcesaConfiguracionXml *factoryProcesaConfiguracion();

		CProcesaConfiguracionXml();
		~CProcesaConfiguracionXml();
		int LoadData(QString data, bool append = false);
		int LoadFile(QString filename);
		int CloseFile();
                bool SaveFile(const QString& filenameIn);
		bool GetParameter(const QString& field, QStringList *values, QList< QMap<QString, QString> > *attrs = nullptr);
		bool GetParameter(const QString& field,QString* value,QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, QChar* value,QChar def,QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, int8_t* value,int def, QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, int16_t* value,int def, QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, int32_t* value,int def, QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, float* value, float def, QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, double* value, double def, QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, QVector<double>* value, QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, QVector<int> *value, QMap<QString, QString> *attrs=nullptr, int match_attr_value=0);
		bool GetParameter(const QString& field, QVector3D* value,QVector3D def,QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, QRect* value, QMap<QString, QString>* attrs=nullptr,int match_attr_value=0);
		bool GetParameter(const QString& field, bool *value, bool def, QMap<QString, QString> *attrs=nullptr, int match_attr_value=0);

		bool GetAttribute(const QString& field, const QString& attrName, QString* value);
		bool GetAttribute(const QString& field, const QString& attrName, int8_t* value, int def);
		bool GetAttribute(const QString& field, const QString& attrName, int16_t* value, int def);
		bool GetAttribute(const QString& field, const QString& attrName, int32_t* value, int def);
		bool GetAttribute(const QString& field, const QString& attrName, float* value, double def);
		bool GetAttribute(const QString& field, const QString& attrName, double* value, double def);
		bool GetAttribute(const QString& field, const QString& attrName, bool* value, bool def);
		bool GetAttribute(const QString& field, const QString& attrName, QColor* value, QColor def);

		bool GetRootAttributeOrInternalField(const QString& attr_or_field,QString* value);
		bool GetRootAttributeOrInternalField(const QString& attr_or_field,QChar* value,QChar def);
		bool GetRootAttributeOrInternalField(const QString& attr_or_field,int8_t* value,int8_t def);
		bool GetRootAttributeOrInternalField(const QString& attr_or_field,int16_t* value,int16_t def);
		bool GetRootAttributeOrInternalField(const QString& attr_or_field,int32_t* value,int32_t def);
		bool GetRootAttributeOrInternalField(const QString& attr_or_field,float* value,float def);
		bool GetRootAttributeOrInternalField(const QString& attr_or_field,double* value,double def);
		bool GetRootAttributeOrInternalField(const QString& attr_or_field,bool* value,bool def);

		bool SetParameter(const QString& field,const QString& new_value,int match_attr_value=0);
		void SendToLog(bool toLog){this->sendToLog = toLog;}
		bool isInitialized(){return this->inicializado;}
		QString GetFilename(int index) const {return this->filenames[index];}

		void PrintDom();

		bool RemoveRootNode(const QString& nodeName);
	private:

		QString mLastAccessedField="";//!< Almacena el último field accedido

		bool GetParameterInt(NodePtrList& root, QStringList field, QStringList *values, QList< QMap<QString, QString> > *attrs = nullptr);
		NodePtrList ReadNextTags(DomNode* parent,QXmlStreamReader *xml, QString tagName);
		DomNode* FindNode(NodePtrList& root, QString tag,int match_attr_value) const;
		NodePtrList FindNodes(NodePtrList& root, QString tag);
		void PrintNode(DomNode*) const;
                int WriteNode(const DomNode* nodo, QXmlStreamWriter *writer,int indent) const;
		QString GetXml(DomNode *node, int i_tab) const;

		static bool ToBool(const QString& value,bool* isOk=nullptr);
	private:
		QStringList filenames;
		NodePtrList roots;   //!< Nodos raíz.
		bool sendToLog;
		static CProcesaConfiguracionXml* configuracion_singleton;
		bool inicializado,is_subconfig;
	public:
		const DomNode* GetRootNode(int index) const;
		DomNode* GetRootNode(int index);
		int GetRootsCount() { return roots.count(); }
		QString lastAccessedField() const;

		CProcesaConfiguracionXml GetSubConfig(const QString &field, QMap<QString, QString>* attrs=nullptr,int match_attr_value=0) const;
		QList<CProcesaConfiguracionXml> GetSubConfigItemList(const QString& field) const;

		bool AddParameter(const QString& new_field,const QString& value);
		QString GetXml(int index_root=0,int i_tab=0) const;
};

#define DSI_LOADFILE_XML(__XML__) CProcesaConfiguracionXml::factoryProcesaConfiguracion()->LoadFile(__XML__)
#define DSI_GET_XML(__FIELD__,__VBLE__,__DEFAULT__) CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(__FIELD__,__VBLE__,__DEFAULT__)


#endif // CPROCESACONFIGURACIONXML_H
