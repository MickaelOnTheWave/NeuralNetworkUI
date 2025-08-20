#include "fannwrapper.h"

// TODO : if really used, enable back parallel processing.
// This requires installing OpenMP in the machine, and maybe switching to a newer
// gcc (12 instead of 11) and updating Kit...
//#include "parallel_fann.h"
#include "fann.h"
#include <time.h>

FannWrapper::FannWrapper()
    : neuralNetwork(nullptr), outputNumber(0),
      maxEpochs(50), epochsBetweenReports(10), desiredError(0.001)
{
}

FannWrapper::~FannWrapper()
{
    if (neuralNetwork)
        fann_destroy(neuralNetwork);
}

void FannWrapper::Create(const std::vector<unsigned int> &layers)
{
    if (neuralNetwork)
        fann_destroy(neuralNetwork);

    unsigned int networkLayers[layers.size()];
    CopyLayerVectorToPointer(layers, networkLayers);

    neuralNetwork = fann_create_standard_array(layers.size(), networkLayers);
    fann_set_activation_function_hidden(neuralNetwork, FANN_SIGMOID_SYMMETRIC);
    fann_set_activation_function_output(neuralNetwork, FANN_SIGMOID_SYMMETRIC);

    outputNumber = layers.back();
}

void FannWrapper::LoadFromFile(const std::string &filename)
{
    if (neuralNetwork)
        fann_destroy(neuralNetwork);

    neuralNetwork = fann_create_from_file(filename.c_str());
    outputNumber = fann_get_num_output(neuralNetwork);
}

void FannWrapper::SaveToFile(const std::string &filename) const
{
    fann_save(neuralNetwork, filename.c_str());
}

void FannWrapper::SetTrainingOptions(const int _maxEpochs, const float _desiredError)
{
    maxEpochs = _maxEpochs;
    desiredError = _desiredError;

    if (maxEpochs < 100)
        epochsBetweenReports = 1;
    else
        epochsBetweenReports = maxEpochs / 100;
}

void FannWrapper::TrainFromDataSet(INeuralNetworkDataSet *dataset, AbstractNeuralNetworkTrainingProgressCounter *progress)
{
    FannDataset* fannDataset = dynamic_cast<FannDataset*>(dataset);
    if (fannDataset == nullptr)
        return;

    TrainNetwork(fannDataset, progress);
}

void FannWrapper::ForwardPropagate(const std::vector<float> &inputValues,
                                   std::vector<float> &outputValues) const
{
    fann_type* input = new fann_type[inputValues.size()];
    for (unsigned int i=0; i<inputValues.size(); ++i)
        input[i] = inputValues[i];

    fann_type* output = fann_run(neuralNetwork, input);

    for (unsigned int i=0; i<outputNumber; ++i)
        outputValues.push_back(output[i]);
}

INeuralNetworkDataSet *FannWrapper::CreateAssociatedDataSet() const
{
    return new FannDataset();
}

bool FannWrapper::IsCreated() const
{
    return (neuralNetwork != nullptr);
}

void FannWrapper::CopyLayerVectorToPointer(const std::vector<unsigned int> &layerVector,
                                           unsigned int* layerPointer)
{
    for (unsigned int i=0; i<layerVector.size(); ++i)
        layerPointer[i] = layerVector[i];
}

void FannWrapper::TrainNetwork(FannDataset* data, AbstractNeuralNetworkTrainingProgressCounter *progress)
{
    progress->AddStep("Training...", 100);

    time_t startTime = time(NULL);
    int epoch = RunTrainingLoop(data, progress);
    time_t endTime = time(NULL);

    progress->NotifyTrainingFinished(epoch, endTime-startTime);
}

int FannWrapper::RunTrainingLoop(FannDataset *data, AbstractNeuralNetworkTrainingProgressCounter *progress)
{
    const int increment = 100 * epochsBetweenReports / maxEpochs;

    int epoch = 1;
    for(; epoch <= maxEpochs; ++epoch)
    {
/*
        float error = fann_train_epoch_batch_parallel(neuralNetwork, data->GetData(), 4);
        int desired_error_reached = fann_desired_error_reached(neuralNetwork, desiredError);

        bool shouldSendUpdate = (epoch % epochsBetweenReports == 0 || epoch == maxEpochs || epoch == 1 ||
                                  desired_error_reached == 0);
        if (shouldSendUpdate)
            progress->NotifyTrainingUpdate(epoch, error, increment);

        if(desired_error_reached == 0)
            break;
*/
    }
    return epoch;
}
