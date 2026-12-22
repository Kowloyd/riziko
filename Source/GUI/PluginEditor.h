#pragma once
#include "Panels.h"
#include "PresetBrowser.h"

class MonoPolyXEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    static constexpr int W = 1200, H = 800;              // design canvas; everything scales from here
    explicit MonoPolyXEditor (MonoPolyXProcessor&);
    ~MonoPolyXEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void showPage (int i) { static_cast<gui::Paged*> (bottom.get())->show (i); }
    void showBrowser (bool b) { browser->setVisible (b); }
    void tick() { timerCallback(); }
private:
    struct Canvas; struct Header; struct Keys;
    void timerCallback() override;
    MonoPolyXProcessor& proc; theme::Look look; juce::TooltipWindow tips { this, 900 };
    std::unique_ptr<Canvas> canvas; std::unique_ptr<Header> header; std::vector<std::unique_ptr<gui::Section>> panels; std::unique_ptr<gui::Section> bottom; std::unique_ptr<gui::PresetBrowser> browser; std::unique_ptr<Keys> keys;
    juce::ComponentBoundsConstrainer limits;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MonoPolyXEditor)
};
