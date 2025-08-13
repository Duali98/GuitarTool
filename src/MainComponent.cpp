#include "MainComponent.h"
#include "MusicTheory.h"

namespace {
	std::unique_ptr<juce::Component> makeScalesPage(std::unique_ptr<FretboardComponent>& fretboard,
		std::unique_ptr<ScaleChordControls>& controls)
	{
		auto container = std::make_unique<juce::Component>();
		fretboard = std::make_unique<FretboardComponent>();
		controls = std::make_unique<ScaleChordControls>(ScaleChordControls::Mode::Scale);

		container->addAndMakeVisible(*controls);
		container->addAndMakeVisible(*fretboard);

		controls->onSelectionChanged = [fretboardPtr = fretboard.get()](const ScaleChordControls::Selection& sel)
		{
			if (sel.mode == ScaleChordControls::Mode::Scale)
				fretboardPtr->setHighlightedScale(sel.rootNote, sel.scaleId);
		};

		container->onResize = [controlsPtr = controls.get(), fretboardPtr = fretboard.get()](juce::Component& c)
		{
			auto area = c.getLocalBounds().reduced(10);
			auto controlsH = 70;
			controlsPtr->setBounds(area.removeFromTop(controlsH));
			fretboardPtr->setBounds(area);
		};

		return container;
	}

	std::unique_ptr<juce::Component> makeChordsPage(std::unique_ptr<FretboardComponent>& fretboard,
		std::unique_ptr<ScaleChordControls>& controls)
	{
		auto container = std::make_unique<juce::Component>();
		fretboard = std::make_unique<FretboardComponent>();
		controls = std::make_unique<ScaleChordControls>(ScaleChordControls::Mode::Chord);

		container->addAndMakeVisible(*controls);
		container->addAndMakeVisible(*fretboard);

		controls->onSelectionChanged = [fretboardPtr = fretboard.get()](const ScaleChordControls::Selection& sel)
		{
			if (sel.mode == ScaleChordControls::Mode::Chord)
				fretboardPtr->setHighlightedChord(sel.rootNote, sel.chordId);
		};

		container->onResize = [controlsPtr = controls.get(), fretboardPtr = fretboard.get()](juce::Component& c)
		{
			auto area = c.getLocalBounds().reduced(10);
			auto controlsH = 70;
			controlsPtr->setBounds(area.removeFromTop(controlsH));
			fretboardPtr->setBounds(area);
		};

		return container;
	}
}

MainComponent::MainComponent()
{
	addAndMakeVisible(tabs);

	scalesPage = makeScalesPage(scalesFretboard, scalesControls);
	chordsPage = makeChordsPage(chordsFretboard, chordsControls);
	trainerPage = std::make_unique<TrainerComponent>();
	settingsPage = std::make_unique<SettingsComponent>();

	tabs.addTab("Scales", juce::Colours::lightgrey, scalesPage.release(), true);
	tabs.addTab("Chords", juce::Colours::lightgrey, chordsPage.release(), true);
	tabs.addTab("Trainer", juce::Colours::lightgrey, trainerPage.release(), true);
	tabs.addTab("Settings", juce::Colours::lightgrey, settingsPage.release(), true);
}

MainComponent::~MainComponent() = default;

void MainComponent::resized()
{
	tabs.setBounds(getLocalBounds());
}