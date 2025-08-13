#include "TrainerComponent.h"

TrainerComponent::TrainerComponent()
{
	addAndMakeVisible(title);
	addAndMakeVisible(instruction);
	addAndMakeVisible(targetString);
	addAndMakeVisible(targetNote);
	addAndMakeVisible(nextButton);
	addAndMakeVisible(result);

	title.setColour(juce::Label::textColourId, juce::Colours::white);
	instruction.setColour(juce::Label::textColourId, juce::Colours::white);
	targetString.setColour(juce::Label::textColourId, juce::Colours::white);
	targetNote.setColour(juce::Label::textColourId, juce::Colours::white);
	result.setColour(juce::Label::textColourId, juce::Colours::lightgreen);

	nextButton.addListener(this);
	pickNewTarget();
}

TrainerComponent::~TrainerComponent() = default;

void TrainerComponent::resized()
{
	auto area = getLocalBounds().reduced(16);
	auto top = area.removeFromTop(40);
	title.setBounds(top);

	auto row = area.removeFromTop(30);
	instruction.setBounds(row);

	row = area.removeFromTop(30);
	targetString.setBounds(row.removeFromLeft(area.getWidth()/2));
	targetNote.setBounds(row);

	row = area.removeFromTop(40);
	nextButton.setBounds(row.removeFromLeft(120));
	result.setBounds(area.removeFromTop(30));
}

void TrainerComponent::paint(juce::Graphics& g)
{
	g.fillAll(juce::Colours::black);
}

void TrainerComponent::buttonClicked(juce::Button* b)
{
	if (b == &nextButton)
		pickNewTarget();
}

void TrainerComponent::pickNewTarget()
{
	juce::Random r;
	int stringIdx = r.nextInt(6); // 0..5
	int noteIdx = r.nextInt(12);

	static const char* stringNames[6] = { "E6", "B2", "G3", "D4", "A5", "E6" };
	targetString.setText(juce::String("String: ") + stringNames[stringIdx], juce::dontSendNotification);
	targetNote.setText(juce::String("Note: ") + MusicTheory::noteName(static_cast<NoteName>(noteIdx)), juce::dontSendNotification);
	result.setText("", juce::dontSendNotification);
}