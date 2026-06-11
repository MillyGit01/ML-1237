#ifndef READWRITEMATXML_H
#define READWRITEMATXML_H

#include <QString>
#include <opencv2/core/core.hpp>

cv::Mat ReadMatTag(const QString& mcontents,const QString& mtype,bool accept_dot_com);

#endif // READWRITEMATXML_H
