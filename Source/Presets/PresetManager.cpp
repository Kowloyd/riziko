#include "PresetManager.h"
#include <BinaryData.h>

namespace mpx
{
using juce::var; using juce::String; using juce::Result; using juce::File;

PresetManager::PresetManager (juce::AudioProcessorValueTreeState& s, File userRoot) : state (s), root (userRoot)
{
    if (root == File()) root = File::getSpecialLocation (File::userApplicationDataDirectory)
#if JUCE_MAC
                                   .getChildFile ("Application Support")
#endif
                                   .getChildFile ("MonoPolyX").getChildFile ("Presets");
    for (auto& d : paramTable()) params.push_back (state.getParameter (d.id));
    loadFactory(); loadIndex(); rescan();
    reference = snapshot(); slots.fill (reference); slotTitles.fill (currentTitle);
}

// ---------------------------------------------------------------- JSON ------
var PresetManager::toJson (const Preset& p)
{
    auto* o = new juce::DynamicObject(); var v (o);
    o->setProperty ("format", "mpx-preset"); o->setProperty ("version", kVersion);
    o->setProperty ("name", p.name); o->setProperty ("category", p.category); o->setProperty ("family", p.family); o->setProperty ("author", p.author);
    juce::Array<var> t; for (auto& x : p.tags) t.add (x);
    o->setProperty ("tags", t);
    auto* q = new juce::DynamicObject(); var qv (q);
    for (auto& [i, x] : p.values) q->setProperty (juce::Identifier (paramTable()[(size_t) i].id), (double) x);
    o->setProperty ("params", qv);
    return v;
}
var PresetManager::migrate (var p)
{
    // Each step lifts a preset by exactly one version. Parameters added later need
    // no step (missing IDs fall back to defaults); only renamed or rescaled ones do.
    // Example for a future release:
    //   if (version == 1) { rename (p, "old_id", "new_id"); version = 2; }
    int version = p.getProperty ("version", kVersion);
    juce::ignoreUnused (version);
    return p;
}
bool PresetManager::fromJson (const var& in, Preset& p, String& error)
{
    const var j = migrate (in);
    auto* q = j.getProperty ("params", {}).getDynamicObject();
    if (q == nullptr) { error = "Not a MONO/POLY X preset"; return false; }
    if ((int) j.getProperty ("version", kVersion) > 1000) { error = "Unsupported preset version"; return false; }
    p.name = j.getProperty ("name", "Untitled").toString().substring (0, 64); p.category = j.getProperty ("category", "User").toString();
    p.family = j.getProperty ("family", "").toString(); p.author = j.getProperty ("author", "").toString();
    if (auto* t = j.getProperty ("tags", {}).getArray()) for (auto& x : *t) p.tags.add (x.toString());
    p.values.clear();
    for (auto& nv : q->getProperties())
        if (const int i = paramIndex (nv.name.toString().toStdString()); i >= 0)     // unknown IDs from newer versions are skipped
            p.values.emplace_back (i, paramTable()[(size_t) i].clamp ((float) (double) nv.value));
    return true;
}
void PresetManager::loadFactory()
{
    const var bank = juce::JSON::parse (String::fromUTF8 (BinaryData::FactoryBank_json, BinaryData::FactoryBank_jsonSize));
    if (auto* a = bank.getProperty ("presets", {}).getArray())
        for (auto& j : *a)
        {
            auto p = std::make_unique<Preset>(); String e;
            if (fromJson (j, *p, e)) { p->factory = true; p->author = "MONO/POLY X"; presets.add (p.release()); }
        }
    factoryCount = presets.size();
}
void PresetManager::rescan()
{
    presets.removeRange (factoryCount, presets.size() - factoryCount);
    for (auto& f : root.findChildFiles (File::findFiles, true, "*.mpx"))
    {
        auto p = std::make_unique<Preset>(); String e;
        if (! fromJson (juce::JSON::parse (f), *p, e)) continue;         // damaged files are ignored, never deleted
        p->file = f; p->folder = f.getParentDirectory() == root ? String() : f.getParentDirectory().getRelativePathFrom (root);
        presets.add (p.release());
    }
    std::sort (presets.begin() + factoryCount, presets.end(), [] (auto* a, auto* b) { return a->name.compareNatural (b->name) < 0; });
    sendChangeMessage();
}
void PresetManager::loadIndex()
{
    const var j = juce::JSON::parse (root.getChildFile ("index.json"));
    for (auto [k, dst] : { std::pair<const char*, juce::StringArray*> { "favorites", &favorites }, { "recent", &recent } })
        if (auto* a = j.getProperty (k, {}).getArray()) for (auto& x : *a) dst->addIfNotAlreadyThere (x.toString());
}
void PresetManager::saveIndex() const
{
    auto* o = new juce::DynamicObject(); var v (o);
    juce::Array<var> f, r; for (auto& x : favorites) f.add (x); for (auto& x : recent) r.add (x);
    o->setProperty ("favorites", f); o->setProperty ("recent", r);
    if (root.createDirectory()) root.getChildFile ("index.json").replaceWithText (juce::JSON::toString (v));
}

// ------------------------------------------------------------- browsing ------
juce::StringArray PresetManager::categories() const { juce::StringArray c; for (auto* p : presets) if (p->category.isNotEmpty()) c.addIfNotAlreadyThere (p->category); return c; }
juce::StringArray PresetManager::folders() const
{
    juce::StringArray f; for (auto& d : root.findChildFiles (File::findDirectories, true)) f.add (d.getRelativePathFrom (root));
    f.sortNatural(); return f;
}
juce::Array<const Preset*> PresetManager::find (const Filter& f) const
{
    juce::Array<const Preset*> out;
    const auto words = juce::StringArray::fromTokens (f.search.trim(), " ", "");
    auto match = [&] (const Preset* p)
    {
        if (f.bank == Filter::Factory && ! p->factory) return false;
        if (f.bank == Filter::User && p->factory) return false;
        if (f.bank == Filter::Favorites && ! isFavorite (*p)) return false;
        if (f.category.isNotEmpty() && p->category != f.category) return false;
        if (f.folder.isNotEmpty() && p->folder != f.folder) return false;
        const String hay = p->name + " " + p->category + " " + p->family + " " + p->folder + " " + p->tags.joinIntoString (" ");
        for (auto& w : words) if (! hay.containsIgnoreCase (w)) return false;
        return true;
    };
    if (f.bank == Filter::Recent) { for (auto& k : recent) for (auto* p : presets) if (p->key() == k && match (p)) out.add (p); }
    else for (auto* p : presets) if (match (p)) out.add (p);
    return out;
}
const Preset* PresetManager::current() const { for (auto* p : presets) if (p->key() == currentKey) return p; return nullptr; }

ParamBlock PresetManager::snapshot() const
{
    ParamBlock b; for (size_t i = 0; i < params.size(); ++i) b[i] = params[i]->convertFrom0to1 (params[i]->getValue());
    return b;
}
void PresetManager::apply (const ParamBlock& b)
{
    for (size_t i = 0; i < params.size(); ++i)
    {
        const float n = params[i]->convertTo0to1 (paramTable()[i].clamp (b[i]));
        if (std::abs (n - params[i]->getValue()) > 1e-7f) params[i]->setValueNotifyingHost (n);
    }
}
bool PresetManager::isModified() const
{
    const auto s = snapshot();
    for (size_t i = 0; i < s.size(); ++i) if (std::abs (paramTable()[i].toNorm (s[i]) - paramTable()[i].toNorm (reference[i])) > 1e-4f) return true;
    return false;
}
void PresetManager::load (const Preset& p)
{
    auto b = defaultParams();
    for (auto& [i, v] : p.values) b[(size_t) i] = v;
    // Session-wide settings are not part of a sound: loading a preset never retunes or re-routes the set-up.
    const auto now = snapshot();
    for (int i : { (int) P::masterTune, (int) P::mpeOn, (int) P::mpeRange, (int) P::clockSource, (int) P::clockBpm })
        if (p.factory) b[(size_t) i] = now[(size_t) i];
    apply (b); reference = snapshot(); currentKey = p.key(); currentTitle = p.name;
    slots[(size_t) activeSlot] = reference; slotKeys[(size_t) activeSlot] = currentKey; slotTitles[(size_t) activeSlot] = currentTitle;
    touchRecent (currentKey); sendChangeMessage();
}
void PresetManager::touchRecent (const String& k) { recent.removeString (k); recent.insert (0, k); while (recent.size() > 30) recent.remove (30); saveIndex(); }
void PresetManager::step (int d)
{
    auto l = find (context); if (l.isEmpty()) return;
    int i = l.indexOf (current());
    i = i < 0 ? 0 : (i + d + l.size()) % l.size();
    load (*l[i]);
}

// --------------------------------------------------------------- saving ------
Preset PresetManager::capture() const
{
    Preset p; const auto s = snapshot(); p.author = juce::SystemStats::getFullUserName();
    for (size_t i = 0; i < s.size(); ++i) p.values.emplace_back ((int) i, s[i]);       // user presets always store the complete state
    return p;
}
Result PresetManager::writeUser (Preset& p, bool overwrite)
{
    const auto safe = File::createLegalFileName (p.name).trim();
    if (safe.isEmpty()) return Result::fail ("Please enter a name");
    const auto dir = p.folder.isEmpty() ? root : root.getChildFile (p.folder);
    if (dir != root && ! dir.isAChildOf (root)) return Result::fail ("Invalid folder");
    if (auto r = dir.createDirectory(); r.failed()) return r;
    p.file = dir.getChildFile (safe + ".mpx");
    if (p.file.existsAsFile() && ! overwrite) return Result::fail ("A preset named \"" + p.name + "\" already exists here");
    if (! p.file.replaceWithText (juce::JSON::toString (toJson (p)))) return Result::fail ("Could not write " + p.file.getFullPathName());   // atomic replace
    return Result::ok();
}
Result PresetManager::save()
{
    const auto* c = current();
    if (c == nullptr || c->factory) return Result::fail ("Factory presets are protected - use Save As");
    Preset p = capture(); p.name = c->name; p.category = c->category; p.folder = c->folder; p.tags = c->tags; p.family = c->family;
    auto r = writeUser (p, true); if (r.wasOk()) { reference = snapshot(); rescan(); }
    return r;
}
Result PresetManager::saveAs (String name, String category, String folder, juce::StringArray tags, bool overwrite)
{
    Preset p = capture(); p.name = name.trim(); p.category = category.isEmpty() ? "User" : category; p.folder = folder; p.tags = tags;
    auto r = writeUser (p, overwrite);
    if (r.wasOk()) { rescan(); currentKey = p.key(); currentTitle = p.name; reference = snapshot(); touchRecent (currentKey); sendChangeMessage(); }
    return r;
}
static Result locked() { return Result::fail ("Factory presets are protected"); }
Result PresetManager::rename (const Preset& src, const String& newName)
{
    if (src.factory) return locked();
    Preset p = src; p.name = newName.trim(); const auto oldFile = src.file; const auto oldKey = src.key(); const bool fav = isFavorite (src), cur = oldKey == currentKey;
    if (p.name == src.name) return Result::ok();
    auto r = writeUser (p, false); if (r.failed()) return r;
    oldFile.deleteFile();
    if (fav) { favorites.removeString (oldKey); favorites.add (p.key()); }
    if (cur) { currentKey = p.key(); currentTitle = p.name; }
    recent.removeString (oldKey); saveIndex(); rescan(); return Result::ok();
}
Result PresetManager::remove (const Preset& p)
{
    if (p.factory) return locked();
    const auto key = p.key();
    if (! p.file.moveToTrash() && ! p.file.deleteFile()) return Result::fail ("Could not delete the file");
    favorites.removeString (key); recent.removeString (key); if (currentKey == key) currentKey.clear();
    saveIndex(); rescan(); return Result::ok();
}
Result PresetManager::duplicate (const Preset& src)
{
    Preset p = src; p.factory = false; p.author = juce::SystemStats::getFullUserName();
    std::vector<std::pair<int, float>> full; auto b = defaultParams(); for (auto& [i, v] : src.values) b[(size_t) i] = v;
    for (size_t i = 0; i < b.size(); ++i) full.emplace_back ((int) i, b[i]);
    p.values = full;
    for (int n = 1; n < 1000; ++n) { p.name = src.name + " " + String (n + 1); auto r = writeUser (p, false); if (r.wasOk()) { rescan(); return r; } if (! p.file.existsAsFile()) return r; }
    return Result::fail ("Too many copies");
}
Result PresetManager::setCategory (const Preset& src, const String& c) { if (src.factory) return locked(); Preset p = src; p.category = c; auto r = writeUser (p, true); rescan(); return r; }
Result PresetManager::createFolder (const String& n)
{
    const auto f = root.getChildFile (File::createLegalFileName (n.trim())); if (n.trim().isEmpty() || ! f.isAChildOf (root)) return Result::fail ("Invalid folder name");
    auto r = f.createDirectory(); sendChangeMessage(); return r;
}
Result PresetManager::importFile (const File& f)
{
    const var j = juce::JSON::parse (f); String e; int n = 0;
    auto add = [&] (const var& x, const String& folder)
    {
        Preset p; if (! fromJson (x, p, e)) return;
        p.folder = folder; const auto base = p.name;
        for (int k = 2; k < 1000; ++k) { if (writeUser (p, false).wasOk()) { ++n; return; } if (! p.file.existsAsFile()) { e = "Could not write"; return; } p.name = base + " " + String (k); }
    };
    if (auto* a = j.getProperty ("presets", {}).getArray()) { const auto dir = File::createLegalFileName (j.getProperty ("name", f.getFileNameWithoutExtension()).toString()); for (auto& x : *a) add (x, dir); }
    else add (j, {});
    rescan();
    return n > 0 ? Result::ok() : Result::fail (e.isEmpty() ? "No presets found in this file" : e);
}
Result PresetManager::exportPreset (const Preset& p, const File& f) const { return f.replaceWithText (juce::JSON::toString (toJson (p))) ? Result::ok() : Result::fail ("Could not write the file"); }
Result PresetManager::exportBank (const juce::Array<const Preset*>& l, const String& name, const File& f) const
{
    auto* o = new juce::DynamicObject(); var v (o); juce::Array<var> a; for (auto* p : l) a.add (toJson (*p));
    o->setProperty ("format", "mpx-bank"); o->setProperty ("version", kVersion); o->setProperty ("name", name); o->setProperty ("presets", a);
    return f.replaceWithText (juce::JSON::toString (v)) ? Result::ok() : Result::fail ("Could not write the file");
}
void PresetManager::toggleFavorite (const Preset& p) { const auto k = p.key(); if (favorites.contains (k)) favorites.removeString (k); else favorites.add (k); saveIndex(); sendChangeMessage(); }

// ------------------------------------------------------------ A/B + state ----
void PresetManager::selectSlot (int s)
{
    s = juce::jlimit (0, 1, s); if (s == activeSlot) return;
    const auto a = (size_t) activeSlot, b = (size_t) s;
    slots[a] = snapshot(); slotKeys[a] = currentKey; slotTitles[a] = currentTitle; activeSlot = s;
    apply (slots[b]); currentKey = slotKeys[b]; currentTitle = slotTitles[b]; sendChangeMessage();
}
void PresetManager::copySlotToOther() { const auto o = (size_t) (1 - activeSlot); slots[o] = snapshot(); slotKeys[o] = currentKey; slotTitles[o] = currentTitle; sendChangeMessage(); }

var PresetManager::getState() const
{
    auto* o = new juce::DynamicObject(); var v (o);
    auto block = [] (const ParamBlock& b) { Preset p; for (size_t i = 0; i < b.size(); ++i) p.values.emplace_back ((int) i, b[i]); return toJson (p).getProperty ("params", {}); };
    o->setProperty ("version", kVersion); o->setProperty ("params", block (snapshot())); o->setProperty ("other", block (slots[(size_t) (1 - activeSlot)]));
    o->setProperty ("slot", activeSlot); o->setProperty ("key", currentKey); o->setProperty ("title", currentTitle);
    o->setProperty ("otherKey", slotKeys[(size_t) (1 - activeSlot)]); o->setProperty ("otherTitle", slotTitles[(size_t) (1 - activeSlot)]);
    return v;
}
void PresetManager::setState (const var& v)
{
    auto read = [&] (const char* k, ParamBlock& out) { auto* w = new juce::DynamicObject(); var x (w); w->setProperty ("version", v.getProperty ("version", kVersion)); w->setProperty ("params", v.getProperty (k, {}));
        Preset p; String e; if (! fromJson (x, p, e)) return false; out = defaultParams(); for (auto& [i, y] : p.values) out[(size_t) i] = y; return true; };
    ParamBlock a, b; if (! read ("params", a)) return;
    activeSlot = juce::jlimit (0, 1, (int) v.getProperty ("slot", 0)); const auto o = (size_t) (1 - activeSlot);
    slots[o] = read ("other", b) ? b : a; slotKeys[o] = v.getProperty ("otherKey", ""); slotTitles[o] = v.getProperty ("otherTitle", "Init");
    apply (a); currentKey = v.getProperty ("key", ""); currentTitle = v.getProperty ("title", "Init"); slots[(size_t) activeSlot] = reference = a;
    if (const auto* c = current()) { auto r = defaultParams(); for (auto& [i, y] : c->values) r[(size_t) i] = y; for (int i : { (int) P::masterTune, (int) P::mpeOn, (int) P::mpeRange, (int) P::clockSource, (int) P::clockBpm }) if (c->factory) r[(size_t) i] = a[(size_t) i]; reference = r; }
    sendChangeMessage();
}
}
