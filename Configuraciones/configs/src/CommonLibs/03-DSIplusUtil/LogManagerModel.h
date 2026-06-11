#ifndef LOGMANAGERMODEL_H
#define LOGMANAGERMODEL_H

#include <QAbstractTableModel>
#include <QSortFilterProxyModel>
#include <QList>
#include <QDateTime>
#include <QMutex>

//TODO pasar colores a variables y poder definir por configuracion
//TODO definir formato fecha
//TODO definir nivel maximo

#define LOG_MODEL_BUFFER_SIZE_DEFAULT 500
template <class T>
class LogListCircular
{
	QList<T> mList;
	mutable QMutex mMutex;
	int mSize = LOG_MODEL_BUFFER_SIZE_DEFAULT;
	int mBeginIt = 0;
	bool mOverflowed = false;
public:
	LogListCircular(int size = -1)
	{
		mSize = size != -1 ? size : mSize;
		mList.reserve(mSize);
	}
	void setSize(int size)
	{
		QMutexLocker locker(&mMutex);
		if(size < mList.count())
		{
			QList<T> prev = mList.mid(0,mBeginIt);
			QList<T> after = mList.mid(mBeginIt,mList.count());
			QList<T> orderBuffer = prev + after;
			mList = orderBuffer.mid(orderBuffer.count() - size, size);
		}
		mOverflowed = false;
		mSize = size;
	}

	int size() const
	{
		QMutexLocker locker(&mMutex);
		return mList.count();
	}
	int maxSize() const
	{
		return mSize;
	}

	T first() const
	{
		QMutexLocker locker(&mMutex);
		return mList.at(mBeginIt);
	}

	void clear()
	{
		QMutexLocker locker(&mMutex);
		mList.clear();
		mOverflowed = false;
		mBeginIt = 0;
		mList.reserve(mSize);
	}
	T last() const
	{
		QMutexLocker locker(&mMutex);
		if(!mOverflowed)
			return mList.last();
		int it = mBeginIt - 1;
		if(it < 0)
			it = mSize - 1;
		return mList.at(it);
	}
	void append(T value)
	{
		QMutexLocker locker(&mMutex);
		if(mList.count() < mSize)
		{
			mList.append(value);
			return;
		}
		mOverflowed = true;
		int it = mBeginIt;
		mBeginIt++;
		if(mBeginIt >= mSize)
			mBeginIt = 0;

		mList[it] = value;
	}

	void prepend(T value)
	{
		QMutexLocker locker(&mMutex);
		if(mList.count() < mSize)
		{
			mList.prepend(mList.count(),value);
			return;
		}
		mOverflowed = true;
		int it = mBeginIt;
		mBeginIt--;
		if(mBeginIt < 0)
			mBeginIt = mSize - 1;
		mList[it] = value;
	}

	T  at(const int index) const
	{
		QMutexLocker locker(&mMutex);
		int it = mBeginIt + index;
		if(it >= mSize)
			it -= mSize;
		return mList.at(it);
	}

};

enum LogManagerLevel { UNDEFINED = 0, ERROR = 0x01, WARNING = 0x02, LEVEL1 =0x04, LEVEL2 = 0x08, LEVEL3 = 0X10, LEVEL4 = 0x20, LEVEL5 = 0x40 };

class QTimer;
class LogManagerModel : public QAbstractTableModel
{
		Q_OBJECT
		QTimer* mTimer = nullptr;
		mutable QMutex mMutex;
		bool mModelUpdated = false;
	public:
		struct LogItem
		{
			QString string;
			LogManagerLevel level;
			QDateTime date;
		};
		Q_DECLARE_FLAGS(Levels, LogManagerLevel)

		explicit LogManagerModel(int bufferSize = 1000, QObject *parent = nullptr);
		int rowCount(const QModelIndex &parent = QModelIndex()) const override;
		int columnCount(const QModelIndex &parent = QModelIndex()) const override;
		QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
		QDateTime firstDate() { return mBuffer.first().date; }
		QDateTime lastDate() { return mBuffer.last().date; }
		void addNewLog(const QString &log, const LogManagerLevel &level, const QDateTime &datetime);
		void setMaxBufferSize(int size);
		int bufferSize();
		int bufferMaxSize();
		void enableRefresh();
		void disableRefresh();


		QString mDateFormat = "yyyy-MM-dd hh:mm:ss:zzz";
		LogManagerLevel mMaxLevel = LogManagerLevel::LEVEL5;

	signals:
		void sgLogmodelChnged();

	private:
		LogListCircular<LogItem> mBuffer;
		Q_DISABLE_COPY(LogManagerModel)

};
Q_DECLARE_OPERATORS_FOR_FLAGS(LogManagerModel::Levels)


class LogManagerModelFilter : public QSortFilterProxyModel
{
	public:
		LogManagerModelFilter(QObject *parent = nullptr);
		void setTextToFilter(const QString& text);
		QDateTime filterMinimumDate() const { return mMinDate; }
		void setFilterMinimumDate(QDateTime date);
		QDateTime filterMaximumDate() const { return mMaxDate; }
		void setFilterMaximumDate(QDateTime date);
		void enableDateFiltering(bool enable = true) { mFilterByDate = enable; invalidateFilter(); }
		void filterLevel(LogManagerLevel level, bool filtered );
		bool isLevelFiltered(LogManagerLevel level) const;

	protected:
		bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

	private:
		bool dateInRange(QDateTime date) const;

		bool mFilterByDate = false;
		QDateTime mMinDate;
		QDateTime mMaxDate;
		QString mFilteredText;
		LogManagerModel::Levels mLevelsToShow;
};

#endif // LOGMANAGERMODEL_H
