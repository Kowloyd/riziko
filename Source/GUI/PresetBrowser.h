#pragma once
#include "Controls.h"

namespace gui
{
class PresetBrowser : public juce::Component, private juce::ListBoxModel, private juce::ChangeListener, private juce::TextEditor::Listener
{
public:
    explicit PresetBrowser (MonoPolyXProcessor&);
    ~PresetBrowser() override { proc.presets.removeChangeListener (this); list.setModel (nullptr); side.setModel (nullptr); }
    void paint (juce::Graphics&) override;
    void resized() override;
    bool keyPressed (const juce::KeyPress& k) override { if (k == juce::KeyPress::escapeKey) { setVisible (false); return true; } return false; }
    void visibilityChanged() override { if (isVisible()) refresh(); }
    void saveAsDialog();
private:
    struct SideModel : juce::ListBoxModel
    {
        struct Row { juce::String title; PresetManager::Filter f; bool header = false; }; std::vector<Row> rows; std::function<void (const Row&)> pick;
        int getNumRows() override { return (int) rows.size(); }
        void paintListBoxItem (int, juce::Graphics&, int, int, bool) override;
        void selectedRowsChanged (int r) override { if (r >= 0 && r < (int) rows.size() && ! rows[(size_t) r].header && pick) pick (rows[(size_t) r]); }
    } sideModel;
    int getNumRows() override { return shown.size(); }
    void paintListBoxItem (int, juce::Graphics&, int, int, bool) override;
    void listBoxItemClicked (int, const juce::MouseEvent&) override;
    void listBoxItemDoubleClicked (int, const juce::MouseEvent&) override { setVisible (false); }
    void changeListenerCallback (juce::ChangeBroadcaster*) override { if (isVisible()) refresh(); }
    void textEditorTextChanged (juce::TextEditor&) override { filter.search = search.getText(); proc.presets.setBrowseContext (filter); refreshList(); }
    void refresh(); void refreshList(); void buildSide();
    const Preset* selected() const { const int r = list.getSelectedRow(); return r >= 0 && r < shown.size() ? shown[r] : nullptr; }
    void report (const juce::Result& r) { message = r.wasOk() ? juce::String() : r.getErrorMessage(); repaint(); }
    void ask (const juce::String& title, const juce::StringArray& fields, const juce::StringArray& init, std::function<void (const juce::StringArray&)>);
    void choose (bool saving, const juce::String& title, const juce::String& name, const juce::String& pattern, std::function<void (juce::File)>);
    MonoPolyXProcessor& proc; juce::ListBox list, side; juce::TextEditor search; juce::OwnedArray<juce::TextButton> buttons; juce::Array<const Preset*> shown; PresetManager::Filter filter; juce::String message; std::unique_ptr<juce::FileChooser> chooser;
};
}
