// Processor, preset manager and GUI tests. Console program - no plug-in binary involved.
//   mpx_integration_tests [folder]   also writes PNG snapshots of the interface
#include "../Source/GUI/PluginEditor.h"
#include <BinaryData.h>
#include <iostream>
#include <map>
#include <set>
#include <thread>

static int fails = 0, count = 0;
static void check (bool ok, const juce::String& what, const juce::String& info = {}) { ++count; fails += ! ok; std::cout << (ok ? "  [ ok ] " : "  [FAIL] ") << what << (info.isEmpty() ? "" : "  - ") << info << std::endl; }
using namespace mpx;

static float render (MonoPolyXProcessor& p, int blocks, std::function<void (int, juce::MidiBuffer&)> f = {}, std::vector<float>* out = nullptr)
{
    juce::AudioBuffer<float> a (2, 480); float pk = 0;
    for (int i = 0; i < blocks; ++i) { juce::MidiBuffer m; if (f) f (i, m); a.clear(); p.processBlock (a, m); pk = juce::jmax (pk, a.getMagnitude (0, 480)); if (out) out->insert (out->end(), a.getReadPointer (0), a.getReadPointer (0) + 480); }
    return pk;
}
static void set (MonoPolyXProcessor& p, const char* id, float v) { auto* q = p.state.getParameter (id); q->setValueNotifyingHost (q->convertTo0to1 (v)); }
static float get (MonoPolyXProcessor& p, const char* id) { return p.state.getRawParameterValue (id)->load(); }

