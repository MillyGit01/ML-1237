/********************************************************************
============================================================================
 Name        : CircleFittingAlgorithm.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 30/8/2016
 Copyright   : 2016 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2016, DSI+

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
#include "CircleFittingAlgorithm.h"
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
//#include "maths/algorithms.h"
#include "CircleFit2.h"

CircleFittingAlgorithm::CircleFittingAlgorithm()
{
    this->validAlgorithms.insert("LLS","Algebraic algorithm. Linear least squares");
    this->validAlgorithms.insert("Levenberg-Marquardt_full","Geometric algorithm. Perhaps the best geometric circle fit");
    this->validAlgorithms.insert("Levenberg-Marquardt_reduced","Geometric algorithm. May be a little faster than Levenberg-Marquardt_full in favorable cases");
//    this->validAlgorithms.insert("Chernov-Lesort","Geometric algorithm. Designed to converge from any initial guess, but slower than the Levenberg-Marquardt_full");
//    this->validAlgorithms.insert("Chernov-Houssam","Geometric algorithm. Designed to converge from any initial guess, employs numerically stable formulas for large circles");
//    this->validAlgorithms.insert("Kasa", "Algebraic algorithm. The simplest and fastest fit, but biased toward smaller circles when an incomplete arc is observed");
//    this->validAlgorithms.insert("Pratt", "Algebraic algorithm. More robust than Kasa fit, but a little slower");
    this->validAlgorithms.insert("Taubin","Algebraic algorithm. Similar to Pratt fit, but a bit faster and a bit more accurate. Perhaps the best algebraic circle fit");
    this->validAlgorithms.insert("Largest-inner", "Calculate maximum inscrite circle for a point cloud");
    this->validAlgorithms.insert("Smallest-enclosed", "Calculate minimum circunscrite circle for a point cloud");
//    this->validAlgorithms.insert("Hyper","Algebraic algorithm. A combination of Pratt and Taubin fits that eliminates essential bias; the speed is the same as that of Pratt fit");
}

bool CircleFittingAlgorithm::SetAlgorithm(QString algoIn)
{
    if(!this->validAlgorithms.contains(algoIn))
    {
        QString validAlgorithmsStr;
        for(QString alg : this->validAlgorithms.keys())
            validAlgorithmsStr += alg + "\n";
        return   false;
    }
    this->algorithm = algoIn;
    return true;
}

/**
 * @brief CircleFittingAlgorithm::CircleFit
 * @param X
 * @param Y
 * @param nData
 * @param lambda parámetro de error máximo para la convergencia en los algoritmos geométricos.
 * @return
 */
CircleData CircleFittingAlgorithm::CircleFit(double *X, double *Y, int nData, qreal lambda)
{
    CircleData circle;
    if(!this->validAlgorithms.contains(this->algorithm))
        return circle;
    CircleFit2 cf(nData);
    cf.SetParams(this->params);
    for(int k = 0; k < nData; k++, X++, Y++)
        cf.Append(*X, *Y);
    bool ok;
    if(this->algorithm.compare("Levenberg-Marquardt_full", Qt::CaseInsensitive) == 0)
    {
        ok = cf.Calculate(CircleFit2::FIT_LEV_MARQ_FULL);
        if (!ok) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Levenberg-Marquardt (full) did not converge.").toStdString(), LogManager::log_warning, true);
    }
    else if(this->algorithm.compare("Levenberg-Marquardt_reduced", Qt::CaseInsensitive) == 0)
    {
        ok = cf.Calculate(CircleFit2::FIT_LEV_MARQ_REDUCED);
        if (!ok) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Levenberg-Marquardt (reduced) did not converge.").toStdString(), LogManager::log_warning, true);
    }
    else if(this->algorithm.compare("Taubin", Qt::CaseInsensitive) == 0)
    {
        ok = cf.Calculate(CircleFit2::FIT_TAUBIN);
        if (!ok) LogManager::factoryLogManager()->EscribirTexto(TR("Algebraic cicle by Taubin did not fit.").toStdString(), LogManager::log_warning, true);
    }
    else if(this->algorithm.compare("LLS", Qt::CaseInsensitive) == 0)
    {
        ok = cf.Calculate(CircleFit2::FIT_LINEAR_LEAST_SQUARES);
        if (!ok) LogManager::factoryLogManager()->EscribirTexto(TR("Algebraic cicle by Linear Least Squares did not fit.").toStdString(), LogManager::log_warning, true);
    }
    else if(this->algorithm.compare("Smallest-enclosed", Qt::CaseInsensitive) == 0)
    {
        ok = cf.Calculate(CircleFit2::FIT_SMALLEST_ENCLOSED);
        if(!ok) LogManager::factoryLogManager()->EscribirTexto(TR("Smallest enclosed circle did not fit").toStdString(), LogManager::log_warning, true);
    }
    else if(this->algorithm.compare("Largest-inner", Qt::CaseInsensitive) == 0)
    {
        ok = cf.Calculate(CircleFit2::FIT_LARGEST_INNER);
        if(!ok) LogManager::factoryLogManager()->EscribirTexto(TR("Smallest enclosed circle did not fit").toStdString(), LogManager::log_warning, true);
    }
    circle.cX = cf.GetCenterX();
    circle.cY = cf.GetCenterY();
    circle.radius = cf.GetRadius();
    circle.err = cf.GetErr();
    return circle;
}

