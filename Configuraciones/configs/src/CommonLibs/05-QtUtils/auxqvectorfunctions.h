#ifndef AUXQVECTORFUNCTIONS_H
#define AUXQVECTORFUNCTIONS_H

#include <QVector>

#include <opencv2/core/core.hpp>
#include <opencv2/opencv.hpp>


//! Funciones auxiliares con QVectors.
/*!
  Funciones auxiliares surgidas para el poryecto de Fuchosa.
*/


double meanDiffBetweenVectors(QVector<double> ref, QVector<double> sample);

QVector<double> matRow2QVector(cv::Mat img, int row);

int sumQVector(QVector<double> vec);

bool isQVectorFullOf0s(QVector<double> vec);
bool isQVectorFullOf0s(QVector<int> vec);

bool isQVectorFullOfNs(QVector<int> vec, int n);

#endif // AUXQVECTORFUNCTIONS_H

