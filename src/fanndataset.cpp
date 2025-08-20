#include "fanndataset.h"

FannDataset::FannDataset() : data(nullptr)
{

}

FannDataset::~FannDataset()
{
    delete data;
}

bool FannDataset::LoadFromFile(const std::string &filename)
{
    delete data;
    data = fann_read_train_from_file(filename.c_str());
    return (data != NULL);
}

void FannDataset::GetInputs(unsigned int exampleIndex, std::vector<float> &inputs)
{
    unsigned int length = fann_num_input_train_data(data);
    for (unsigned int i=0; i<length; ++i)
        inputs.push_back(data->input[exampleIndex][i]);
}

void FannDataset::GetOutputs(unsigned int exampleIndex, std::vector<float> &outputs)
{
    unsigned int length = fann_num_output_train_data(data);
    for (unsigned int i=0; i<length; ++i)
        outputs.push_back(data->output[exampleIndex][i]);
}

bool FannDataset::IsEmpty() const
{
    return (data == nullptr);
}

unsigned int FannDataset::GetExampleNumber() const
{
    return fann_length_train_data(data);
}

fann_train_data *FannDataset::GetData()
{
    return data;
}