static bool near (const ParamBlock& a, const ParamBlock& b) { for (size_t i = 0; i < a.size(); ++i) if (std::abs (paramTable()[i].toNorm (a[i]) - paramTable()[i].toNorm (b[i])) > 1e-5f) return false; return true; }

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    const auto tmp = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("mpx_test_" + juce::String (juce::Random::getSystemRandom().nextInt (1 << 30))); tmp.createDirectory();
    std::cout << "\nProcessor\n";
    auto proc = std::make_unique<MonoPolyXProcessor>(); auto& p = *proc; p.setPlayConfigDetails (0, 2, 48000, 480); p.prepareToPlay (48000, 480);
    check (p.getParameters().size() == P::kCount, "all parameters are exposed to the host", juce::String (p.getParameters().size()));
    { bool ok = true; for (auto& d : paramTable()) { auto* q = p.state.getParameter (d.id); for (float n : { 0.f, .37f, .5f, 1.f }) { const float v = d.fromNorm (n); q->setValueNotifyingHost (q->convertTo0to1 (v)); const float r = p.state.getRawParameterValue (d.id)->load(); if (std::abs (d.toNorm (r) - d.toNorm (v)) > 1e-3f) { ok = false; std::cout << d.id << " " << v << " -> " << r << "\n"; } const float back = textToValue (d, valueToText (d, v)); if (d.unit != "%" && ! d.choices.empty() && back != v) ok = false; } q->setValueNotifyingHost (q->convertTo0to1 (d.def)); } check (ok, "every parameter round-trips through the host interface"); }
    { const float pk = render (p, 60, [] (int i, juce::MidiBuffer& m) { if (i == 0) m.addEvent (juce::MidiMessage::noteOn (1, 60, 0.8f), 0); if (i == 40) m.addEvent (juce::MidiMessage::noteOff (1, 60), 10); }); check (pk > 0.01f && pk < 1.f, "note produces sound", juce::String (pk, 3)); }
    { set (p, "arp_on", 1); set (p, "arp_midiout", 1); int on = 0; juce::AudioBuffer<float> a (2, 480); for (int i = 0; i < 100; ++i) { juce::MidiBuffer m; if (i == 0) m.addEvent (juce::MidiMessage::noteOn (1, 60, 0.8f), 0); p.processBlock (a, m); for (auto e : m) on += e.getMessage().isNoteOn(); } check (on == 8, "arpeggiator MIDI output (1 s at 120 bpm, 1/16)", juce::String (on)); set (p, "arp_on", 0); set (p, "arp_midiout", 0); p.reset(); render (p, 2); }
    { p.learn (P::fltACutoff); render (p, 1, [] (int, juce::MidiBuffer& m) { m.addEvent (juce::MidiMessage::controllerEvent (1, 21, 127), 0); }); juce::MessageManager::getInstance()->runDispatchLoopUntil (80); check (p.ccFor (P::fltACutoff) == 21 && get (p, "flta_cutoff") > 19000, "MIDI learn"); p.forget (P::fltACutoff); set (p, "flta_cutoff", 4000); }

    std::cout << "\nPresets\n";
    PresetManager pm (p.state, tmp);
    { std::map<juce::String, int> c; std::set<juce::String> names; for (int i = 0; i < pm.numFactory(); ++i) { ++c[pm.all()[i]->category]; names.insert (pm.all()[i]->name); }
      check (pm.numFactory() == 300 && names.size() == 300, "exactly 300 uniquely named factory presets"); const std::map<juce::String, int> want { { "Classic Mono/Poly", 50 }, { "Vintage Bass", 40 }, { "Vintage Leads", 40 }, { "Classic Poly", 35 }, { "Sync & Cross Mod", 35 }, { "Brass & Strings", 25 }, { "Pads", 25 }, { "Arpeggios", 20 }, { "Experimental", 30 } }; check (c == want, "category distribution as specified"); }
    { bool ok = true; juce::String bad; for (int i = 0; i < 300; ++i) { const auto& pr = *pm.all()[i]; pm.load (pr); auto want = defaultParams(); for (auto& [k, v] : pr.values) want[(size_t) k] = v; const auto s = pm.snapshot(); for (size_t k = 0; k < s.size(); ++k) if (std::abs (paramTable()[k].toNorm (s[k]) - paramTable()[k].toNorm (want[k])) > 1e-3f) { ok = false; bad = pr.name + ": " + paramTable()[k].id; } if (pm.isModified()) ok = false; } check (ok, "all 300 presets recall exactly", bad); }
    { pm.load (*pm.all()[7]); const auto before = juce::String::fromUTF8 (BinaryData::FactoryBank_json, BinaryData::FactoryBank_jsonSize).hashCode64(); auto* f = pm.current(); check (pm.save().failed() && pm.rename (*f, "x").failed() && pm.remove (*f).failed() && pm.setCategory (*f, "x").failed() && pm.numFactory() == 300 && before == juce::String::fromUTF8 (BinaryData::FactoryBank_json, BinaryData::FactoryBank_jsonSize).hashCode64(), "factory bank refuses save, rename, delete and re-categorise"); }
    { set (p, "flta_cutoff", 1234.5f); set (p, "seqs3_pitch", -7); set (p, "motion_cutoff_4", 0.25f); check (pm.isModified(), "edit marks the preset as modified"); const auto a = pm.snapshot(); check (pm.saveAs ("My Sound", "Pads", "Gig/Set 1", { "warm", "test" }).wasOk(), "save as into a sub folder"); pm.load (*pm.all()[20]); pm.rescan(); PresetManager::Filter f; f.search = "my sound warm"; auto r = pm.find (f); check (r.size() == 1, "search by name + tag"); if (r.size()) pm.load (*r[0]); const auto b = pm.snapshot(); bool same = true; for (size_t i = 0; i < a.size(); ++i) same &= std::abs (paramTable()[i].toNorm (a[i]) - paramTable()[i].toNorm (b[i])) < 1e-5f; check (same, "user preset stores the complete state");
      check (pm.saveAs ("My Sound", "Pads", "Gig/Set 1", {}).failed(), "save as never overwrites silently"); check (pm.saveAs ("Escape", "", "../../outside", {}).failed(), "folder names cannot leave the bank"); auto* c = pm.current(); check (pm.duplicate (*c).wasOk() && pm.folders().contains ("Gig"), "duplicate"); pm.toggleFavorite (*pm.current()); check (pm.rename (*pm.current(), "Renamed").wasOk() && pm.isFavorite (*pm.current()) && pm.currentName() == "Renamed", "rename keeps the favourite");
      const auto fp = tmp.getChildFile ("one.mpx.out"), fb = tmp.getChildFile ("bank.mpxbank"); PresetManager::Filter u; u.bank = PresetManager::Filter::User; const int n0 = pm.find (u).size(); check (pm.exportPreset (*pm.current(), fp).wasOk() && pm.importFile (fp).wasOk() && pm.find (u).size() == n0 + 1, "export + import a preset"); juce::Array<const Preset*> some; for (int i = 0; i < 12; ++i) some.add (pm.all()[i]); check (pm.exportBank (some, "Dozen", fb).wasOk() && pm.importFile (fb).wasOk() && pm.find (u).size() == n0 + 13 && pm.folders().contains ("Dozen"), "export + import a bank"); PresetManager pm2 (p.state, tmp); PresetManager::Filter fv; fv.bank = PresetManager::Filter::Favorites; check (pm2.find (fv).size() == 1, "favourites survive a restart"); PresetManager::Filter rc; rc.bank = PresetManager::Filter::Recent; check (pm2.find (rc).size() > 2, "recently used"); }
    { tmp.getChildFile ("broken.mpx").replaceWithText ("{ not json"); auto* o = new juce::DynamicObject(); juce::var v (o); auto* q = new juce::DynamicObject(); q->setProperty ("flta_cutoff", 1e9); q->setProperty ("future_parameter", 3); o->setProperty ("name", "From the future"); o->setProperty ("version", 7); o->setProperty ("params", juce::var (q)); tmp.getChildFile ("future.mpx").replaceWithText (juce::JSON::toString (v)); pm.rescan(); PresetManager::Filter f; f.search = "future"; f.bank = PresetManager::Filter::User; auto r = pm.find (f); check (r.size() == 1, "damaged files are skipped, newer versions load"); if (r.size()) { pm.load (*r[0]); check (get (p, "flta_cutoff") == 20000.f && std::abs (get (p, "env1_decay") - 0.5f) < 1e-4f, "out-of-range values are clamped, missing ones use defaults"); } }
    { pm.load (*pm.all()[3]); const auto a = pm.snapshot(); pm.copySlotToOther(); pm.selectSlot (1); pm.load (*pm.all()[90]); const auto b = pm.snapshot(); pm.selectSlot (0); const bool x = near (pm.snapshot(), a) && pm.currentName() == pm.all()[3]->name; pm.selectSlot (1); check (x && near (pm.snapshot(), b) && ! near (a, b), "A/B comparison keeps two independent sounds"); pm.selectSlot (0); }

    std::cout << "\nState\n";
    { p.presets.load (*p.presets.all()[140]); set (p, "flta_res", 0.77f); p.learn (P::fltARes); render (p, 1, [] (int, juce::MidiBuffer& m) { m.addEvent (juce::MidiMessage::controllerEvent (1, 30, 98), 0); }); juce::MessageManager::getInstance()->runDispatchLoopUntil (60); juce::MemoryBlock mb; p.getStateInformation (mb); MonoPolyXProcessor q; q.setPlayConfigDetails (0, 2, 48000, 480); q.prepareToPlay (48000, 480); q.setStateInformation (mb.getData(), (int) mb.getSize());
      const auto a = p.presets.snapshot(), b = q.presets.snapshot(); double e = 0; for (size_t i = 0; i < a.size(); ++i) e = std::max (e, (double) std::abs (paramTable()[i].toNorm (a[i]) - paramTable()[i].toNorm (b[i]))); check (e < 1e-5 && q.presets.currentName() == p.presets.currentName() && q.ccFor (P::fltARes) == 30, "session state restores sound, preset name and MIDI map", juce::String ((int) mb.getSize() / 1024) + " kB"); q.setStateInformation ("garbage", 7); check (q.presets.snapshot() == b, "damaged session data is ignored");
      MonoPolyXProcessor r; r.setPlayConfigDetails (0, 2, 48000, 480); r.prepareToPlay (48000, 480); r.setStateInformation (mb.getData(), (int) mb.getSize()); q.prepareToPlay (48000, 480); std::vector<float> x, y; auto nt = [] (int i, juce::MidiBuffer& m) { if (i == 0) m.addEvent (juce::MidiMessage::noteOn (1, 48, 0.8f), 0); }; render (q, 50, nt, &x); render (r, 50, nt, &y); check (x == y, "two instances with the same state render identical audio"); }
    { std::atomic<bool> stop { false }; bool fin = true; std::thread t ([&] { juce::AudioBuffer<float> a (2, 128); int i = 0; while (! stop) { juce::MidiBuffer m; if (i++ % 40 == 0) { m.addEvent (juce::MidiMessage::allNotesOff (1), 0); m.addEvent (juce::MidiMessage::noteOn (1, 40 + i % 30, 0.7f), 1); } a.clear(); p.processBlock (a, m); fin &= std::isfinite (a.getMagnitude (0, 128)); } }); for (int i = 0; i < 300; ++i) p.presets.load (*p.presets.all()[i]); stop = true; t.join(); check (fin, "browsing all 300 presets while audio is running"); }

    std::cout << "\nInterface\n";
    {
        p.presets.load (*p.presets.all()[0]); p.keyboard.reset(); p.editorSize = { 1200, 800 }; std::unique_ptr<MonoPolyXEditor> ed (dynamic_cast<MonoPolyXEditor*> (p.createEditor()));
        const auto dir = argc > 1 ? juce::File (argv[1]) : tmp; dir.createDirectory();
        render (p, 30, [] (int i, juce::MidiBuffer& m) { if (i == 0) m.addEvent (juce::MidiMessage::noteOn (1, 48, 0.8f), 0); }); for (int i = 0; i < 40; ++i) { render (p, 1); ed->tick(); }
        auto snap = [&] (const juce::String& n, float scale) { auto im = ed->createComponentSnapshot (ed->getLocalBounds(), true, scale); auto f = dir.getChildFile (n + ".png"); f.deleteFile(); if (auto o = f.createOutputStream()) juce::PNGImageFormat().writeImageToStream (im, *o); return im; };
        const char* pages[] = { "arp", "seq", "fx", "mod", "motion", "vco", "setup" }; for (int i = 0; i < 7; ++i) { ed->showPage (i); for (int k = 0; k < 3; ++k) ed->tick(); snap (juce::String ("page_") + pages[i], 1.5f); }
        // every control must stay inside its parent and must not overlap a visible sibling
        int over = 0, outside = 0, seen = 0; std::set<int> bound; std::function<void (juce::Component&)> walk = [&] (juce::Component& c) { for (auto* a : c.getChildren()) { if (dynamic_cast<gui::StepLane*> (a) && ! c.getLocalBounds().contains (a->getBounds())) { ++outside; std::cout << "    step lane outside its page\n"; } if (auto* k = dynamic_cast<gui::ParamControl*> (a)) { ++seen; bound.insert (k->parameterIndex()); if (! c.getLocalBounds().contains (a->getBounds())) { ++outside; std::cout << "    outside: " << a->getTitle() << " " << a->getBounds().toString() << " in " << c.getLocalBounds().toString() << "\n"; } for (auto* b : c.getChildren()) if (b != a && b->isVisible() && b > a && dynamic_cast<gui::ParamControl*> (b) && a->getBounds().reduced (1).intersects (b->getBounds().reduced (1))) { ++over; std::cout << "    overlap: " << a->getTitle() << " / " << b->getTitle() << "\n"; } } walk (*a); } };
        for (int i = 0; i < 7; ++i) { ed->showPage (i); walk (*ed); }
        check (over == 0 && outside == 0, "layout: nothing overlaps or leaves its section", juce::String (seen) + " controls checked"); ed->showBrowser (true); snap ("browser", 1.5f); ed->showBrowser (false); ed->setSize (600, 400); ed->showPage (0); auto s = snap ("zoom50", 2.f); check (s.getWidth() == 1200, "zoom 50 %"); ed->setSize (1800, 1200); check (ed->getWidth() == 1800, "zoom 150 %");
    }
    tmp.deleteRecursively(); std::cout << "\n" << count << " checks, " << fails << " failed\n"; proc.reset(); return fails ? 1 : 0;
}
