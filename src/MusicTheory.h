#pragma once

#include <juce_core/juce_core.h>
#include <array>
#include <vector>
#include <map>

enum class NoteName : int {
	C = 0, Cs = 1, D = 2, Ds = 3, E = 4, F = 5, Fs = 6, G = 7, Gs = 8, A = 9, As = 10, B = 11
};

using ScaleId = int;
using ChordId = int;

struct ScaleDef {
	juce::String name;
	std::vector<int> intervals; // in semitones from root [0..11]
	bool contains(int interval) const { return std::find(intervals.begin(), intervals.end(), interval) != intervals.end(); }
};

struct ChordDef {
	juce::String name;
	std::vector<int> intervals; // chord tones in semitones from root
	bool contains(int interval) const { return std::find(intervals.begin(), intervals.end(), interval) != intervals.end(); }
};

namespace MusicTheory {
	const juce::String& noteName(NoteName n);

	const std::vector<ScaleDef>& allScales();
	const ScaleDef& getScale(ScaleId id);

	const std::vector<ChordDef>& allChords();
	const ChordDef& getChord(ChordId id);

	int noteNameToSemitone(const juce::String& name);
	int midiFor(NoteName note, int octave);
	double frequencyForMidi(int midiNote);
	double frequencyFor(NoteName note, int octave);

	// Guitar helpers
	extern const std::array<int, 6> standardTuningOpenMidi; // E2 A2 D3 G3 B3 E4
}