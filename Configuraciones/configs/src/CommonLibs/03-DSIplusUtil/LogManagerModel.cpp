#include "LogManagerModel.h"
#include <QColor>
#include <QFont>
#include <QDebug>
#include <QTimer>
#include <QMutexLocker>

#define REFRESH_MODEL_TIMEOUT_MS 100


LogManagerModel::LogManagerModel(int bufferSize, QObject *parent)
	: QAbstractTableModel(parent)
{
	mTimer = new QTimer;
	mBuffer.setSize(bufferSize);
	connect(mTimer,&QTimer::timeout, this,[&]()
	{
		if(!mModelUpdated)
			return;
		mModelUpdated = false;
		beginResetModel();
		endResetModel();
		emit sgLogmodelChnged();
	});
	mTimer->start(REFRESH_MODEL_TIMEOUT_MS);
}

int LogManagerModel::rowCount(const QModelIndex &parent) const
{
	if (parent.isValid())
		return 0;
	QMutexLocker locker(&mMutex);
	return mBuffer.size();
}

int LogManagerModel::columnCount(const QModelIndex &parent) const
{
	Q_UNUSED(parent)
	return 3;
}

QVariant LogManagerModel::data(const QModelIndex &index, int role) const
{
	QMutexLocker locker(&mMutex);
	if (index.row() < 0 || index.row() >= mBuffer.size())
		return QVariant();

	int column = index.column();

	if (role == Qt::DisplayRole || role == Qt::EditRole)
	{
		switch(column)
		{
		case 0:
			return  mBuffer.at(index.row()).date.toString(mDateFormat);
			break;
		case 1:
		{
			switch (mBuffer.at(index.row()).level)
			{
			case LEVEL1:
				return "L1";
			case LEVEL2:
				return "L2";
			case LEVEL3:
				return "L3";
			case LEVEL4:
				return "L4";
			case LEVEL5:
				return "L5";
			case WARNING:
				return "W";
			case ERROR:
				return "E";
				break;
			default:
				break;
			}
		}
			break;
		case 2:
			return mBuffer.at(index.row()).string;
			break;
		default:
			break;

		}
	}

	if(role == Qt::BackgroundRole)
	{
		QColor color  = Qt::white;
		switch (mBuffer.at(index.row()).level)
		{
		case LEVEL1:
			break;
		case LEVEL2:
			break;
		case LEVEL3:
			break;
		case LEVEL4:
			break;
		case LEVEL5:
			break;
		case WARNING:
			color = QColor(247,223,114);
			break;
		case ERROR:
			color = QColor(216,25,25);
			break;
		default:
			break;
		}
		return color;
	}

	if(role == Qt::ForegroundRole)
	{
		switch(column)
		{
		case 0:
		case 1:

			if((mBuffer.at(index.row()).level) == ERROR)
				return  QColor(255,255,255);
			else
			   return  QColor(Qt::darkGray);
			break;
		case 2:
			if((mBuffer.at(index.row()).level) == ERROR)
				return  QColor(255,255,255);
			else
				return  QColor(61,61,61);
			break;
		default:
			break;

		}
		if(role == Qt::FontRole)
		{
			switch(column)
			{
			case 0:
			case 1:
				return  QFont("Helvetica [Cronyx]", 9);
				break;
			case 2:
				return  QFont("Helvetica [Cronyx]", 9,1);
				break;
			default:
				break;

			}
		}
	}
	return QVariant();
}


void LogManagerModel::addNewLog(const QString &log, const LogManagerLevel &level, const QDateTime& datetime)
{
	QMutexLocker locker(&mMutex);
	mModelUpdated = true;
	LogItem it;
	it.string = log;
	it.level = level;
	it.date = datetime;
	mBuffer.append(it);
}

void LogManagerModel::setMaxBufferSize(int size)
{
	QMutexLocker locker(&mMutex);
	mBuffer.setSize(size);
}

int LogManagerModel::bufferSize()
{
	QMutexLocker locker(&mMutex);
	return mBuffer.size();
}

int LogManagerModel::bufferMaxSize()
{
	return mBuffer.maxSize();
}

void LogManagerModel::enableRefresh()
{
	mTimer->start(REFRESH_MODEL_TIMEOUT_MS);
}

void LogManagerModel::disableRefresh()
{
	mTimer->stop();
}


LogManagerModelFilter::LogManagerModelFilter(QObject *parent)
	: QSortFilterProxyModel(parent)
{
	mLevelsToShow.setFlag(LogManagerLevel::WARNING, false);
	mLevelsToShow.setFlag(LogManagerLevel::ERROR, false);
	mLevelsToShow.setFlag(LogManagerLevel::LEVEL1,false);
	mLevelsToShow.setFlag(LogManagerLevel::LEVEL2,false);
	mLevelsToShow.setFlag(LogManagerLevel::LEVEL3,false);
	mLevelsToShow.setFlag(LogManagerLevel::LEVEL4,false);
	mLevelsToShow.setFlag(LogManagerLevel::LEVEL5,false);
}

void LogManagerModelFilter::setTextToFilter(const QString& text)
{
	mFilteredText = text;
	invalidateFilter();
}

void LogManagerModelFilter::setFilterMinimumDate(QDateTime date)
{
	mMinDate = date;
	invalidateFilter();
}

void LogManagerModelFilter::setFilterMaximumDate(QDateTime date)
{
	mMaxDate = date;
	invalidateFilter();
}

void LogManagerModelFilter::filterLevel(LogManagerLevel level, bool filtered)
{
	mLevelsToShow.setFlag(level,filtered);
	invalidateFilter();
}

bool LogManagerModelFilter::isLevelFiltered(LogManagerLevel level) const
{
	return mLevelsToShow.testFlag(level);
}

bool LogManagerModelFilter::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
	bool ok = true;

	if(mFilterByDate)
	{
		QModelIndex dateModel = sourceModel()->index(sourceRow,0,sourceParent);
		QString dateStr = sourceModel()->data(dateModel).toString();
		ok &=  dateInRange(QDateTime::fromString(dateStr,"yyyy-MM-dd hh:mm:ss:zzz"));
	}
	if(!mFilteredText.isEmpty())
	{
		QModelIndex dateModel = sourceModel()->index(sourceRow,2,sourceParent);
		QString txt = sourceModel()->data(dateModel).toString();
		ok &=  txt.contains(mFilteredText,Qt::CaseInsensitive);
	}

	QModelIndex typeModel = sourceModel()->index(sourceRow,1,sourceParent);
	QString type = sourceModel()->data(typeModel).toString();

	LogManagerLevel level;
	if(type.compare("L1") == 0)
		level = LogManagerLevel::LEVEL1;
	if(type.compare("L2") == 0)
		level = LogManagerLevel::LEVEL2;
	if(type.compare("L3") == 0)
		level = LogManagerLevel::LEVEL3;
	if(type.compare("L4") == 0)
		level = LogManagerLevel::LEVEL4;
	if(type.compare("L5") == 0)
		level = LogManagerLevel::LEVEL5;
	if(type.compare("E") == 0)
		level = LogManagerLevel::ERROR;
	if(type.compare("W") == 0)
		level = LogManagerLevel::WARNING;

	ok &= !mLevelsToShow.testFlag(level);

	return ok;

}

bool LogManagerModelFilter::dateInRange(QDateTime date) const
{
	return (!mMinDate.isValid() || date > mMinDate) && (!mMaxDate.isValid() || date < mMaxDate);
}
