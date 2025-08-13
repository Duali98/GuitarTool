#include "LookAndFeelDark.h"

DarkLookAndFeel::DarkLookAndFeel()
{
	setColourScheme(juce::LookAndFeel_V4::getDarkColourScheme());

	setColour(juce::ResizableWindow::backgroundColourId, juce::Colours::black);
	setColour(juce::DocumentWindow::backgroundColourId, juce::Colours::black);
	setColour(juce::TabbedComponent::backgroundColourId, juce::Colours::black);
	setColour(juce::TabbedButtonBar::tabOutlineColourId, juce::Colour(0xff2a2a2a));
	setColour(juce::TabbedButtonBar::frontTextColourId, juce::Colours::white);
	setColour(juce::Label::textColourId, juce::Colours::white);
	setColour(juce::TextButton::buttonColourId, juce::Colour(0xff202020));
	setColour(juce::TextButton::textColourOnId, juce::Colours::white);
	setColour(juce::TextButton::textColourOffId, juce::Colours::white);
	setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff101010));
	setColour(juce::ComboBox::textColourId, juce::Colours::white);
	setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0xff101010));
	setColour(juce::PopupMenu::textColourId, juce::Colours::white);
	setColour(juce::ListBox::backgroundColourId, juce::Colour(0xff101010));
	setColour(juce::Slider::backgroundColourId, juce::Colour(0xff101010));
	setColour(juce::Slider::thumbColourId, juce::Colours::white);
	setColour(juce::Slider::trackColourId, juce::Colour(0xff2e2e2e));
	setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff101010));
	setColour(juce::TextEditor::textColourId, juce::Colours::white);
}