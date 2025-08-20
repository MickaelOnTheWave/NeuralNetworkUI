#include "qtneuralnetworktrainingprogresscounter.h"

QtNeuralNetworkTrainingProgressCounter::QtNeuralNetworkTrainingProgressCounter(AbstractProgressCounter *counter)
    : AbstractNeuralNetworkTrainingProgressCounter(counter)
{
}

void QtNeuralNetworkTrainingProgressCounter::NotifyTrainingUpdate(int epoch, float error, int progressUpdate)
{
    emit TrainingUpdate(epoch, error);
    progressCounter->Increment(progressUpdate);
}

void QtNeuralNetworkTrainingProgressCounter::NotifyTrainingFinished(int epochCount, int timeInSecs)
{
    emit TrainingFinished(epochCount, timeInSecs);
}

void QtNeuralNetworkTrainingProgressCounter::NotifyTrainingError(const std::string& message)
{
    emit TrainingError(QString(message.c_str()));
}
