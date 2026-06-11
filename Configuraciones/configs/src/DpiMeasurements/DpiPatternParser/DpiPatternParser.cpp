/****************************************************************************
* Copyright (c) 2021   DSI PLUS                                              *
*                                                                           *
* All rights reserved.                                                      *
*                                                                           *
* Redistribution and use in source and/or binary forms, with or without     *
* modification, are NOT permitted without specific prior written permission.*
*                                                                           *
* Redistributions in binary form must reproduce the above copyright	        *
* notice, this list of conditions and the following disclaimer in the       *
* documentation and/or other materials provided with the distribution.      *
*                                                                           *
* Neither the name of DSI+ nor the names of its contributor                 *
* may be used to endorse or promote products derived from this              *
* software without specific prior written permission.                       *
*                                                                           *
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS       *
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT         *
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR     *
* A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT      *
* OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,     *
* SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT           *
* LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,     *
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON         *
* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR        *
* TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF        *
* THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH      *
* DAMAGE.                                                                   *
 ****************************************************************************/

/**
 * @file DpiPatternParser.cpp
 * @author Daniel Pérez García
 * @date 2021/6/18
 */


#include "DpiPatternParser.h"
#include <DpiHorizontalSurface/DpiHorizontalSurface.h>
#include <DpiCornerSurface/DpiCornerSurface.h>
#include <03-DSIplusUtil/LogCompose.h>

DpiPatternParser::DpiPatternParser(QObject *parent) : QObject(parent)
{

}

bool DpiPatternParser::parse(Sm::MeasurementPoolPtr meas)
{
	QList<Sm::Measurement*> measurements = meas->getCalculatedMeasurements();
	mIsPatternOK = true;
	for(Sm::Measurement* m : qAsConst(measurements))
	{

		if(m->name().compare("Poro diámetro guía") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro diámetro guía- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
			}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;

			//			qreal diam;
			//			qreal depth;
			//			bool ok = false;

			//			for(auto aux : qAsConst(resultsValues))
			//			{
			//				diam = aux.first;
			//				depth = aux.second;
			//			}

//			int porepos = selectPore(resultsValues);
//			for(int i = 0; i < resultsValues.count(); i++)
//			{
//				if(i == porepos)
//				{
//					//TODO generar xml del tag del defecto
//				}
//				else
//					out.append(resultstStr[porepos]);
//			}


		}
		else if(m->name().compare("Poro cara de amarre") == 0)
			{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
				{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro cara de amarre- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
				}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
			}
		else if(m->name().compare("Poro exterior del sombrero") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro exterior del sombrero- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
		}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
		}
		else if(m->name().compare("Poro pista superior") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro pista superior- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
		}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
	}
		else if(m->name().compare("Poro diámetro externo (esquina superior)") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro diámetro externo (esquina superior)- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
			}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
		}
		else if(m->name().compare("Poro diámetro externo (esquina ventana)") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro diámetro externo (esquina ventana)- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
			}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
		}
		else if(m->name().compare("Poro pista inferior") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro pista inferior- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
			}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
		}
		else if(m->name().compare("Poro diametro interior pista inferior") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro diametro interior pista inferior- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
			}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
		}
		else if(m->name().compare("Poro curva") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro curva- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
			}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
		}
		else if(m->name().compare("Poro interior del sombrero") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro interior del sombrero- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
			}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
		}
		else if(m->name().compare("Poro apoyo cubo") == 0)
		{
			QStringList resultstStr = m->resultsData(); // Proteger si está vacio
			if(resultstStr.isEmpty())
			{
				DSI_LOG_ERROR(TR("%1 - No results in pattern pore -Poro apoyo cubo- ").arg(this->metaObject()->className()));
				mIsPatternOK = false;
				break;
			}
			auto resultsValues = this->parseTags(resultstStr);
			if(resultsValues.count() < 1)
				mIsPatternOK = false;
		}
	}
	return mIsPatternOK;
}


DpiPatternParser::DefectList DpiPatternParser::parseTags(QStringList tags)
{
	DefectList list;
	QDomDocument doc;
	doc.setContent(tags.join(" "));

	QDomElement docElem = doc.documentElement();
	QDomNode n = docElem;

	while(!n.isNull())
	{
		QDomElement e = n.toElement();
		if(!e.isNull())
		{
			QString tagName = e.tagName();
			if(tagName.compare("Defect") == 0)
			{
				qreal diam = e.attribute("diameter").toDouble();
				qreal depth = e.attribute("depth").toDouble();
				list.append(QPair<qreal,qreal>(diam,depth));
			}
		}
		n = n.nextSibling();
	}

	return list;
}

int DpiPatternParser::selectPore(DpiPatternParser::DefectList)
{

}

