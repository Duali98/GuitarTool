#include "FretboardComponent.h"

FretboardComponent::FretboardComponent() {}

void FretboardComponent::setNumFrets(int n) { numFrets = juce::jlimit(12, 30, n); repaint(); }
void FretboardComponent::setTuning(const std::array<int,6>& t) { openStringMidi = t; repaint(); }

void FretboardComponent::setHighlightedScale(NoteName root, ScaleId scaleId)
{
	refreshMarksForScale(root, scaleId);
	repaint();
}

void FretboardComponent::setHighlightedChord(NoteName root, ChordId chordId)
{
	refreshMarksForChord(root, chordId);
	repaint();
}

void FretboardComponent::refreshMarksForScale(NoteName root, ScaleId scaleId)
{
	marks.clear();
	auto scale = MusicTheory::getScale(scaleId);
	const int rootSemitone = static_cast<int>(root);

	for (int s = 0; s < 6; ++s)
	{
		for (int f = 0; f <= numFrets; ++f)
		{
			int midi = openStringMidi[s] + f;
			int semitone = (midi % 12 + 12) % 12;
			bool isInScale = scale.contains((semitone - rootSemitone + 12) % 12);
			if (isInScale)
			{
				bool isRoot = (semitone == rootSemitone);
				marks.push_back({ s, f, isRoot ? juce::Colours::red : juce::Colours::dodgerblue, isRoot });
			}
		}
	}
}

void FretboardComponent::refreshMarksForChord(NoteName root, ChordId chordId)
{
	marks.clear();
	auto chord = MusicTheory::getChord(chordId);
	const int rootSemitone = static_cast<int>(root);

	for (int s = 0; s < 6; ++s)
	{
		for (int f = 0; f <= numFrets; ++f)
		{
			int midi = openStringMidi[s] + f;
			int semitone = (midi % 12 + 12) % 12;
			int interval = (semitone - rootSemitone + 12) % 12;
			if (chord.contains(interval))
			{
				bool isRoot = (semitone == rootSemitone);
				marks.push_back({ s, f, isRoot ? juce::Colours::red : juce::Colours::green, isRoot });
			}
		}
	}
}

void FretboardComponent::paint(juce::Graphics& g)
{
	auto area = getLocalBounds();
	g.fillAll(juce::Colours::darkgrey);

	const int numStrings = 6;
	const float stringSpacing = area.getHeight() / static_cast<float>(numStrings);
	const float fretSpacing = area.getWidth() / static_cast<float>(numFrets + 1);

	g.setColour(juce::Colours::saddlebrown);
	g.fillRect(area);

	// frets
	g.setColour(juce::Colours::silver);
	for (int f = 0; f <= numFrets; ++f)
	{
		int x = static_cast<int>(area.getX() + f * fretSpacing);
		g.drawLine((float)x, (float)area.getY(), (float)x, (float)area.getBottom(), 2.0f);
	}

	// strings
	g.setColour(juce::Colours::darkslategrey);
	for (int s = 0; s < numStrings; ++s)
	{
		float y = area.getY() + (s + 0.5f) * stringSpacing;
		g.drawLine((float)area.getX(), y, (float)area.getRight(), y, 2.0f);
	}

	// fret markers (dots)
	g.setColour(juce::Colours::lightgrey);
	std::array<int, 9> markerFrets { 3, 5, 7, 9, 12, 15, 17, 19, 21 };
	for (int f : markerFrets)
	{
		if (f > numFrets) break;
		float x = area.getX() + (f - 0.5f) * fretSpacing;
		if (f == 12)
		{
			g.fillEllipse(x - 6.0f, area.getCentreY() - 30.0f, 12.0f, 12.0f);
			g.fillEllipse(x - 6.0f, area.getCentreY() + 18.0f, 12.0f, 12.0f);
		}
		else
		{
			g.fillEllipse(x - 6.0f, area.getCentreY() - 6.0f, 12.0f, 12.0f);
		}
	}

	// notes
	for (const auto& m : marks)
	{
		float y = area.getY() + (m.stringIndex + 0.5f) * stringSpacing;
		float x = area.getX() + (m.fretIndex - 0.5f) * fretSpacing;
		if (m.fretIndex == 0) x = area.getX() + 8.0f;
		g.setColour(m.colour);
		g.fillEllipse(x - 10.0f, y - 10.0f, 20.0f, 20.0f);
		if (m.isRoot)
		{
			g.setColour(juce::Colours::white);
			g.drawEllipse(x - 12.0f, y - 12.0f, 24.0f, 24.0f, 2.0f);
		}
	}
}

void FretboardComponent::resized() {}