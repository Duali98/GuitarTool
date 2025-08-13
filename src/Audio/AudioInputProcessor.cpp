#include "AudioInputProcessor.h"

AudioInputProcessor::AudioInputProcessor() = default;
AudioInputProcessor::~AudioInputProcessor() = default;

void AudioInputProcessor::audioDeviceAboutToStart(juce::AudioIODevice* device)
{
	sampleRate = device ? device->getCurrentSampleRate() : 44100.0;
}

void AudioInputProcessor::audioDeviceStopped()
{
}

void AudioInputProcessor::audioDeviceIOCallbackWithContext(const float* const* input, int numInputChannels,
																  float* const* output, int numOutputChannels,
																  int numSamples,
																  const juce::AudioIODeviceCallbackContext&)
{
	for (int ch = 0; ch < numOutputChannels; ++ch)
		if (output[ch]) juce::FloatVectorOperations::clear(output[ch], numSamples);

	if (numInputChannels <= 0 || input == nullptr) return;

	monoBuffer.resize((size_t)numSamples);
	const float* first = input[0];
	if (first == nullptr) return;
	std::copy(first, first + numSamples, monoBuffer.begin());

	float hz = detector.estimatePitchHz(monoBuffer.data(), numSamples, sampleRate);
	if (onPitchDetectedHz) onPitchDetectedHz(hz);
}