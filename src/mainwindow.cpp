#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <thread>

#include <QFileDialog>
#include <QMessageBox>

#include "fannwrapper.h"
#include "qtneuralnetworktrainingprogresscounter.h"
#include "qtprogresscounter.h"
#include "trainingprogressdialog.h"

static const QString defaultDir = "/home/mickael/Prog/NoteReader/NeuralNetworkTesting/data/";

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    trainingDataSet(nullptr),
    crossValidationDataSet(nullptr)
{
    ui->setupUi(this);
    ui->tabs->setTabText(0, "Training");
    ui->tabs->setTabText(1, "Running");

    neuralNetworkInstance = new FannWrapper();
    trainingDataSet = neuralNetworkInstance->CreateAssociatedDataSet();
    crossValidationDataSet = neuralNetworkInstance->CreateAssociatedDataSet();
    datasetUsedForRunning = trainingDataSet;

    ui->networkFileLabel->setText("");
    ui->dataFileLabel->setText("");
    ui->crossDataFileLabel->setText("");
    ui->dataLabel->setText("");
    ui->networkLabel->setText("");
}

MainWindow::~MainWindow()
{
    delete ui;
    delete neuralNetworkInstance;
    delete trainingDataSet;
    delete crossValidationDataSet;
}

void MainWindow::on_dataFileButton_clicked()
{
    QString trainingDataFile = QFileDialog::getOpenFileName(this, "Choose a Fann data file", defaultDir);

    bool ok = trainingDataSet->LoadFromFile(trainingDataFile.toStdString());
    if (ok)
    {
        UpdateUiState();
        ui->dataFileLabel->setText(trainingDataFile);
    }
    else
        QMessageBox::warning(this, "Error", "File could not be read.");
}

void MainWindow::on_networkFileButton_clicked()
{
    QString networkFile = QFileDialog::getOpenFileName(this, "Choose a Fann network file", defaultDir);
    if (networkFile != "")
    {
        neuralNetworkInstance->LoadFromFile(networkFile.toStdString());
        ui->networkFileLabel->setText(networkFile);
    }

    UpdateUiState();
}

void MainWindow::on_trainButton_clicked()
{
    QtProgressCounter* standardProgress = new QtProgressCounter();
    QtNeuralNetworkTrainingProgressCounter trainingProgress(standardProgress);
    TrainingProgressDialog progressDialog(this);

    connect(standardProgress, SIGNAL(SetStepValue(int)), &progressDialog, SLOT(OnStepUpdate(int)));
    connect(standardProgress, SIGNAL(StepChange(QString)), &progressDialog, SLOT(OnSetStepDescription(QString)));
    connect(&trainingProgress, SIGNAL(TrainingUpdate(int, float)), &progressDialog, SLOT(OnDataUpdate(int, float)));
    connect(&trainingProgress, SIGNAL(TrainingFinished(int,int)), &progressDialog, SLOT(OnWorkFinished(int,int)));
    connect(&trainingProgress, SIGNAL(TrainingError(QString)), &progressDialog, SLOT(OnWorkError(QString)));

    neuralNetworkInstance->SetTrainingOptions(ui->maxEpochsSpinBox->value(),
                                              ui->errorSpinBox->value());
    std::thread workThread = std::thread(AbstractNeuralNetwork::TrainFromDataSetAsStatic, neuralNetworkInstance, trainingDataSet, &trainingProgress);

    progressDialog.exec();

    workThread.join();
}

void FillLayersVector(const QString& layersString, std::vector<unsigned int>& layersVector)
{
    QStringList layersStringList = layersString.split(" ");
    for (int i=0; i<layersStringList.size(); ++i)
        layersVector.push_back(layersStringList.at(i).toUInt());
}

void MainWindow::on_createNetworkButton_clicked()
{
    std::vector<unsigned int> layersVector;
    FillLayersVector(ui->architectureEdit->text(), layersVector);
    neuralNetworkInstance->Create(layersVector);

    UpdateUiState();
    ui->networkLabel->setText("*** Only in Memory ***");
}

