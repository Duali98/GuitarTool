#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "MusicTheory.h"

class TrainerComponent : public juce::Component,
						  private juce::Button::Listener
{
public:
	TrainerComponent();
	~TrainerComponent() override;

	void resized() override;
	void paint(juce::Graphics& g) override;

private:
	juce::Label title { {}, "Fretboard Trainer" };
	juce::Label instruction { {}, "Find the note" };
	juce::Label targetString { {}, "String: E6" };
	juce::Label targetNote { {}, "Note: C" };
	juce::TextButton nextButton { "Next" };
	juce::Label result { {}, "" };

	void buttonClicked(juce::Button* b) override;
	void pickNewTarget();
};