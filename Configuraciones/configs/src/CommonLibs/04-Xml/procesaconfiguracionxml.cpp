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

#include "procesaconfiguracionxml.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QXmlStreamReader>
#include <QRect>
#include <QMessageBox>
#include <QDebug>
#include "iostream"

CProcesaConfiguracionXml *CProcesaConfiguracionXml::configuracion_singleton = nullptr;

/**
 * Función estática de tipo factory para acceder a una instancia estática de la clase de procesamiento de
 * configuración, de este modo no es necesario pasar el puntero de la clase a cada uno de los sitios de la
 * aplicación donde sea necesario leer algún parámetro de configuración. Si es la primera llamada se invoca
 * al constructor de la clase para inicializar la instancia, será necesario entonces ordenar la lectura del
 * archivo.
 * \return puntero a la instancia estática de la clase de procesamiento de configuración.
 */
CProcesaConfiguracionXml *CProcesaConfiguracionXml::factoryProcesaConfiguracion()
{
	if(configuracion_singleton == nullptr)
	{
		configuracion_singleton = new CProcesaConfiguracionXml();
		//QMessageBox::information(nullptr,"AVISO","Creating new CProcesaConfiguracionXml object");
	}
	return configuracion_singleton;
}

CProcesaConfiguracionXml::CProcesaConfiguracionXml()
	: sendToLog(false), inicializado(false),is_subconfig(false)
{

}

CProcesaConfiguracionXml::~CProcesaConfiguracionXml()
{
	if (is_subconfig)
		return;
	for (NodePtrList::iterator it=roots.begin();it!=roots.end();it++)
	{
		(*it)->Clear();
		delete *it;
	}
}

int CProcesaConfiguracionXml::LoadData(QString data, bool append)
{
	if(!append)
	{
		for (NodePtrList::iterator it=roots.begin();it!=roots.end();it++)
		{
			(*it)->Clear();
			delete *it;
		}
		this->roots.clear();
	}
	QString new_filename="config.xml";
	QFile fid;
	fid.setFileName(data);
	if(fid.exists())    //Si es un archivo leemos su contenido.
	{
		new_filename=data;
		fid.open(QFile::ReadOnly);
		data = fid.readAll();
		fid.close();
	}
	QXmlStreamReader xml;
	xml.addData(data);
	xml.readNext();
	if(xml.hasError())
	{
		QMessageBox::critical(nullptr, "Config file", QString("Configuration file '%1', has an error in line %2, column %3, error text '%4'").arg(new_filename).arg(xml.lineNumber()).arg(xml.columnNumber()).arg(xml.errorString()));
		DSI_LOG_ERROR("XML error line: " << xml.lineNumber() << ", column: " << xml.columnNumber() << ", message: " << xml.errorString());
		return -2;
	}
	QXmlStreamReader::TokenType type = xml.readNext();
	if(type == QXmlStreamReader::StartElement)
	{
		this->roots << this->ReadNextTags(nullptr,&xml, xml.name().toString());
		this->filenames << new_filename;
	}
	inicializado = true;
	return 0;
}

bool ResolveInclusions(QByteArray& data_in_out,const QString& file_path)
{
	int indexStart,indexEnd;
	for (indexStart=0;indexStart>=0;)
	{
		indexStart=data_in_out.indexOf("<xi:include",indexStart);
		if (indexStart<0)
			break;
		indexEnd=data_in_out.indexOf("/>");
		if (indexEnd<0)
			return false;
		indexEnd+=2;
		QString info=data_in_out.mid(indexStart,indexEnd-indexStart);
		data_in_out.remove(indexStart,indexEnd-indexStart);
		QString filename=file_path+"/"+info.section("href=\"",1,1).section("\"",0,0);
		QFile archivo(filename);
		if (!archivo.exists())
			return false;
		if (! archivo.open(QIODevice::ReadOnly))
			return false;
		QByteArray data_read=archivo.readAll();
		archivo.close();
		int iRemoveStart,iRemoveEnd;
		iRemoveStart=data_read.indexOf("<?");
		if (iRemoveStart>=0)
		{
			iRemoveEnd=data_read.indexOf("?>");
			if (iRemoveEnd<0)
				return false;
			data_read.remove(iRemoveStart,iRemoveEnd+2-iRemoveStart);
		}
		if (! ResolveInclusions(data_read,QFileInfo(filename).absolutePath()))
			return false;
		data_in_out.insert(indexStart,data_read);
		indexStart+=data_read.count();
	}

	return true;
}

