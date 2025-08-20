#include "trainingprogressdialog.h"
#include "ui_trainingprogressdialog.h"

TrainingProgressDialog::TrainingProgressDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TrainingProgressDialog)
{
    ui->setupUi(this);
    ui->closeButton->setVisible(false);
    ui->errorLabel->setVisible(false);
    ui->trainTimeLabel->setVisible(false);
    ui->trainTimeText->setVisible(false);
}

TrainingProgressDialog::~TrainingProgressDialog()
{
    delete ui;
}

void TrainingProgressDialog::OnDefineStepNumber(int maxValue)
{
    ui->progressBar->setMinimum(0);
    ui->progressBar->setMaximum(maxValue);
}

void TrainingProgressDialog::OnDataUpdate(int epoch, float error)
{
    ui->epochCountLabel->setText(QString::number(epoch));
    ui->currentErrorLabel->setText(QString::number(error));
}

void TrainingProgressDialog::OnStepUpdate(int progressValue)
{
    ui->progressBar->setValue(progressValue);
}

void TrainingProgressDialog::OnSetStepDescription(const QString &description)
{
    ui->stepLabel->setText(description);
}

void TrainingProgressDialog::OnWorkFinished(int epochs, int elapsedSeconds)
{
    ConfigureUiAsFinished();
    ui->stepLabel->setText("Finished");

    ui->epochCountLabel->setText(QString::number(epochs));
    ui->trainTimeText->setText(QString::number(elapsedSeconds) + " seconds");
    ui->trainTimeLabel->setVisible(true);
    ui->trainTimeText->setVisible(true);
}

void TrainingProgressDialog::OnWorkError(const QString &message)
{
    ConfigureUiAsFinished();
    ui->stepLabel->setText("Error");

    ui->errorLabel->setText(message);
    ui->errorLabel->setVisible(true);
}

void TrainingProgressDialog::on_closeButton_clicked()
{
    close();
}

void TrainingProgressDialog::ConfigureUiAsFinished()
{
    ui->progressBar->setValue(ui->progressBar->maximum());
    ui->closeButton->setVisible(true);
}
