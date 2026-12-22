#include "PresetBrowser.h"

namespace gui
{
PresetBrowser::PresetBrowser (MonoPolyXProcessor& p) : proc (p)
{
    setWantsKeyboardFocus (true); setOpaque (true);
    for (auto* l : { &list, &side }) { l->setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack); l->setRowHeight (21); addAndMakeVisible (l); }
    list.setModel (this); side.setModel (&sideModel);
    sideModel.pick = [this] (const SideModel::Row& r) { const auto s = filter.search; filter = r.f; filter.search = s; proc.presets.setBrowseContext (filter); refreshList(); };
    search.setTextToShowWhenEmpty ("Search name, tag, category...", theme::glowDim); search.setFont (theme::font (theme::Face::Label, 15.f)); search.addListener (this); addAndMakeVisible (search);
    auto add = [this] (const char* t, std::function<void()> f) { auto* b = buttons.add (new juce::TextButton (t)); b->onClick = std::move (f); b->setWantsKeyboardFocus (false); addAndMakeVisible (b); };
    auto& pm = proc.presets;
    add ("SAVE", [this, &pm] { report (pm.save()); }); add ("SAVE AS", [this] { saveAsDialog(); });
    add ("FAVORITE", [this, &pm] { if (auto* s = selected()) pm.toggleFavorite (*s); });
    add ("RENAME", [this, &pm] { if (auto* s = selected()) { if (s->factory) { report (pm.rename (*s, "x")); return; } const auto k = s->key(); ask ("Rename preset", { "Name" }, { s->name }, [this, &pm, k] (const juce::StringArray& v) { for (auto* q : pm.all()) if (q->key() == k) { report (pm.rename (*q, v[0])); break; } }); } });
    add ("DUPLICATE", [this, &pm] { if (auto* s = selected()) report (pm.duplicate (*s)); });
    add ("DELETE", [this, &pm] { if (auto* s = selected()) { if (s->factory) { report (pm.remove (*s)); return; } const auto k = s->key(); juce::Component::SafePointer<PresetBrowser> self (this);
        auto* w = new juce::AlertWindow ("Delete preset", "Move \"" + s->name + "\" to the trash?", juce::MessageBoxIconType::NoIcon, this); w->addButton ("Delete", 1); w->addButton ("Cancel", 0, juce::KeyPress (juce::KeyPress::escapeKey));
        w->enterModalState (true, juce::ModalCallbackFunction::create ([self, k] (int r) { if (r && self) for (auto* q : self->proc.presets.all()) if (q->key() == k) { self->report (self->proc.presets.remove (*q)); break; } }), true); } });
    add ("CATEGORY", [this, &pm] { if (auto* s = selected()) { if (s->factory) { report (pm.setCategory (*s, {})); return; } const auto k = s->key(); juce::PopupMenu m; const auto cats = pm.categories(); for (int i = 0; i < cats.size(); ++i) m.addItem (i + 1, cats[i]); juce::Component::SafePointer<PresetBrowser> self (this); m.showMenuAsync (juce::PopupMenu::Options(), [self, k, cats] (int r) { if (r && self) for (auto* q : self->proc.presets.all()) if (q->key() == k) { self->report (self->proc.presets.setCategory (*q, cats[r - 1])); break; } }); } });
    add ("NEW FOLDER", [this, &pm] { ask ("New folder", { "Name" }, { "" }, [this, &pm] (const juce::StringArray& v) { report (pm.createFolder (v[0])); refresh(); }); });
    add ("IMPORT", [this, &pm] { choose (false, "Import preset or bank", {}, "*.mpx;*.mpxbank;*.json", [this, &pm] (juce::File f) { report (pm.importFile (f)); }); });
    add ("EXPORT", [this, &pm] { if (auto* s = selected()) { const Preset copy = *s; choose (true, "Export preset", s->name + ".mpx", "*.mpx", [this, &pm, copy] (juce::File f) { report (pm.exportPreset (copy, f.withFileExtension ("mpx"))); }); } });
    add ("EXPORT BANK", [this, &pm] { choose (true, "Export the list shown", "My Bank.mpxbank", "*.mpxbank", [this, &pm] (juce::File f) { report (pm.exportBank (shown, f.getFileNameWithoutExtension(), f.withFileExtension ("mpxbank"))); }); });
    add ("CLOSE", [this] { setVisible (false); });
    pm.addChangeListener (this);
}
void PresetBrowser::ask (const juce::String& title, const juce::StringArray& fields, const juce::StringArray& init, std::function<void (const juce::StringArray&)> f)
{
    auto* w = new juce::AlertWindow (title, {}, juce::MessageBoxIconType::NoIcon, this); for (int i = 0; i < fields.size(); ++i) w->addTextEditor (fields[i], init[i], fields[i]);
    w->addButton ("OK", 1, juce::KeyPress (juce::KeyPress::returnKey)); w->addButton ("Cancel", 0, juce::KeyPress (juce::KeyPress::escapeKey)); juce::Component::SafePointer<PresetBrowser> self (this);
    w->enterModalState (true, juce::ModalCallbackFunction::create ([self, w, fields, f] (int r) { if (! r || ! self) return; juce::StringArray v; for (auto& x : fields) v.add (w->getTextEditorContents (x)); f (v); }), true);
}
void PresetBrowser::choose (bool saving, const juce::String& title, const juce::String& name, const juce::String& pattern, std::function<void (juce::File)> f)
{
    chooser = std::make_unique<juce::FileChooser> (title, juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile (juce::File::createLegalFileName (name)), pattern);
    juce::Component::SafePointer<PresetBrowser> self (this);
    chooser->launchAsync (saving ? juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting : juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [self, f] (const juce::FileChooser& c) { if (self && c.getResult() != juce::File()) f (c.getResult()); });
}
void PresetBrowser::saveAsDialog()
{
    auto& pm = proc.presets; auto* c = pm.current();
    ask ("Save preset as", { "Name", "Category", "Folder", "Tags (comma separated)" }, { pm.currentName(), c ? c->category : juce::String ("User"), c ? c->folder : juce::String(), c ? c->tags.joinIntoString (", ") : juce::String() }, [this, &pm] (const juce::StringArray& v)
    { auto t = juce::StringArray::fromTokens (v[3], ",", ""); t.trim(); t.removeEmptyStrings(); auto r = pm.saveAs (v[0], v[1], v[2], t); report (r); if (r.failed() && ! isVisible()) setVisible (true); });
}
void PresetBrowser::buildSide()
{
    using F = PresetManager::Filter; auto& rows = sideModel.rows; rows.clear(); auto& pm = proc.presets; auto row = [&] (juce::String t, F f, bool h = false) { rows.push_back ({ std::move (t), std::move (f), h }); };
    row ("All presets", {}); row ("Favorites", { F::Favorites, {}, {}, {} }); row ("Recently used", { F::Recent, {}, {}, {} });
    row ("FACTORY", {}, true); row ("Factory bank", { F::Factory, {}, {}, {} }); juce::StringArray fc; for (int i = 0; i < pm.numFactory(); ++i) fc.addIfNotAlreadyThere (pm.all()[i]->category); for (auto& c : fc) row ("   " + c, { F::Factory, c, {}, {} });
    row ("FAMILIES", {}, true); for (auto* f : { "ORIGINAL DNA", "EXTENDED ANALOG", "EXPERIMENTAL" }) row ("   " + juce::String (f), { F::All, {}, {}, {} });
    row ("USER", {}, true); row ("User bank", { F::User, {}, {}, {} }); for (auto& f : pm.folders()) row ("   " + f, { F::User, {}, f, {} });
    side.updateContent();
}
void PresetBrowser::refresh() { buildSide(); refreshList(); repaint(); }
void PresetBrowser::refreshList()
{
    shown = proc.presets.find (filter);
    const int sr = side.getSelectedRow(); if (sr >= 0 && sr < (int) sideModel.rows.size()) { const auto fam = sideModel.rows[(size_t) sr].title.trim(); if (fam == "ORIGINAL DNA" || fam == "EXTENDED ANALOG" || fam == "EXPERIMENTAL") for (int i = shown.size(); --i >= 0;) if (shown[i]->family != fam) shown.remove (i); }
    list.updateContent(); const int c = shown.indexOf (proc.presets.current()); if (c >= 0) list.selectRow (c); list.repaint(); repaint();
}
void PresetBrowser::SideModel::paintListBoxItem (int r, juce::Graphics& g, int w, int h, bool sel)
{
    if (r >= (int) rows.size()) return; auto& x = rows[(size_t) r]; if (sel && ! x.header) { g.setColour (theme::ink.brighter (0.15f)); g.fillRoundedRectangle (1, 1, (float) w - 2, (float) h - 2, 2.f); }
    theme::label (g, x.title, Rf (8, x.header ? 4.f : 0.f, (float) w - 10, (float) h), x.header ? 11.f : 14.5f, juce::Justification::centredLeft, x.header ? theme::amber : theme::glow, x.header ? theme::Face::Label : theme::Face::Plain);
}
void PresetBrowser::paintListBoxItem (int r, juce::Graphics& g, int w, int h, bool sel)
{
    if (r >= shown.size()) return; auto* p = shown[r]; const bool cur = p == proc.presets.current(); if (sel) { g.setColour (theme::ink.brighter (0.15f)); g.fillRoundedRectangle (1, 1, (float) w - 2, (float) h - 2, 2.f); }
    if (cur) theme::led (g, { 10, (float) h * 0.5f }, 3.f, 1.f);
    theme::label (g, p->name, Rf (22, 0, 220, (float) h), 15.f, juce::Justification::centredLeft, theme::glow); theme::label (g, p->factory ? p->category : p->category + (p->folder.isEmpty() ? "" : "  /  " + p->folder), Rf (250, 0, 170, (float) h), 13.5f, juce::Justification::centredLeft, theme::glowDim, theme::Face::Plain);
    theme::label (g, p->tags.joinIntoString (", "), Rf (424, 0, (float) w - 470, (float) h), 13.5f, juce::Justification::centredLeft, theme::glowDim, theme::Face::Plain);
    const Rf st ((float) w - 30, (float) h * 0.5f - 6, 12, 12); juce::Path s; s.addStar (st.getCentre(), 5, 2.6f, 6.f); if (proc.presets.isFavorite (*p)) { g.setColour (theme::amber); g.fillPath (s); } else { g.setColour (theme::glowDim.withAlpha (0.6f)); g.strokePath (s, juce::PathStrokeType (0.9f)); }
}
void PresetBrowser::listBoxItemClicked (int r, const juce::MouseEvent& e) { if (r >= shown.size()) return; if (e.x > list.getWidth() - 44) proc.presets.toggleFavorite (*shown[r]); else if (shown[r] != proc.presets.current()) { message = {}; proc.presets.load (*shown[r]); } }
void PresetBrowser::paint (juce::Graphics& g)
{
    g.fillAll (theme::panel); const auto d = getLocalBounds().toFloat().reduced (12).withTrimmedTop (28).withTrimmedBottom (30); theme::drawDisplay (g, d);
    g.setColour (theme::glowDim.withAlpha (0.3f)); g.fillRect (Rf (d.getX() + 214, d.getY() + 8, 1, d.getHeight() - 16));
    theme::label (g, "PRESET BROWSER", Rf (14, 8, 200, 24), 18.f, juce::Justification::centredLeft, theme::ink, theme::Face::Title);
    theme::label (g, message.isEmpty() ? juce::String (shown.size()) + " presets" : message, Rf (560, 8, (float) getWidth() - 574, 24), 14.f, juce::Justification::centredRight, message.isEmpty() ? theme::ink : theme::red);
}
void PresetBrowser::resized()
{
    auto r = getLocalBounds().reduced (12); auto top = r.removeFromTop (28); search.setBounds (top.withTrimmedLeft (220).withWidth (320).withHeight (23)); auto b = r.removeFromBottom (30).withTrimmedTop (8); const int w = b.getWidth() / buttons.size(); for (auto* x : buttons) x->setBounds (b.removeFromLeft (w).withTrimmedRight (5));
    side.setBounds (r.removeFromLeft (212).reduced (4, 8)); list.setBounds (r.withTrimmedLeft (6).reduced (4, 8));
}
}