int CProcesaConfiguracionXml::LoadFile(QString filenameIn)
{
	this->filenames.clear();
	for (NodePtrList::iterator it=roots.begin();it!=roots.end();it++)
	{
		(*it)->Clear();
		delete *it;
	}
	this->roots.clear();
	QFile archivo(filenameIn);
	if(!archivo.exists())
		return -1;
	archivo.open(QIODevice::ReadOnly | QFile::Text);
	//QTextStream st(&archivo);
	QXmlStreamReader xml;
	xml.addData(archivo.readAll());
	xml.readNext();
	if(xml.hasError())
	{
		DSI_LOG_ERROR("XML error line: " << xml.lineNumber() << ", column: " << xml.columnNumber() << ", message: " << xml.errorString());
		return -2;
	}
	QXmlStreamReader::TokenType type = xml.readNext();
	while (type==QXmlStreamReader::Comment)
		type= xml.readNext();
	if (type == QXmlStreamReader::StartElement)
	{
		this->roots = this->ReadNextTags(nullptr,&xml, xml.name().toString());
		this->filenames << filenameIn;
	}
	if(xml.hasError())
	{
		DSI_LOG_ERROR("XML error line: " << xml.lineNumber() << ", column: " << xml.columnNumber() << ", message: " << xml.errorString());
		return -2;
	}
	inicializado = true;
	return 0;
}

int CProcesaConfiguracionXml::CloseFile()
{
	if(!this->isInitialized())
		return -1;
	this->roots.clear();
	return 0;
}

bool CProcesaConfiguracionXml::SaveFile(const QString& filenameIn)
{
    QFile archivo(filenameIn);
    archivo.copy(filenameIn+"_back");
    archivo.open(QIODevice::WriteOnly | QFile::Text);

    QXmlStreamWriter writer(&archivo);
    writer.setAutoFormatting(true);
    writer.writeStartDocument();

    const DomNode* root = this->GetRootNode(0);
    this->WriteNode(root, &writer,0);
    writer.writeEndDocument();
    archivo.close();

    return 0;
}

/**
 * @brief QXmlTreeEditor::WriteNodes Método recursivo para escribir la estructura del archivo xml.
 * @param nodos
 * @param writer
 * @return
 */
int CProcesaConfiguracionXml::WriteNode(const DomNode* nodo, QXmlStreamWriter *writer,int indent) const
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

