#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "FretboardComponent.h"
#include "ScaleChordControls.h"
#include "TrainerComponent.h"
#include "SettingsComponent.h"

class MainComponent : public juce::Component
{
public:
	MainComponent();
	~MainComponent() override;

	void resized() override;

private:
	juce::TabbedComponent tabs { juce::TabbedButtonBar::TabsAtTop };

	// Scales tab
	std::unique_ptr<FretboardComponent> scalesFretboard;
	std::unique_ptr<ScaleChordControls> scalesControls;
	std::unique_ptr<juce::Component> scalesPage;

	// Chords tab
	std::unique_ptr<FretboardComponent> chordsFretboard;
	std::unique_ptr<ScaleChordControls> chordsControls;
	std::unique_ptr<juce::Component> chordsPage;

	// Trainer tab
	std::unique_ptr<TrainerComponent> trainerPage;

	// Settings tab
	std::unique_ptr<SettingsComponent> settingsPage;
};