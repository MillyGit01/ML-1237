#include "LogManagerWidget.h"
#include "ui_LogManagerWidget.h"
#include "LogManagerModel.h"

#include <QMenu>
#include <QInputDialog>
#include <QMouseEvent>
#include <QTimer>
#include <QScrollBar>
#include <QClipboard>

#define SCROLL_TIMEOUT 20000

LogManagerWidget::LogManagerWidget(QWidget *parent, int bufferSize) : QWidget(parent), ui(new Ui::LogManagerWidget)
{
	ui->setupUi(this);
	mLogModel = new LogManagerModel(bufferSize,this);
	mLogFiltered = new LogManagerModelFilter(this);
	mLogFiltered->setSourceModel(mLogModel);

	mInactiveTime = new QTimer();

	ui->tableView->setModel(mLogFiltered);
	ui->tableView->resizeColumnsToContents();
	ui->tableView->scrollToBottom();
	ui->tableView->setContextMenuPolicy(Qt::CustomContextMenu);
	ui->tableView->installEventFilter(this);
	ui->tableView->verticalScrollBar()->installEventFilter(this);
	LogManager::factoryLogManager()->SetLogCallback(this);

	connect(this,SIGNAL(sgNewLog(QString,char,QDateTime)),this,SLOT(onNewLog(QString,char,QDateTime)),Qt::QueuedConnection);
	connect(mLogModel,SIGNAL(sgLogmodelChnged()),this,SLOT(onDataChanged()));
	connect(mInactiveTime,&QTimer::timeout,this,[&]() { mInactiveTime->stop(); ui->autoscrollcheckbox->setChecked(true); });
}

LogManagerWidget::~LogManagerWidget()
{
	delete ui;
	delete mLogFiltered;
	delete  mInactiveTime;
	delete mLogModel;
}

void LogManagerWidget::setLogLevel(LogManagerLevel lv)
{
	this->mLogModel->mMaxLevel=lv;

	if(mLogModel->mMaxLevel<=LogManagerLevel::LEVEL1)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL1 ,true);
	if(mLogModel->mMaxLevel<=LogManagerLevel::LEVEL2)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL2 ,true);
	if(mLogModel->mMaxLevel<=LogManagerLevel::LEVEL3)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL3 ,true);
	if(mLogModel->mMaxLevel<=LogManagerLevel::LEVEL4)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL4 ,true);
	if(mLogModel->mMaxLevel<=LogManagerLevel::LEVEL5)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL5 ,true);
}

void LogManagerWidget::setDateFormat(const QString& format)
{
	this->mLogModel->mDateFormat=format;
}

bool LogManagerWidget::LogManagerCallback(string cadena, char level, QDateTime dateTime)
{
	emit sgNewLog(QString::fromStdString(cadena),level,dateTime);
	return true;
}

void LogManagerWidget::onNewLog(QString str, char level, QDateTime datetime)
{
	int lvl = int(level);
	if(lvl<this->mLogModel->mMaxLevel)
		mLogModel->addNewLog(str,(LogManagerLevel)lvl,datetime);
}


void LogManagerWidget::on_lineEdit_textChanged(const QString &arg1)
{
	mLogFiltered->setTextToFilter(arg1);
}

void LogManagerWidget::onDataChanged()
{
	ui->tableView->resizeColumnsToContents();

	if(ui->autoscrollcheckbox->isChecked())
		ui->tableView->scrollToBottom();
}

void LogManagerWidget::on_tableView_customContextMenuRequested(const QPoint &pos)
{
	QMenu menu(this);
	QAction* autoscroll = menu.addAction("Auto scroll");
	autoscroll->setCheckable(true);
	bool isChecked = ui->autoscrollcheckbox->isChecked();
	autoscroll->setChecked(isChecked);
	connect(autoscroll,  &QAction::toggled, this,[this](bool checked) { ui->autoscrollcheckbox->setChecked(checked); });

	//Copia del mensaje
	QAction* copy = menu.addAction("Copy");
	connect(copy,  &QAction::triggered, this,[&]()
	{
		QAbstractItemModel * model = ui->tableView->model();
		QItemSelectionModel * selection = ui->tableView->selectionModel();
		QModelIndexList indexes = selection->selectedIndexes();

		QString clipboardText="";
		for(const QModelIndex &current : qAsConst(indexes))
		{

			if(current.column()!=this->mLogModel->columnCount()-1)
				continue;

			QVariant data = model->data(current);
			QString text = data.toString();
			QString msg_append=(current.row() != indexes.last().row()) ? "\n" : "";
			text.append(msg_append);
			clipboardText.append(text);
		}
		QApplication::clipboard()->setText(clipboardText);
	});


	//Copia de fecha+nivel+mensaje
	QAction* copyall = menu.addAction("Copy All");
	connect(copyall,  &QAction::triggered, this,[&]()
	{
		QAbstractItemModel * model = ui->tableView->model();
		QItemSelectionModel * selection = ui->tableView->selectionModel();
		QModelIndexList indexes = selection->selectedIndexes();

		QString clipboardText;
		int currentRow = 0;
		bool isFirstData=true;
		for(const QModelIndex &current : qAsConst(indexes))
		{
			QVariant data = model->data(current);
			QString text = data.toString();
			if(!isFirstData)
				clipboardText.append((current.row() != currentRow) ? '\n' : '\t');
			clipboardText.append(text);
			currentRow = current.row();
			isFirstData=false;
		}
		QApplication::clipboard()->setText(clipboardText);
	});
	menu.exec(ui->tableView->viewport()->mapToGlobal(pos));

}



void LogManagerWidget::on_warningButton_clicked(bool checked)
{
	mLogFiltered->filterLevel(LogManagerLevel::WARNING,!checked);
}

void LogManagerWidget::on_errorButton_clicked(bool checked)
{
	mLogFiltered->filterLevel(LogManagerLevel::ERROR,!checked);
}

void LogManagerWidget::on_logsButton_clicked(bool checked)
{
	if(mLogModel->mMaxLevel>=LogManagerLevel::LEVEL1)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL1 ,!checked);
	if(mLogModel->mMaxLevel>=LogManagerLevel::LEVEL2)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL2 ,!checked);
	if(mLogModel->mMaxLevel>=LogManagerLevel::LEVEL3)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL3 ,!checked);
	if(mLogModel->mMaxLevel>=LogManagerLevel::LEVEL4)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL4 ,!checked);
	if(mLogModel->mMaxLevel>=LogManagerLevel::LEVEL5)
		mLogFiltered->filterLevel(LogManagerLevel::LEVEL5 ,!checked);
}

bool LogManagerWidget::eventFilter(QObject* obj, QEvent* event)
{
	switch (event->type())
	{
	  case QEvent::KeyPress:
	  case QEvent::KeyRelease:
	  case QEvent::Wheel:
	  case QEvent::MouseButtonDblClick:
	  case QEvent::MouseButtonPress:
	  case QEvent::MouseButtonRelease:
		{
			ui->autoscrollcheckbox->setChecked(false);
			mInactiveTime->start(SCROLL_TIMEOUT);
		}
	  default:
		break;
	}
	return QObject::eventFilter(obj, event);
}