NodePtrList CProcesaConfiguracionXml::ReadNextTags(DomNode* parent,QXmlStreamReader *xml, QString tagName)
{
	NodePtrList nodos;
	bool continuar = true;
	DomNode* nodo=nullptr;
	if(tagName.length() == 0)
		return nodos;
	QXmlStreamReader::TokenType type = QXmlStreamReader::StartElement;
	while(!xml->atEnd() && continuar)
	{
		if(xml->hasError())
		{
			continuar = false;
			return nodos;
		}
		if(type != QXmlStreamReader::StartElement && type != QXmlStreamReader::Characters)
		{
			if(type == QXmlStreamReader::EndElement)
			{
				if(nodo)
					nodos.append(nodo);
				else
				{
					continuar = false;
					continue;
				}
				nodo=nullptr;
			}
		}
		if(type == QXmlStreamReader::StartElement)
		{
			QString tag=xml->name().toString();
			if (tag=="dsi_include")
			{
				CProcesaConfiguracionXml include;
				QString filename=QFileInfo(filenames.last()).absolutePath()+"/"+xml->attributes().value("href");
				include.LoadFile(filename);
				include.is_subconfig=true;
				if (include.isInitialized())
				{
					if (nodo==nullptr)
						nodos.append(include.GetRootNode(0)->GetChildren());
					else
						nodo->GetChildren().append(include.GetRootNode(0)->GetChildren());
				}
				xml->skipCurrentElement();
				type = xml->readNext();
				continue;
			}
			if (xml->attributes().value("dsi_included")=="skip")
			{
				xml->skipCurrentElement();
				type = xml->readNext();
				continue;
			}
			if(nodo)
			{
				nodo->GetChildren().append(this->ReadNextTags(nodo,xml, tag));
				//                nodo->SetChildren(this->ReadNextTags(nodo,xml, tag));
				type = xml->tokenType();
				continue;
			}
			else
			{
				nodo=new DomNode(parent);
				nodo->SetTag(tag);
				nodo->SetAttributes(xml->attributes(),true);
			}
		}
		if(type == QXmlStreamReader::Characters && nodo)
		{
			nodo->SetText( xml->text().toString().trimmed());
		}
		type = xml->readNext();
	}

	return nodos;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, QString *value, QMap<QString, QString> *attrs,int match_attr_value)
{
	if(!this->inicializado)
		return false;

	mLastAccessedField=field;

	DomNode* node=nullptr;

	bool also_hidden=field.startsWith("(H)");

	QStringList tags = (also_hidden) ? field.mid(3).split("#") : field.split("#");
	NodePtrList* nodes = &this->roots;
	while(tags.count())
	{
		node = this->FindNode(*nodes, tags.takeLast(),match_attr_value);
		if(node!=nullptr && node->GetTag().length() && tags.count())
			nodes = &node->GetChildren();
	}
	if(node==nullptr || node->tag.length() == 0)
	{
		if(sendToLog)
		{
#ifdef __WIN32__ | __WIN64__
			printf("Param '%s' Not found\n", field.toStdString().c_str());
#else
			LogManager *log = LogManager::factoryLogManager();
			if(log != nullptr)
				DSI_LOG_WARNING("Param '"+field+"' Not found");

#endif
		}
		return false;
	}
	if(value != nullptr)
		(*value) = node->GetText();
	if(attrs != nullptr)
	{
		const QXmlStreamAttributes& node_attr=node->GetAttributes(also_hidden);
		attrs->clear();
		QXmlStreamAttributes::const_iterator itA = node_attr.begin();
		while(itA != node_attr.end())
		{
			attrs->insert(itA->name().toString().toLower(), itA->value().toString());
			itA++;
		}
	}
	return true;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, QChar *value, QChar def, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret || valueStr.length()!=1)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr[0];
	return ret;
}

/**
 * @brief CProcesaConfiguracionXml::GetParameter Busca el tag indicado según la secuencia del parámetro field, y devuelve todas las coincidencias que aparecen
 * en el documento xml. Los valores de texto los escribe como una lista de cadenas en "values" y los atributos como una lista de mapas de cadenas.
 * @param field
 * @param values
 * @param attrs
 * @return
 */
bool CProcesaConfiguracionXml::GetParameter(const QString &field, QStringList *values, QList<QMap<QString, QString> > *attrs)
{
	if(!this->inicializado)
		return false;
	QStringList tags = field.split("#");
	int ret = this->GetParameterInt(this->roots, tags, values, attrs);
	if(values->count() == 0 && sendToLog)
	{
#ifdef __WIN32__ | __WIN64__
		printf("Param '%s' Not found\n", field.toStdString().c_str());
#else
		LogManager *log = LogManager::factoryLogManager();
		if(log != nullptr)
			DSI_LOG_WARNING("Param '"+field+"' Not found");
#endif
		return false;
	}
	return ret;
}

