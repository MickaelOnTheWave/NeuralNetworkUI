#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "AbstractNeuralNetwork.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_dataFileButton_clicked();

    void on_networkFileButton_clicked();

    void on_trainButton_clicked();

    void on_createNetworkButton_clicked();

    void on_exampleSpinBox_valueChanged(int value);

    void on_benchmarkButton_clicked();

    void on_saveNetworkButton_clicked();

    void on_crossValidationFileButton_clicked();

    void on_useTrainingDataSetCheckBox_clicked();

private:
    void UpdateUiState();
    void UpdateOutputsUI(const std::vector<float> &networkOutput,
                         const std::vector<float> &expectedOutput);

    Ui::MainWindow *ui;

    AbstractNeuralNetwork* neuralNetworkInstance;
    INeuralNetworkDataSet* trainingDataSet;
    INeuralNetworkDataSet* crossValidationDataSet;
    INeuralNetworkDataSet* datasetUsedForRunning;
};

#endif // MAINWINDOW_H
