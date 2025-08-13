#include "ScaleChordControls.h"

ScaleChordControls::ScaleChordControls(Mode m) : mode(m)
{
	addAndMakeVisible(rootLabel);
	addAndMakeVisible(rootCombo);
	addAndMakeVisible(choiceLabel);
	addAndMakeVisible(choiceCombo);

	rootLabel.setColour(juce::Label::textColourId, juce::Colours::white);
	choiceLabel.setColour(juce::Label::textColourId, juce::Colours::white);

	// Populate root notes
	int itemId = 1;
	for (int i = 0; i < 12; ++i)
	{
		rootCombo.addItem(MusicTheory::noteName(static_cast<NoteName>(i)), itemId++);
	}
	rootCombo.setSelectedId(1);
	rootCombo.addListener(this);

	refreshChoices();
	choiceCombo.addListener(this);
}

ScaleChordControls::~ScaleChordControls() = default;

void ScaleChordControls::refreshChoices()
{
	choiceCombo.clear(juce::dontSendNotification);
	int itemId = 1;
	if (mode == Mode::Scale)
	{
		for (const auto& s : MusicTheory::allScales())
			choiceCombo.addItem(s.name, itemId++);
	}
	else
	{
		for (const auto& c : MusicTheory::allChords())
			choiceCombo.addItem(c.name, itemId++);
	}
	choiceCombo.setSelectedId(1);
}

void ScaleChordControls::resized()
{
	auto area = getLocalBounds();
	auto pad = 8;
	auto labelW = 60;
	auto boxW = juce::jmin(300, area.getWidth()/3);

	auto row = area.removeFromTop(40).reduced(pad);
	rootLabel.setBounds(row.removeFromLeft(labelW));
	rootCombo.setBounds(row.removeFromLeft(boxW));

	row = area.removeFromTop(40).reduced(pad);
	choiceLabel.setBounds(row.removeFromLeft(labelW));
	choiceCombo.setBounds(row.removeFromLeft(boxW));
}

void ScaleChordControls::comboBoxChanged(juce::ComboBox* combo)
{
	if (combo == &rootCombo || combo == &choiceCombo)
		updateSelectionAndNotify();
}

void ScaleChordControls::updateSelectionAndNotify()
{
	selection.mode = mode;
	selection.rootNote = static_cast<NoteName>(rootCombo.getSelectedItemIndex());
	if (mode == Mode::Scale)
		selection.scaleId = choiceCombo.getSelectedItemIndex();
	else
		selection.chordId = choiceCombo.getSelectedItemIndex();

	if (onSelectionChanged) onSelectionChanged(selection);
}