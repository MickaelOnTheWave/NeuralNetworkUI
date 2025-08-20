#include "abstractneuralnetworktrainingprogresscounter.h"

AbstractNeuralNetworkTrainingProgressCounter::AbstractNeuralNetworkTrainingProgressCounter(AbstractProgressCounter* _counter)
    : progressCounter(_counter)
{
}

AbstractNeuralNetworkTrainingProgressCounter::~AbstractNeuralNetworkTrainingProgressCounter()
{
    delete progressCounter;
}

void AbstractNeuralNetworkTrainingProgressCounter::AddStep(const std::string &name, const int localScope)
{
    progressCounter->AddStep(name, localScope);
}

void AbstractNeuralNetworkTrainingProgressCounter::PushStep(const std::string &name, const int localScope)
{
    progressCounter->PushStep(name, localScope);
}

void AbstractNeuralNetworkTrainingProgressCounter::PopStep()
{
    progressCounter->PopStep();

}

void AbstractNeuralNetworkTrainingProgressCounter::Increment(const int percentValue)
{
    progressCounter->Increment(percentValue);
}