//Circle CircleFittingAlgorithm::CircleFit(reals *X, reals *Y, int nData, qreal lambda)
//{
//    Circle circle;
//    if(!this->validAlgorithms.contains(this->algorithm))
//        return circle;
//    Data data(nData, X, Y);
//    if(this->algorithm.compare("Levenberg-Marquardt_full", Qt::CaseInsensitive) == 0)
//    {
//        Circle circleini = CircleFitByTaubin (data);
//        int code = CircleFitByLevenbergMarquardtFull (data,circleini,lambda,circle);
//        if ((code == 1)||(code==2)) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Levenberg-Marquardt (full) did not converge. Iterations maxed out.").toStdString(), LogManager::log_warning, true);
//        if (code == 3) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Levenberg-Marquardt (full) did not converge. Fitting circle too big").toStdString(), LogManager::log_warning, true);
//    }
//    else if(this->algorithm.compare("Levenberg-Marquardt_reduced", Qt::CaseInsensitive) == 0)
//    {
//        Circle circleini = CircleFitByTaubin (data);
//        int code = CircleFitByLevenbergMarquardtReduced (data,circleini,lambda,circle);
//        if ((code == 1)||(code==2)) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Levenberg-Marquardt (reduced) did not converge. Iterations maxed out.").toStdString(), LogManager::log_warning, true);
//        if (code == 3) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Levenberg-Marquardt (reduced) did not converge. Fitting circle too big").toStdString(), LogManager::log_warning, true);
//    }
//    else if(this->algorithm.compare("Chernov-Lesort", Qt::CaseInsensitive) == 0)
//    {
//        Circle circleini = CircleFitByTaubin (data);
//        int code = CircleFitByChernovLesort (data,circleini,lambda,circle);
//        if ((code == 1)||(code==2)) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Chernov-Lesort did not converge. Iterations maxed out.").toStdString(), LogManager::log_warning, true);
//        if (code == 3) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Chernov-Lesort did not converge. Fitting circle too big").toStdString(), LogManager::log_warning, true);
//    }
//    else if(this->algorithm.compare("Chernov-Houssam", Qt::CaseInsensitive) == 0)
//    {
//        Circle circleini = CircleFitByTaubin (data);
//        int code = CircleFitByChernovHoussam (data,circleini,lambda,circle);
//        if ((code == 1)||(code==2)) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Chernov-Houssam did not converge. Iterations maxed out.").toStdString(), LogManager::log_warning, true);
//        if (code == 3) LogManager::factoryLogManager()->EscribirTexto(TR("Geometric circle by Chernov-Houssam did not converge. Fitting circle too big").toStdString(), LogManager::log_warning, true);
//    }
//    else if(this->algorithm.compare("Kasa", Qt::CaseInsensitive) == 0)
//    {
//        circle = CircleFitByKasa (data);
//    }
//    else if(this->algorithm.compare("Pratt", Qt::CaseInsensitive) == 0)
//    {
//        circle = CircleFitByPratt (data);
//    }
//    else if(this->algorithm.compare("Taubin", Qt::CaseInsensitive) == 0)
//    {
//        circle = CircleFitByTaubin (data);
//    }
//    else if(this->algorithm.compare("Hyper", Qt::CaseInsensitive) == 0)
//    {
//        circle = CircleFitByHyper (data);
//    }

//    return circle;
//}
