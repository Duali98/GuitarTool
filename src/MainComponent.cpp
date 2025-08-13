#include "MainComponent.h"
#include "MusicTheory.h"

namespace {
	struct ControlsFretboardContainer : public juce::Component {
		ScaleChordControls* controls { nullptr };
		FretboardComponent* fretboard { nullptr };
		void resized() override {
			auto area = getLocalBounds().reduced(10);
			int controlsH = 70;
			if (controls) controls->setBounds(area.removeFromTop(controlsH));
			if (fretboard) fretboard->setBounds(area);
		}
	};

	std::unique_ptr<juce::Component> makeScalesPage(std::unique_ptr<FretboardComponent>& fretboard,
		std::unique_ptr<ScaleChordControls>& controls)
	{
		auto container = std::make_unique<ControlsFretboardContainer>();
		fretboard = std::make_unique<FretboardComponent>();
		controls = std::make_unique<ScaleChordControls>(ScaleChordControls::Mode::Scale);

		container->controls = controls.get();
		container->fretboard = fretboard.get();
		container->addAndMakeVisible(*controls);
		container->addAndMakeVisible(*fretboard);

		controls->onSelectionChanged = [fretboardPtr = fretboard.get()](const ScaleChordControls::Selection& sel)
		{
			if (sel.mode == ScaleChordControls::Mode::Scale)
				fretboardPtr->setHighlightedScale(sel.rootNote, sel.scaleId);
		};

		// Trigger initial highlight
		controls->onSelectionChanged({ ScaleChordControls::Mode::Scale, NoteName::C, 0, 0 });

		return container;
	}

	std::unique_ptr<juce::Component> makeChordsPage(std::unique_ptr<FretboardComponent>& fretboard,
		std::unique_ptr<ScaleChordControls>& controls)
	{
		auto container = std::make_unique<ControlsFretboardContainer>();
		fretboard = std::make_unique<FretboardComponent>();
		controls = std::make_unique<ScaleChordControls>(ScaleChordControls::Mode::Chord);

		container->controls = controls.get();
		container->fretboard = fretboard.get();
		container->addAndMakeVisible(*controls);
		container->addAndMakeVisible(*fretboard);

		controls->onSelectionChanged = [fretboardPtr = fretboard.get()](const ScaleChordControls::Selection& sel)
		{
			if (sel.mode == ScaleChordControls::Mode::Chord)
				fretboardPtr->setHighlightedChord(sel.rootNote, sel.chordId);
		};

		// Trigger initial highlight
		controls->onSelectionChanged({ ScaleChordControls::Mode::Chord, NoteName::C, 0, 0 });

		return container;
	}
}

MainComponent::MainComponent()
{
	addAndMakeVisible(tabs);
	tabs.setColour(juce::TabbedComponent::backgroundColourId, juce::Colours::black);
	tabs.getTabbedButtonBar().setColour(juce::TabbedButtonBar::tabOutlineColourId, juce::Colour(0xff2a2a2a));
	tabs.getTabbedButtonBar().setColour(juce::TabbedButtonBar::frontTextColourId, juce::Colours::white);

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