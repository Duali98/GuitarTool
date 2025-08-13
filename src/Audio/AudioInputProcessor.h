#pragma once

#include <juce_audio_devices/juce_audio_devices.h>
#include "PitchDetector.h"

class AudioInputProcessor : public juce::AudioIODeviceCallback
{
public:
	AudioInputProcessor();
	~AudioInputProcessor() override;

	void audioDeviceAboutToStart(juce::AudioIODevice* device) override;
	void audioDeviceStopped() override;
	void audioDeviceIOCallbackWithContext(const float* const* inputChannelData, int numInputChannels,
											  float* const* outputChannelData, int numOutputChannels,
											  int numSamples,
											  const juce::AudioIODeviceCallbackContext& context) override;

	std::function<void(float)> onPitchDetectedHz;

private:
	PitchDetector detector;
	double sampleRate { 44100.0 };
	std::vector<float> monoBuffer;
};