#include "SettingsComponent.h"

SettingsComponent::SettingsComponent()
{
	deviceManager.initialise(1, 2, nullptr, true);
	selector = std::make_unique<juce::AudioDeviceSelectorComponent>(
		deviceManager,
		0, 2,   // min/max inputs
		0, 2,   // min/max outputs
		true,   // show midi input options
		true,   // show midi output selector
		true,   // show channels as stereo pairs
		false   // show advanced settings
	);

	addAndMakeVisible(*selector);
}

SettingsComponent::~SettingsComponent() = default;

void SettingsComponent::resized()
{
	selector->setBounds(getLocalBounds().reduced(10));
}