bool CProcesaConfiguracionXml::GetParameterInt(NodePtrList& nodes, QStringList tags, QStringList *values, QList<QMap<QString, QString> > *attrs)
{
	NodePtrList nodesTmp = this->FindNodes(nodes, tags.takeLast());

	NodePtrList::iterator nIt = nodesTmp.begin();
	while(nIt != nodesTmp.end())
	{
		if(tags.count())
		{
			if((*nIt)->tag.length())
				this->GetParameterInt((*nIt)->children, tags, values, attrs);
		}else{
			if(values != nullptr)
				(*values) << (*nIt)->text.trimmed();
			if(attrs != nullptr)
			{
				QMap<QString, QString> attrsTmp;
				const QXmlStreamAttributes& node_attr=(*nIt)->GetAttributes();
				QXmlStreamAttributes::const_iterator itA = node_attr.begin();
				while(itA != node_attr.end())
				{
					attrsTmp.insert(itA->name().toString().toLower(), itA->value().toString());
					itA++;
				}
				(*attrs) << attrsTmp;
			}
		}
		nIt++;
	}
	return true;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, int8_t *value, int def, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toShort(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, int16_t *value, int def, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toShort(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, int32_t *value, int def, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toInt(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, float *value, float def, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toFloat(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, double *value, double def, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toDouble(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, QVector<double> *value, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	(*value) = QVector<double>();
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
		return false;
	if (! valueStr.startsWith('[') || !valueStr.endsWith(']'))
		return false;

	valueStr=valueStr.mid(1,valueStr.length()-2);
	valueStr.replace(',',' ');
	QTextStream stream(&valueStr);

	double v;
	while (stream.status()==QTextStream::Ok)
	{
		stream >> v;
		if (stream.status()==QTextStream::Ok)
			value->append(v);
	}

	return ret;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, QVector<int> *value, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	(*value) = QVector<int>();
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
		return false;
	if (valueStr.contains(':'))
	{
		int v1=valueStr.section(':',0,0).toInt();
		int v2=valueStr.section(':',1,1).toInt();
		for (int v=v1;v<=v2;v++)
			value->append(v);
		return true;
	}
	if (valueStr.startsWith('[') && valueStr.endsWith(']'))
	{
		valueStr=valueStr.mid(1,valueStr.length()-2);
		valueStr.replace(',',' ');
		QTextStream stream(&valueStr);

		int v;
		while (stream.status()==QTextStream::Ok)
		{
			stream >> v;
			if (stream.status()==QTextStream::Ok)
				value->append(v);
		}
		return true;
	}

	int v=valueStr.toInt(&ret);
	if (ret)
		value->append(v);
	return ret;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, QVector3D *value, QVector3D def, QMap<QString, QString> *attrs, int match_attr_value)
{
	QVector<double> aux;
	*value=def;
	if (GetParameter(field,&aux,attrs,match_attr_value))
	{
		if (aux.length()==3)
		{
			value->setX(aux[0]);
			value->setY(aux[1]);
			value->setZ(aux[2]);
			return true;
		}
	}

	return false;
}


bool CProcesaConfiguracionXml::GetParameter(const QString &field, QRect *value, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	(*value) = QRect();
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
		return false;
	if (! valueStr.startsWith('[') || !valueStr.endsWith(']'))
		return false;

	valueStr=valueStr.mid(1,valueStr.length()-2);
	valueStr.replace(',',' ');
	QTextStream stream(&valueStr);

	int x,y,w,h;
	while (stream.status()==QTextStream::Ok)
	{
		stream >> x >> y >> w >> h;
		if (stream.status()==QTextStream::Ok)
			value->setRect(x,y,w,h);
	}

	return ret;
}

bool CProcesaConfiguracionXml::GetParameter(const QString &field, bool *value, bool def, QMap<QString, QString> *attrs,int match_attr_value)
{
	QString valueStr;
	bool ret = this->GetParameter(field, &valueStr, attrs,match_attr_value);
	if(!ret)
	{
		*value = def;
		return false;
	}
	*value=ToBool(valueStr,&ret);
	if (!ret)
		*value=def;
	return ret;
}

bool CProcesaConfiguracionXml::GetRootAttributeOrInternalField(const QString &attr_or_field, QString *value)
{
	if (roots[0]->GetAttributes(true).hasAttribute(attr_or_field))
	{
		*value=roots[0]->GetAttributes(true).value(attr_or_field).toString();
		return true;
	}
	return GetParameter(attr_or_field+"#"+roots[0]->GetTag(false),value);
}

bool CProcesaConfiguracionXml::GetRootAttributeOrInternalField(const QString &attr_or_field, QChar *value,QChar def)
{
	QString str;
	if (GetRootAttributeOrInternalField(attr_or_field,&str))
	{
		*value=str[0];
		return true;
	}
	*value=def;
	return false;
}

bool CProcesaConfiguracionXml::GetRootAttributeOrInternalField(const QString &attr_or_field, int8_t *value,int8_t def)
{
	QString str;
	int v;
	bool ok;
	if (GetRootAttributeOrInternalField(attr_or_field,&str))
	{
		v=str.toInt(&ok);
		if (ok && v>=-128 && v<=127)
		{
			*value=v;
			return true;
		}
	}
	*value=def;
	return false;
}

bool CProcesaConfiguracionXml::GetRootAttributeOrInternalField(const QString &attr_or_field, int16_t *value,int16_t def)
{
	QString str;
	int v;
	bool ok;
	if (GetRootAttributeOrInternalField(attr_or_field,&str))
	{
		v=str.toInt(&ok);
		if (ok && v>=-32768 && v<=32767)
		{
			*value=v;
			return true;
		}
	}
	*value=def;
	return false;

}

bool CProcesaConfiguracionXml::GetRootAttributeOrInternalField(const QString &attr_or_field, int32_t *value,int32_t def)
{
	QString str;
	int v;
	bool ok;
	if (GetRootAttributeOrInternalField(attr_or_field,&str))
	{
		v=str.toInt(&ok);
		if (ok)
		{
			*value=v;
			return true;
		}
	}
	*value=def;
	return false;
}

bool CProcesaConfiguracionXml::GetRootAttributeOrInternalField(const QString &attr_or_field, float *value,float def)
{
	QString str;
	float v;
	bool ok;
	if (GetRootAttributeOrInternalField(attr_or_field,&str))
	{
		v=str.toFloat(&ok);
		if (ok)
		{
			*value=v;
			return true;
		}
	}
	*value=def;
	return false;
}

bool CProcesaConfiguracionXml::GetRootAttributeOrInternalField(const QString &attr_or_field, double *value,double def)
{
	QString str;
	double v;
	bool ok;
	if (GetRootAttributeOrInternalField(attr_or_field,&str))
	{
		v=str.toDouble(&ok);
		if (ok)
		{
			*value=v;
			return true;
		}
	}
	*value=def;
	return false;
}

bool CProcesaConfiguracionXml::GetRootAttributeOrInternalField(const QString &attr_or_field, bool *value,bool def)
{
	QString str;
	double v;
	bool ok;
	if (GetRootAttributeOrInternalField(attr_or_field,&str))
	{
		v=ToBool(str,&ok);
		if (ok)
		{
			*value=v;
			return true;
		}
	}
	*value=def;
	return false;
}

bool CProcesaConfiguracionXml::GetAttribute(const QString &field, const QString& attrName, QString *value)
{
	if(!this->inicializado)
		return false;
	QMap<QString, QString> attrs;
	QString valueStr;
	bool ret = this->GetParameter(field, &valueStr, &attrs);
	if(!ret)
	{
		if(sendToLog)
		{
#ifdef __WIN32__ | __WIN64__
			printf("Param '%s' Not found\n", field.toStdString().c_str());
#else
			LogManager *log = LogManager::factoryLogManager();
			if(log != nullptr)
				DSI_LOG_WARNING("Param '"+field+"' Not found");
#endif
		}
		return false;
	}
	if(value != nullptr)
		(*value) = attrs[attrName].trimmed();
	return true;
}

bool CProcesaConfiguracionXml::GetAttribute(const QString &field, const QString& attrName, int8_t *value, int def)
{
	QString valueStr;
	bool ret = this->GetAttribute(field, attrName, &valueStr);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toShort(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetAttribute(const QString &field, const QString& attrName, int16_t *value, int def)
{
	QString valueStr;
	bool ret = this->GetAttribute(field, attrName, &valueStr);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toShort(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetAttribute(const QString &field, const QString& attrName, int32_t *value, int def)
{
	QString valueStr;
	bool ret = this->GetAttribute(field, attrName, &valueStr);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toInt(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetAttribute(const QString &field, const QString& attrName, float *value, double def)
{
	QString valueStr;
	bool ret = this->GetAttribute(field, attrName, &valueStr);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toFloat(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetAttribute(const QString &field, const QString& attrName, double *value, double def)
{
	QString valueStr;
	bool ret = this->GetAttribute(field, attrName, &valueStr);
	if(!ret)
	{
		(*value) = def;
		return false;
	}
	(*value) = valueStr.toDouble(&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::GetAttribute(const QString &field, const QString& attrName, bool *value, bool def)
{
	QString valueStr;
	bool ret = this->GetAttribute(field, attrName, &valueStr);
	if(!ret)
	{
		(*value) = def;
		return false;
	}

	*value=ToBool(valueStr,&ret);
	if (!ret)
		*value=def;

	return ret;
}

bool CProcesaConfiguracionXml::GetAttribute(const QString &field, const QString& attrName, QColor *value, QColor def)
{
	QString valueStr;
	bool ret = this->GetAttribute(field, attrName, &valueStr);
	if(!ret)
	{
		(*value) = def;
		return false;
	}

	(*value) = ColorStyleString2QColor(valueStr,true,&ret);
	if(!ret)
		(*value) = def;
	return ret;
}

bool CProcesaConfiguracionXml::SetParameter(const QString &field, const QString &new_value, int match_attr_value)
{
	if (!this->inicializado)
		return false;
	DomNode* node=nullptr;

	bool also_hidden=field.startsWith("(H)");

	QStringList tags = (also_hidden) ? field.mid(3).split("#") : field.split("#");
	NodePtrList* nodes = &this->roots;
	while(tags.count())
	{
		node = this->FindNode(*nodes, tags.takeLast(),match_attr_value);
		if(node!=nullptr && node->GetTag().length() && tags.count())
			nodes = &node->GetChildren();
	}
	if(node==nullptr || node->tag.length() == 0)
	{
		if(sendToLog)
		{
#ifdef __WIN32__ | __WIN64__
			printf("Param '%s' Not found\n", field.toStdString().c_str());
#else
			LogManager *log = LogManager::factoryLogManager();
			if(log != nullptr)
				DSI_LOG_WARNING("Param '"+field+"' Not found");
#endif
		}
		return false;
	}

	node->SetText(new_value);
	return true;
}

DomNode* CProcesaConfiguracionXml::FindNode(NodePtrList& root, QString tag,int match_attr_value) const
{
	NodePtrList::iterator itD = root.begin();
	QString attr;
	if (tag.contains('(') && tag.contains(')'))
	{
		attr=tag.section('(',1,1).section(')',0,0);
		tag=tag.section('(',0,0);
	}
	while(itD != root.end())
	{

		if((*itD)->tag.compare(tag, Qt::CaseInsensitive) == 0)
		{
			if (attr.isEmpty())
				return (*itD);
			else
				if ((*itD)->GetAttributes().hasAttribute(attr) && (*itD)->GetAttributes().value(attr).toInt()==match_attr_value)
					return (*itD);
		}
		itD++;
	}
	return nullptr;
}

NodePtrList CProcesaConfiguracionXml::FindNodes(NodePtrList& root, QString tag)
{
	NodePtrList nodes;
	NodePtrList::iterator itD = root.begin();
	while(itD != root.end())
	{
		if((*itD)->tag.compare(tag, Qt::CaseInsensitive) == 0)
			nodes << (*itD);
		itD++;
	}
	return nodes;
}

void CProcesaConfiguracionXml::PrintDom()
{
	for(int k = 0; k < this->roots.count(); k++)
	{
		this->PrintNode(this->roots[k]);
	}
}

QString CProcesaConfiguracionXml::GetXml(DomNode *node,int i_tab) const
{
	QString txt;
	txt=QString(i_tab,QChar('\t'))+"<"+node->GetTag(false);
	for(int k = 0; k < node->GetAttributes(true).count(); k++)
		txt+=" "+node->GetAttributes(true)[k].name().toString()+"=\""+node->GetAttributes(true)[k].value().toString()+"\"";
	txt+=">";
	int n=node->children.count();
	if (n>0)
		txt+="\n"; // +QString(i_tab+1,QChar('\t'));
	txt+=node->GetText();

	for(int k = 0; k < n; k++)
		txt+=GetXml(node->children[k],i_tab+1);
	if (n>0)
		txt+=QString(i_tab,QChar('\t'));
	txt+="</"+node->tag+">\n";
	return txt;
}

bool CProcesaConfiguracionXml::ToBool(const QString &value, bool *isOk)
{
	if (value.compare("true",Qt::CaseInsensitive)==0)
	{
		if (isOk!=nullptr)
			*isOk=true;
		return true;
	}
	else if (value.compare("false",Qt::CaseInsensitive)==0)
	{
		if (isOk!=nullptr)
			*isOk=true;
		return false;
	}

	if (isOk!=nullptr)
		*isOk=false;
	return false;
}

QString CProcesaConfiguracionXml::GetXml(int index_root,int i_tab) const
{
	QString txt;
	if (index_root>=0 && index_root<roots.count())
	{
		txt=GetXml(roots[index_root],i_tab);
	}
	return txt;
}

bool CProcesaConfiguracionXml::RemoveRootNode(const QString &nodeName)
{
	for(int k = 0; k < this->roots.count(); k++)
	{
		if (roots[k]->tag==nodeName)
		{
			delete roots.takeAt(k);
			return true;
		}
	}
	return false;
}

QString CProcesaConfiguracionXml::lastAccessedField() const
{
	return mLastAccessedField;
}

void CProcesaConfiguracionXml::PrintNode(DomNode *node) const
{
	std::cout << "Tag: '" << node->tag.toStdString() << "' Attrs (";
	for(int k = 0; k < node->GetAttributes(true).count(); k++)
		std::cout << node->GetAttributes(true)[k].name().toString().toStdString() << "='" << node->GetAttributes(true)[k].value().toString().toStdString() << "'; ";
	std::cout << "), Text: '" << node->text.toStdString() << "'" << std::endl;
	for(int k = 0; k < node->children.count(); k++)
		this->PrintNode(node->children[k]);
}

DomNode *CProcesaConfiguracionXml::GetRootNode(int index)
{
	if (index>=0 && index<roots.count())
		return roots[index];
	return nullptr;
}

const DomNode *CProcesaConfiguracionXml::GetRootNode(int index) const
{
	if (index>=0 && index<roots.count())
		return roots[index];
	return nullptr;
}


CProcesaConfiguracionXml CProcesaConfiguracionXml::GetSubConfig(const QString &field, QMap<QString, QString> *attrs, int match_attr_value) const
{
	CProcesaConfiguracionXml subConfig;
	DomNode* node=nullptr;

	bool also_hidden=field.startsWith("(H)");

	QStringList tags = (also_hidden) ? field.mid(3).split("#") : field.split("#");
	NodePtrList* nodes =( NodePtrList* )&this->roots;
	while(tags.count())
	{
		node = this->FindNode(*nodes, tags.takeLast(),match_attr_value);
		if(node!=nullptr && node->GetTag().length() && tags.count())
			nodes = &node->GetChildren();
	}

	if (node!=nullptr && node->tag.length()>0)
	{
		subConfig.roots << node;
		subConfig.inicializado=true;
		subConfig.is_subconfig=true;
	}

	return subConfig;
}

QList<CProcesaConfiguracionXml> CProcesaConfiguracionXml::GetSubConfigItemList(const QString &field) const
{
	QList<CProcesaConfiguracionXml> list;

	NodePtrList nodes=roots[0]->children;
	for (int j=0;j<nodes.count();j++)
	{
		if (nodes[j]->tag==field)
		{
			CProcesaConfiguracionXml subConfig;
			subConfig.roots << nodes[j];
			subConfig.inicializado=true;
			subConfig.is_subconfig=true;
			list.append(subConfig);
		}
	}

	return list;
}

bool CProcesaConfiguracionXml::AddParameter(const QString &new_field, const QString &value)
{
	DomNode* node=nullptr;

	bool also_hidden=new_field.startsWith("(H)");

	QStringList tags = (also_hidden) ? new_field.mid(3).split("#") : new_field.split("#");
	QString new_tag=tags.takeFirst();
	NodePtrList* nodes = &this->roots;
	bool can_append=false;

	if (tags.count()==0 && ! inicializado && roots.count()==0)
	{
		can_append=true;
		inicializado=true;
	}
	else if (tags.count()>0 && inicializado && roots.count()>0)
	{
		while(tags.count())
		{
			QString tag=tags.takeLast();
			node = this->FindNode(*nodes,tag,-1);
			if(node!=nullptr && node->GetTag().length() && tags.count())
				nodes = &node->GetChildren();
		}
		can_append=(node!=nullptr && node->tag.length()>0);
		nodes=&node->GetChildren();
	}

	if (can_append)
	{
		DomNode* new_node=new DomNode(nullptr);
		new_node->SetTag(new_tag);
		new_node->SetText(value);
		nodes->append(new_node);
		return true;
	}
	return false;
}
