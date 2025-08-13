#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "MainComponent.h"
#include "LookAndFeelDark.h"

class GuitarTrainerApplication : public juce::JUCEApplication
{
public:
	const juce::String getApplicationName() override { return "GuitarTrainer"; }
	const juce::String getApplicationVersion() override { return JUCE_APPLICATION_VERSION_STRING; }
	bool moreThanOneInstanceAllowed() override { return true; }

	void initialise(const juce::String&) override
	{
		juce::LookAndFeel::setDefaultLookAndFeel(&darkLookAndFeel);
		mainWindow.reset(new MainWindow(getApplicationName()));
	}

	void shutdown() override
	{
		mainWindow = nullptr;
		juce::LookAndFeel::setDefaultLookAndFeel(nullptr);
	}

	void systemRequestedQuit() override
	{
		quit();
	}

	void anotherInstanceStarted(const juce::String&) override {}

	class MainWindow : public juce::DocumentWindow
	{
	public:
		MainWindow(juce::String name) : juce::DocumentWindow(name,
			juce::Colours::black,
			juce::DocumentWindow::allButtons)
		{
			setUsingNativeTitleBar(true);
			setContentOwned(new MainComponent(), true);
			centreWithSize(1200, 800);
			setVisible(true);
		}

		void closeButtonPressed() override
		{
			juce::JUCEApplication::getInstance()->systemRequestedQuit();
		}
	};

private:
	std::unique_ptr<MainWindow> mainWindow;
	DarkLookAndFeel darkLookAndFeel;
};