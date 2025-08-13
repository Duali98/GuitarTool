#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_utils/juce_audio_utils.h>

class SettingsComponent : public juce::Component
{
public:
	SettingsComponent();
	~SettingsComponent() override;

	void resized() override;

private:
	juce::AudioDeviceManager deviceManager;
	std::unique_ptr<juce::AudioDeviceSelectorComponent> selector;
};