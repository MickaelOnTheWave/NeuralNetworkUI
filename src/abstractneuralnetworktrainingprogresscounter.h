#ifndef ABSTRACTNEURALNETWORKTRAININGPROGRESSCOUNTER_H
#define ABSTRACTNEURALNETWORKTRAININGPROGRESSCOUNTER_H

#include "abstractprogresscounter.h"

#include <string>

class AbstractNeuralNetworkTrainingProgressCounter
{
public:
    AbstractNeuralNetworkTrainingProgressCounter(AbstractProgressCounter* _counter);
    virtual ~AbstractNeuralNetworkTrainingProgressCounter();

    void AddStep(const std::string& name, const int localScope);
    void PushStep(const std::string& name, const int localScope);
    void PopStep();

    void Increment(const int percentValue);

    virtual void NotifyTrainingUpdate(int epoch, float error, int progressUpdate) = 0;
    virtual void NotifyTrainingFinished(int epochCount, int timeInSecs) = 0;
    virtual void NotifyTrainingError(const std::string& message) = 0;

protected:
    AbstractProgressCounter* progressCounter;
};

#endif // ABSTRACTNEURALNETWORKTRAININGPROGRESSCOUNTER_H
