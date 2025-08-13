#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "MusicTheory.h"

class ScaleChordControls : public juce::Component,
						    private juce::ComboBox::Listener
{
public:
	enum class Mode { Scale, Chord };

	struct Selection {
		Mode mode { Mode::Scale };
		NoteName rootNote { NoteName::C };
		ScaleId scaleId { 0 };
		ChordId chordId { 0 };
	};

	explicit ScaleChordControls(Mode mode);
	~ScaleChordControls() override;

	std::function<void(const Selection&)> onSelectionChanged;

	void resized() override;

private:
	Mode mode;
	Selection selection;

	juce::Label rootLabel { {}, "Root" };
	juce::ComboBox rootCombo;

	juce::Label choiceLabel { {}, "Type" };
	juce::ComboBox choiceCombo;

	void comboBoxChanged(juce::ComboBox* comboBoxThatHasChanged) override;
	void refreshChoices();
	void updateSelectionAndNotify();
};