#include "AbstractNeuralNetwork.h"

void AbstractNeuralNetwork::TrainFromFile(const std::string &filename, AbstractNeuralNetworkTrainingProgressCounter *progress)
{
    INeuralNetworkDataSet* dataset = CreateAssociatedDataSet();
    dataset->LoadFromFile(filename);
    TrainFromDataSet(dataset, progress);
}

void AbstractNeuralNetwork::TrainFromFileAsStatic(AbstractNeuralNetwork* instance,
                                  const std::string& filename,
                                  AbstractNeuralNetworkTrainingProgressCounter* progress)
{
    instance->TrainFromFile(filename, progress);
}

void AbstractNeuralNetwork::TrainFromDataSetAsStatic(AbstractNeuralNetwork* instance,
                                     INeuralNetworkDataSet* dataset,
                                     AbstractNeuralNetworkTrainingProgressCounter* progress)
{
    instance->TrainFromDataSet(dataset, progress);
}
