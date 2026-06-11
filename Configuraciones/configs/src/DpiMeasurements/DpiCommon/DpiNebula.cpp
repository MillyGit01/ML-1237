#include "DpiNebula.h"

struct BGR { uchar blue; uchar green; uchar red;  BGR(uchar b, uchar g, uchar r) : blue(b), green(g),red(r) { } };
const BGR _poreNebulaColor(254, 43, 183);

QString DpiNebula::generateXml(QString measurement)
{
	QString tag = QString("<Defect type =\"Nebula\" zone =\"%1\"  max diameter=\"%2\" max depth=\"%3\" number of pores=\"%4\" limitcontrol=\"%5\"/>" );
	tag = tag.arg(measurement).arg(mDiameter).arg(mDepth).arg(mNumberOfPores).arg("false");
	return tag;
}



bool DpiNebula::calculateNebulaParameters()
{
	for (DpiPore pore : mNebulaPores)
	{
		mDepth = std::max(abs(mDepth),abs(pore.depth()));
		mDiameter = std::max(mDiameter,pore.diameter());
	}
	mNumberOfPores = mNebulaPores.length();

	if(mNebulaPores.isEmpty())
		return false;
	else
		return true;
}

void DpiNebula::drawInImg(cv::Mat img)
{
	for (DpiPore pore : mNebulaPores)
	{
		for(cv::Point p : pore.getBlobPoints())
		{
			BGR& color = img.ptr<BGR>(p.y)[p.x];

			color = _poreNebulaColor;

		}
	}
}
