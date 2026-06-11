/********************************************************************
============================================================================
 Name        : Filter.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 16/01/2019
 Copyright   : 2019 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2019, DSI+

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
#include "Filter.h"
#include <QDebug>

Filter::~Filter()
{

}
void Filter::Apply(const QList<double>& data, QList<double>& out)
{
	int nData  = data.count();
	QVector<double> filterIn = data.toVector();
	QVector<double> filterOut(nData);

	this->Apply(filterIn.data(),nData,filterOut.data());

	out = filterOut.toList();
}

void Filter::Apply(const QVector<double>& data, QVector<double>& out)
{
	int nData  = data.count();
	out.resize(nData);
	this->Apply(data.data(),nData,out.data());
}

void Filter::Apply(const cv::Mat& data, cv::Mat& out)
{
	if(data.rows > 1 || data.type() != CV_64F)
	{
		qDebug() << ("Los datos de entrada deben ser un vector fila CV_64F");
		return;
	}
	int nData = data.cols;
	this->Apply((double*)data.data, nData, (double*)out.data);
}

void Filter::ApplyOnZ(const QList<QVector3D>& data, QList<QVector3D>&out)
{
	int nData  = data.count();

	QVector<double> filterIn(nData);
	QVector<double> filterOut(nData);

	for(int i =0; i < nData; i++)
		filterIn[i] = data[i].z();

	this->Apply(filterIn.data(),nData,filterOut.data());

	out = data;
	for(int i =0; i < nData; i++)
		out[i].setZ(float(filterOut[i]));
}
