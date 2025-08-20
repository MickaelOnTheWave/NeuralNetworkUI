#ifndef INEURALNETWORKDATASET_H
#define INEURALNETWORKDATASET_H

#include <string>
#include <vector>

class INeuralNetworkDataSet
{
public :
    virtual ~INeuralNetworkDataSet() = default;

    virtual bool LoadFromFile(const std::string& filename) = 0;
    virtual void GetInputs(unsigned int exampleIndex, std::vector<float>& inputs) = 0;
    virtual void GetOutputs(unsigned int exampleIndex, std::vector<float>& outputs) = 0;
    virtual bool IsEmpty() const = 0;
    virtual unsigned int GetExampleNumber(void) const = 0;
};

#endif // INEURALNETWORKDATASET_H
