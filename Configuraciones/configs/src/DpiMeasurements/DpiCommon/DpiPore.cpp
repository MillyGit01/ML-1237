#include "DpiPore.h"

struct BGR { uchar blue; uchar green; uchar red;  BGR(uchar b, uchar g, uchar r) : blue(b), green(g),red(r) { } };

const BGR _poreGreenColor(0,255,0);
const BGR _poreNebulaColor(128,255,0);
const BGR _poreRedColor(0,0,255);
const BGR _poreOrangeColor(80,127,255);

void DpiPore::clasificateDiameter()
{
    if(mDiameter >= mCriterion.maxDiameter * mCriterion.redThreshold)
        mDiameterClasification =  RED;
    else if(mDiameter >= mCriterion.maxDiameter * mCriterion.orangeThreshold)
    {
        mDiameterClasification = ORANGE;
        mDiameter += mDiameterOffset;                                       // Si es candidato aplicamos un offset
        if(mDiameter >= mCriterion.maxDiameter * mCriterion.redThreshold)   // Comprobamos si el candidato ahora es rojo
            mDiameterClasification =  RED;
    }
    else if(mDiameter >= mCriterion.maxDiameter * mCriterion.nebulaThreshold)
        mDiameterClasification = NEBULA;
    else
        mDiameterClasification = GREEN;
}

void DpiPore::clasificateDepth()
{
    if(mDepth <= -mCriterion.maxDepth * mCriterion.redThreshold)
        mDepthClasification = RED;
    else if(mDepth <= -mCriterion.maxDepth * mCriterion.orangeThreshold)
    {
        mDepthClasification = ORANGE;
        mDepth += mDepthOffset;                                             // Si es candidato aplicamos un offset
        if(mDepth <= -mCriterion.maxDepth * mCriterion.redThreshold)        // Comprobamos si el candidato ahora es rojo
            mDepthClasification = RED;
    }
    else if(mDepth <= -mCriterion.maxDepth * mCriterion.nebulaThreshold)
        mDepthClasification = NEBULA;
    else
        mDepthClasification = GREEN;
}

DpiPore::Clasification DpiPore::poreClasification()
{
    return Clasification(std::min(int(diameterClasification()),int(depthClasification())));
}

void DpiPore::drawInImg(cv::Mat img)
{
    for(cv::Point p : mBlobPoints)
    {
        BGR& color = img.ptr<BGR>(p.y)[p.x];
        switch (this->poreClasification())
        {
        case RED:
            color = _poreRedColor;
            break;
        case ORANGE:
            color = _poreOrangeColor;
            break;
		case GREEN:
			color = _poreNebulaColor;
            break;
        default:
			color= _poreNebulaColor;
        }

    }
}

QString DpiPore::generateXml(QString measurement)
{
    QString tag = QString("<Defect type =\"Poro\" zone =\"%1\"  diameter=\"%2\" depth=\"%3\" limitcontrol=\"%4\"/>" );
    tag = tag.arg(measurement).arg(diameter()).arg(depth()).arg(poreClasification() == ORANGE ? "true" : "false");
    return tag;
}
QString DpiPore::generateXml(QString measurement,QString type)
{
	QString tag = QString("<Defect type =\"%5\" zone =\"%1\"  diameter=\"%2\" depth=\"%3\" limitcontrol=\"%4\"/>" );
	tag = tag.arg(measurement).arg(diameter()).arg(depth()).arg(poreClasification() == ORANGE ? "true" : "false").arg(type);
	return tag;
}
