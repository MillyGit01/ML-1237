#ifndef READWRITEMATRAW_H
#define READWRITEMATRAW_H

#include <QString>
#include <opencv2/core.hpp>

class ReadWriteMatRaw
{
public:
    static bool ReadMatRaw(const QString& filename,int indexInFile,cv::Mat* mout);
	static bool ReadMatRaw(const QString& filename,int indexFrom,int indexTo,int indexStep,cv::Mat* mout);
    template<typename T> static bool ReadMatTxt(const QString& filename,int rowStart,int rowEnd,int colStart,int colEnd,cv::Mat* mout);

    /// Matching matlab function read_img_raw() in D:\User\Nacho\DSIplus\ZinCobre\Triangulacion\Matlab
	static bool WriteMatRaw(const QString& filename, char mode_a_or_w, const cv::Mat& min, float sleepPercent = 100);
	static bool WriteMatRaw(const QString& filename,char mode_a_or_w,const cv::Mat& min, bool do_it);

};

#endif // READWRITEMATRAW_H
