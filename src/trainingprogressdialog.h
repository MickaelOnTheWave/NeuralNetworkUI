#ifndef TRAININGPROGRESSDIALOG_H
#define TRAININGPROGRESSDIALOG_H

#include <QDialog>

namespace Ui {
class TrainingProgressDialog;
}

// TODO : implement a Cancel button
class TrainingProgressDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TrainingProgressDialog(QWidget *parent = 0);
    ~TrainingProgressDialog();

public slots:
    void OnDefineStepNumber(int maxValue);
    void OnDataUpdate(int epoch, float error);
    void OnStepUpdate(int progressValue);
    void OnSetStepDescription(const QString& description);
    void OnWorkFinished(int epochs, int elapsedSeconds);
    void OnWorkError(const QString& message);

private slots:
    void on_closeButton_clicked();

private:
    Ui::TrainingProgressDialog *ui;

    void ConfigureUiAsFinished();
};

#endif // TRAININGPROGRESSDIALOG_H
