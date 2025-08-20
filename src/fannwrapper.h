#ifndef FANNWRAPPER_H
#define FANNWRAPPER_H

#include "AbstractNeuralNetwork.h"

#include <fann.h>
#include <string>

#include "abstractneuralnetworktrainingprogresscounter.h"
#include "fanndataset.h"

class FannWrapper : public AbstractNeuralNetwork
{
public:
    FannWrapper();
    virtual ~FannWrapper();

    virtual void Create(const std::vector<unsigned int> &layers);
    virtual void LoadFromFile(const std::string& filename);
    virtual void SaveToFile(const std::string& filename) const;
    virtual void SetTrainingOptions(const int _maxEpochs, const float _desiredError);
    virtual void TrainFromDataSet(INeuralNetworkDataSet* dataset,
                                  AbstractNeuralNetworkTrainingProgressCounter* progress);
    virtual void ForwardPropagate(const std::vector<float>& inputValues,
                                  std::vector<float>& outputValues) const;

    virtual INeuralNetworkDataSet* CreateAssociatedDataSet() const;

    virtual bool IsCreated(void) const;

private:
    void CopyLayerVectorToPointer(const std::vector<unsigned int> &layerVector, unsigned int *layerPointer);

    void TrainNetwork(FannDataset *data, AbstractNeuralNetworkTrainingProgressCounter *progress);

    /**
     * @return epoch at which training looped stopped.
     */
    int RunTrainingLoop(FannDataset *data, AbstractNeuralNetworkTrainingProgressCounter *progress);

    fann *neuralNetwork;
    unsigned int outputNumber;
    int maxEpochs;
    int epochsBetweenReports;
    float desiredError;
};

#endif // FANNWRAPPER_H
