#ifndef LINEARATSCAN_H
#define LINEARATSCAN_H

#include "linearatscan_global.h"
#include "../AtSensorBase/AtScanBase.h"

#define BUFFER_PROFILES_SIZE 5000

extern "C" {  void* NewScan(const char* name);   }

#define __AT_LINEAR_SCAN_TYPE__ "LinearAtScan"


class LINEARATSCANSHARED_EXPORT LinearAtScan : public AtScanBase
{
		Q_OBJECT

	protected:
		int mFramesProcessed = 0;

		int mCropSize = -1;
		int mCropOffset = 0;
		QVector3D mInitialPos;
		QVector3D mInitialDirection;

		qreal mIncrementY = 1.0;
		AtScanBase::ScanDirection mIncrementYDirection = POSITIVE;
		QMutex mMutex;

	public:
		LinearAtScan(QString mName = "Undefined", int profileResolution = -1, QVector3D initialPos = QVector3D(), QVector3D initialDirection = QVector3D());
		virtual ~LinearAtScan() override;
		void setIncrementY(qreal increment)				{	mIncrementY = increment; }
		void setIncrementDirection(AtScanBase::ScanDirection dir)		{	mIncrementYDirection = dir; }
		virtual void run() override;

	private:
		void loadSensorSettings();

};
typedef QSharedPointer<LinearAtScan> LinearAtScanPtr;


#endif // LINEARATSCAN_H
