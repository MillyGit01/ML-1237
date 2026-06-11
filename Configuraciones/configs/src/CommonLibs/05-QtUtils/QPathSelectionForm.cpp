#include "QPathSelectionForm.h"
#include "ui_QPathSelectionForm.h"

#include <QFileDialog>
#include <QDir>

QPathSelectionForm::QPathSelectionForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::QPathSelectionForm)
{
    ui->setupUi(this);
    pathName="";
    SetPathText();
}

QPathSelectionForm::~QPathSelectionForm()
{
    delete ui;
}

void QPathSelectionForm::on_qSelectPushButton_clicked()
{
    QString newPathName=QFileDialog::getExistingDirectory(this,"Select path",pathName,0);
    if (! newPathName.isEmpty())
    {
        pathName=newPathName;
        SetPathText();
    }
}

void QPathSelectionForm::SetPathText()
{
    if (pathName.length() < 60)
        ui->qPathLineEdit->setText(pathName);
    else
    {
        QString text;
/*        QDir dir(pathName);
        QString last;
        while (text.length()<40 && ! dir.isRoot())
        {
            text.prepend(dir.separator()).prepend(dir.dirName());
            dir.cdUp();
        }

        while (! dir.isRoot())
        {
            last=dir.dirName();
            dir.cdUp();
        }
        text.prepend(dir.separator()).prepend(last);
*/
        text=pathName.left(15)+" ... "+pathName.right(37);
        ui->qPathLineEdit->setText(text);
    }
}

void QPathSelectionForm::SetDefaultPath(const QString& defaultPath)
{
    pathName=defaultPath;
    SetPathText();
}

QString QPathSelectionForm::GetPath()
{
    return pathName;
}

void QPathSelectionForm::SetTextLabel(const QString& textLabel)
{
    ui->qNameLabel->setText(textLabel);
}

void QPathSelectionForm::SetLabelAndPath(const QString &textLabel, const QString &defaultPath)
{
    SetTextLabel(textLabel);
    SetDefaultPath(defaultPath);
}

void QPathSelectionForm::on_qPathLineEdit_editingFinished()
{
    if (QDir(ui->qPathLineEdit->text()).exists())
        pathName=ui->qPathLineEdit->text();
    SetPathText();
}
