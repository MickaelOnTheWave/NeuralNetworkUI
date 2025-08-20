#ifndef FANNDATASET_H
#define FANNDATASET_H

#include "INeuralNetworkDataset.h"

#include <fann.h>

class FannDataset : public INeuralNetworkDataSet
{
public :
    FannDataset();
    virtual ~FannDataset();

    virtual bool LoadFromFile(const std::string& filename);
    virtual void GetInputs(unsigned int exampleIndex, std::vector<float>& inputs);
    virtual void GetOutputs(unsigned int exampleIndex, std::vector<float>& outputs);
    virtual bool IsEmpty() const;
    virtual unsigned int GetExampleNumber(void) const;

    fann_train_data* GetData();

private :
    fann_train_data* data;
};
#endif // FANNDATASET_H
