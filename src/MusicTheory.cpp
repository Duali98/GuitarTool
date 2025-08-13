#include "MusicTheory.h"
#include <cmath>

namespace {
	static const std::array<juce::String, 12> kNoteNames {
		"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"
	};

	static std::vector<ScaleDef> kScales = {
		{ "Major (Ionian)", {0,2,4,5,7,9,11} },
		{ "Natural Minor (Aeolian)", {0,2,3,5,7,8,10} },
		{ "Harmonic Minor", {0,2,3,5,7,8,11} },
		{ "Melodic Minor (Asc)", {0,2,3,5,7,9,11} },
		{ "Dorian", {0,2,3,5,7,9,10} },
		{ "Phrygian", {0,1,3,5,7,8,10} },
		{ "Lydian", {0,2,4,6,7,9,11} },
		{ "Mixolydian", {0,2,4,5,7,9,10} },
		{ "Locrian", {0,1,3,5,6,8,10} },
		{ "Major Pentatonic", {0,2,4,7,9} },
		{ "Minor Pentatonic", {0,3,5,7,10} },
		{ "Blues", {0,3,5,6,7,10} },
		{ "Whole Tone", {0,2,4,6,8,10} },
		{ "Diminished (H-W)", {0,1,3,4,6,7,9,10} },
		{ "Diminished (W-H)", {0,2,3,5,6,8,9,11} },
		{ "Chromatic", {0,1,2,3,4,5,6,7,8,9,10,11} },
	};

	static std::vector<ChordDef> kChords = {
		{ "Maj", {0,4,7} },
		{ "min", {0,3,7} },
		{ "dim", {0,3,6} },
		{ "+ (aug)", {0,4,8} },
		{ "Maj7", {0,4,7,11} },
		{ "min7", {0,3,7,10} },
		{ "7 (dom7)", {0,4,7,10} },
		{ "dim7", {0,3,6,9} },
		{ "m7b5 (ø)", {0,3,6,10} },
		{ "sus2", {0,2,7} },
		{ "sus4", {0,5,7} },
		{ "6", {0,4,7,9} },
		{ "m6", {0,3,7,9} },
		{ "add9", {0,4,7,2} },
		{ "9", {0,4,7,10,2} },
		{ "m9", {0,3,7,10,2} },
		{ "11", {0,4,7,10,2,5} },
		{ "13", {0,4,7,10,2,5,9} },
	};
}

namespace MusicTheory {
	const std::array<int, 6> standardTuningOpenMidi { 40, 45, 50, 55, 59, 64 };

	const juce::String& noteName(NoteName n)
	{
		return kNoteNames[static_cast<int>(n) % 12];
	}

	const std::vector<ScaleDef>& allScales()
	{
		return kScales;
	}

	const ScaleDef& getScale(ScaleId id)
	{
		jassert(id >= 0 && id < (int)kScales.size());
		return kScales[(size_t)id];
	}

	const std::vector<ChordDef>& allChords()
	{
		return kChords;
	}

	const ChordDef& getChord(ChordId id)
	{
		jassert(id >= 0 && id < (int)kChords.size());
		return kChords[(size_t)id];
	}

	int noteNameToSemitone(const juce::String& name)
	{
		for (int i = 0; i < (int)kNoteNames.size(); ++i)
			if (name.equalsIgnoreCase(kNoteNames[(size_t)i])) return i;
		return 0;
	}

	int midiFor(NoteName note, int octave)
	{
		int semitone = static_cast<int>(note);
		return (octave + 1) * 12 + semitone; // MIDI octave definition: C4=60
	}

	double frequencyForMidi(int midiNote)
	{
		return 440.0 * std::pow(2.0, (midiNote - 69) / 12.0);
	}

	double frequencyFor(NoteName note, int octave)
	{
		return frequencyForMidi(midiFor(note, octave));
	}
}