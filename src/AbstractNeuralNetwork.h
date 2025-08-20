#ifndef ABSTRACTNEURALNETWORK_H
#define ABSTRACTNEURALNETWORK_H

#include <string>
#include <vector>

#include "abstractneuralnetworktrainingprogresscounter.h"
#include "INeuralNetworkDataset.h"


class AbstractNeuralNetwork
{
public :
    virtual ~AbstractNeuralNetwork() = default;

    virtual void Create(const std::vector<unsigned int>& layers) = 0;
    virtual void LoadFromFile(const std::string& filename) = 0;
    virtual void SaveToFile(const std::string& filename) const = 0;
    virtual void SetTrainingOptions(const int maxEpochs, const float desiredError) = 0;
    virtual void TrainFromFile(const std::string& filename,
                               AbstractNeuralNetworkTrainingProgressCounter* progress);
    virtual void TrainFromDataSet(INeuralNetworkDataSet* dataset,
                                  AbstractNeuralNetworkTrainingProgressCounter* progress) = 0;
    virtual void ForwardPropagate(const std::vector<float>& inputValues,
                                  std::vector<float>& outputValues) const = 0;

    virtual INeuralNetworkDataSet* CreateAssociatedDataSet() const = 0;

    virtual bool IsCreated(void) const = 0;

    static void TrainFromFileAsStatic(AbstractNeuralNetwork* instance,
                                      const std::string& filename,
                                      AbstractNeuralNetworkTrainingProgressCounter* progress);
    static void TrainFromDataSetAsStatic(AbstractNeuralNetwork* instance,
                                         INeuralNetworkDataSet* dataset,
                                         AbstractNeuralNetworkTrainingProgressCounter* progress);
};

#endif // ABSTRACTNEURALNETWORK_H
