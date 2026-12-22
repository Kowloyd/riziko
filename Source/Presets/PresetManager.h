#pragma once
#include "../Parameters/ParamLayout.h"
#include <juce_audio_processors/juce_audio_processors.h>

namespace mpx
{
struct Preset
{
    juce::String name, category, family, author, folder;
    juce::StringArray tags;
    std::vector<std::pair<int, float>> values;      // parameter index -> value; anything missing = default
    bool factory = false;
    juce::File file;
    juce::String key() const { return factory ? "factory/" + name : "user/" + folder + "/" + name; }
};

// Factory bank (read-only, compiled into the plug-in) + user bank (one JSON file per preset).
// Message thread only.
class PresetManager : public juce::ChangeBroadcaster
{
public:
    static constexpr int kVersion = 1;
    explicit PresetManager (juce::AudioProcessorValueTreeState&, juce::File userRoot = {});

    // --- browsing
    const juce::OwnedArray<Preset>& all() const { return presets; }
    int numFactory() const { return factoryCount; }
    juce::StringArray categories() const;
    juce::StringArray folders() const;
    struct Filter { enum Bank { All, Factory, User, Favorites, Recent } bank = All; juce::String category, folder, search; };
    juce::Array<const Preset*> find (const Filter&) const;
    const Preset* current() const;
    juce::String currentName() const { return currentTitle; }
    bool isModified() const;

    // --- loading / saving
    void load (const Preset&);
    void step (int delta);                                  // previous / next inside the last filter
    void setBrowseContext (const Filter& f) { context = f; }
    juce::Result save();                                    // overwrite the current user preset; refused for factory presets
    juce::Result saveAs (juce::String name, juce::String category, juce::String folder, juce::StringArray tags, bool overwrite = false);
    juce::Result rename (const Preset&, const juce::String& newName);
    juce::Result remove (const Preset&);
    juce::Result duplicate (const Preset&);
    juce::Result setCategory (const Preset&, const juce::String& category);
    juce::Result createFolder (const juce::String& name);
    juce::Result importFile (const juce::File&);            // preset or bank, detected from the content
    juce::Result exportPreset (const Preset&, const juce::File&) const;
    juce::Result exportBank (const juce::Array<const Preset*>&, const juce::String& bankName, const juce::File&) const;
    void toggleFavorite (const Preset&);
    bool isFavorite (const Preset& p) const { return favorites.contains (p.key()); }

    // --- A/B
    void selectSlot (int slot);
    int slot() const { return activeSlot; }
    void copySlotToOther();

    // --- complete state (used by the host session)
    juce::var getState() const;
    void setState (const juce::var&);
    ParamBlock snapshot() const;
    void apply (const ParamBlock&);

    static juce::var toJson (const Preset&);
    static bool fromJson (const juce::var&, Preset&, juce::String& error);
    juce::File userFolder() const { return root; }
    void rescan();

private:
    static juce::var migrate (juce::var preset);            // upgrades older files step by step
    void loadFactory();
    void loadIndex(); void saveIndex() const;
    juce::Result writeUser (Preset&, bool overwrite);
    Preset capture() const;
    void touchRecent (const juce::String& key);

    juce::AudioProcessorValueTreeState& state;
    std::vector<juce::RangedAudioParameter*> params;
    juce::File root;
    juce::OwnedArray<Preset> presets; int factoryCount = 0;
    juce::StringArray favorites, recent;
    juce::String currentKey, currentTitle { "Init" };
    ParamBlock reference {}; std::array<ParamBlock, 2> slots {}; std::array<juce::String, 2> slotKeys, slotTitles; int activeSlot = 0;
    Filter context;
};
}