void MainWindow::UpdateUiState()
{
    bool allButtonsEnabled = (!trainingDataSet->IsEmpty() && neuralNetworkInstance->IsCreated());
    ui->trainButton->setEnabled(allButtonsEnabled);
    ui->exampleSpinBox->setEnabled(allButtonsEnabled);
    ui->benchmarkButton->setEnabled(allButtonsEnabled);

    ui->saveNetworkButton->setEnabled(neuralNetworkInstance->IsCreated());
}

void MainWindow::on_exampleSpinBox_valueChanged(int value)
{
    std::vector<float> input;
    std::vector<float> datasetOutput;
    std::vector<float> networkOutput;

    datasetUsedForRunning->GetInputs(value, input);
    datasetUsedForRunning->GetOutputs(value, datasetOutput);
    neuralNetworkInstance->ForwardPropagate(input, networkOutput);

    UpdateOutputsUI(networkOutput, datasetOutput);
}

unsigned int FindMaxIndex(const std::vector<float>& data)
{
    float maxValue = 0.0;
    unsigned int maxValueIndex = 0;
    for (unsigned int i=0; i<data.size(); ++i)
    {
        if (data[i] > maxValue)
        {
            maxValue = data[i];
            maxValueIndex = i;
        }
    }

    return maxValueIndex;
}

void MainWindow::on_benchmarkButton_clicked()
{
    time_t startTime = time(NULL);
    unsigned int length = trainingDataSet->GetExampleNumber();
    int errors = 0;
    for (unsigned int i=0; i<length; ++i)
    {
        std::vector<float> input;
        std::vector<float> datasetOutput;
        std::vector<float> networkOutput;

        datasetUsedForRunning->GetInputs(i, input);
        datasetUsedForRunning->GetOutputs(i, datasetOutput);
        neuralNetworkInstance->ForwardPropagate(input, networkOutput);

        int currentOutputClassification = FindMaxIndex(networkOutput);
        int expectedOutputClassification = FindMaxIndex(datasetOutput);
        if (currentOutputClassification != expectedOutputClassification)
            ++errors;
    }
    float accuracy = ((length-errors) / (float)length) * 100.f;
    int seconds = (time(NULL)-startTime);

    QString message = QString("%1% accuracy : %2 errors out of %3 examples.").arg(accuracy).arg(errors).arg(length);
    message += QString("\nCompleted in %1 seconds.").arg(seconds);
    QMessageBox::information(this, "Benchmark results", message);
}

void MainWindow::UpdateOutputsUI(const std::vector<float>& networkOutput, const std::vector<float>& expectedOutput)
{
    ui->networkLabel->setText(QString::number(FindMaxIndex(networkOutput)));
    ui->dataLabel->setText(QString::number(FindMaxIndex(expectedOutput)));
}

void MainWindow::on_saveNetworkButton_clicked()
{
    QString networkFile = QFileDialog::getSaveFileName(this, "Choose a file to save current Neural Network", defaultDir);
    if (networkFile == "")
        return;

    neuralNetworkInstance->SaveToFile(networkFile.toStdString());
    ui->networkLabel->setText(networkFile);
}


void MainWindow::on_crossValidationFileButton_clicked()
{
    QString dataFile = QFileDialog::getOpenFileName(this, "Choose a Fann data file", defaultDir);

    bool ok = crossValidationDataSet->LoadFromFile(dataFile.toStdString());
    if (ok)
    {
        ui->crossDataFileLabel->setText(dataFile);
        datasetUsedForRunning = crossValidationDataSet;
    }
    else
        QMessageBox::warning(this, "Error", "File could not be read.");
}

void MainWindow::on_useTrainingDataSetCheckBox_clicked()
{
    if (ui->useTrainingDataSetCheckBox->isChecked())
    {
        ui->crossValidationFileButton->setEnabled(false);
        ui->crossDataFileLabel->setText("");
    }
    else
    {
        ui->crossValidationFileButton->setEnabled(true);
        ui->crossDataFileLabel->setText("");
    }
}
