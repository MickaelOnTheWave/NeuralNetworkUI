#ifndef QTNEURALNETWORKTRAININGPROGRESSCOUNTER_H
#define QTNEURALNETWORKTRAININGPROGRESSCOUNTER_H

#include "abstractneuralnetworktrainingprogresscounter.h"

#include <QObject>

class QtNeuralNetworkTrainingProgressCounter : public QObject,
                                               public AbstractNeuralNetworkTrainingProgressCounter
{
    Q_OBJECT

public:
    QtNeuralNetworkTrainingProgressCounter(AbstractProgressCounter* counter);

    void NotifyTrainingUpdate(int epoch, float error, int progressUpdate);
    void NotifyTrainingFinished(int epochCount, int timeInSecs);
    void NotifyTrainingError(const std::string &message);

signals:
    void TrainingUpdate(int epoch, float error);
    void TrainingFinished(int epochCount, int timeInSecs);
    void TrainingError(QString message);
};

#endif // QTNEURALNETWORKTRAININGPROGRESSCOUNTER_H
