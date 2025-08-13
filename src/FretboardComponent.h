#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "MusicTheory.h"

class FretboardComponent : public juce::Component
{
public:
	FretboardComponent();

	void paint(juce::Graphics& g) override;
	void resized() override;

	void setHighlightedScale(NoteName root, ScaleId scaleId);
	void setHighlightedChord(NoteName root, ChordId chordId);

	void setNumFrets(int numFrets);
	void setTuning(const std::array<int, 6>& stringOpenMidi);

private:
	struct NoteMark { int stringIndex; int fretIndex; juce::Colour colour; bool isRoot; };

	int numFrets { 22 };
	std::array<int, 6> openStringMidi { 40, 45, 50, 55, 59, 64 }; // E2 A2 D3 G3 B3 E4

	std::vector<NoteMark> marks;
	void refreshMarksForScale(NoteName root, ScaleId scaleId);
	void refreshMarksForChord(NoteName root, ChordId chordId);
};