#ifndef QPATHSELECTIONFORM_H
#define QPATHSELECTIONFORM_H

#include <QWidget>

namespace Ui {
class QPathSelectionForm;
}

class QPathSelectionForm : public QWidget
{
    Q_OBJECT
private:
    QString pathName;
public:
    explicit QPathSelectionForm(QWidget *parent = 0);
    ~QPathSelectionForm();
    void SetDefaultPath(const QString& defaultPath);
    QString GetPath();
    void SetTextLabel(const QString& textLabel);
    void SetLabelAndPath(const QString& textLabel,const QString& defaultPath);
private slots:
    void on_qSelectPushButton_clicked();

    void on_qPathLineEdit_editingFinished();

private:
    Ui::QPathSelectionForm *ui;
    void SetPathText();
};

#endif // QPATHSELECTIONFORM_H
