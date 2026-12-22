#include "ParamLayout.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace mpx
{
static const std::vector<std::pair<std::string, float>> kDivs = {
    { "4 bars", 16.f }, { "2 bars", 8.f }, { "1/1", 4.f }, { "1/2.", 3.f }, { "1/2", 2.f }, { "1/4.", 1.5f }, { "1/4", 1.f },
    { "1/4T", 2.f / 3.f }, { "1/8.", .75f }, { "1/8", .5f }, { "1/8T", 1.f / 3.f }, { "1/16.", .375f }, { "1/16", .25f },
    { "1/16T", 1.f / 6.f }, { "1/32", .125f }, { "1/32T", 1.f / 12.f } };

const std::vector<std::string>& divisionNames()
{
    static const std::vector<std::string> n = [] { std::vector<std::string> v; for (auto& d : kDivs) v.push_back (d.first); return v; }();
    return n;
}
float divisionBeats (int i) { return kDivs[(size_t) std::clamp (i, 0, (int) kDivs.size() - 1)].second; }

float ParamDef::clamp (float v) const
{
    if (! std::isfinite (v)) v = def;
    v = std::clamp (v, min, max);
    return isInt || isBool || ! choices.empty() ? std::round (v) : v;
}
float ParamDef::toNorm (float v) const
{
    v = std::clamp (v, min, max);
    if (max <= min) return 0;
    switch (skew)
    {
        case Skew::Log:  return std::log (v / min) / std::log (max / min);
        case Skew::Pow3: return std::cbrt ((v - min) / (max - min));
        default:         return (v - min) / (max - min);
    }
}
float ParamDef::fromNorm (float n) const
{
    n = std::clamp (n, 0.f, 1.f);
    float v;
    switch (skew)
    {
        case Skew::Log:  v = min * std::pow (max / min, n); break;
        case Skew::Pow3: v = min + (max - min) * n * n * n; break;
        default:         v = min + (max - min) * n;
    }
    return clamp (v);
}

namespace
{
using SV = std::vector<std::string>;
struct Builder
{
    std::vector<ParamDef> t { (size_t) P::kCount };
    void f (int i, std::string id, std::string name, float lo, float hi, float def, std::string unit = "", Skew s = Skew::Lin)
    { auto& p = t[(size_t) i]; p.id = std::move (id); p.name = std::move (name); p.min = lo; p.max = hi; p.def = def; p.unit = std::move (unit); p.skew = s; }
    void n (int i, std::string id, std::string name, int lo, int hi, int def, std::string unit = "")
    { f (i, std::move (id), std::move (name), (float) lo, (float) hi, (float) def, std::move (unit)); t[(size_t) i].isInt = true; }
    void b (int i, std::string id, std::string name, bool def)
    { f (i, std::move (id), std::move (name), 0, 1, def ? 1.f : 0.f); t[(size_t) i].isBool = true; }
    void c (int i, std::string id, std::string name, SV ch, int def)
    { f (i, std::move (id), std::move (name), 0, (float) ch.size() - 1, (float) def); t[(size_t) i].choices = std::move (ch); }
    void pct (int i, std::string id, std::string name, float def) { f (i, std::move (id), std::move (name), 0, 1, def, "%"); }
    void bip (int i, std::string id, std::string name, float def) { f (i, std::move (id), std::move (name), -1, 1, def, "%"); }
};

std::vector<ParamDef> build()
{
    Builder B;
    const SV divs = divisionNames();
    const SV dirs { "Forward", "Reverse", "Ping-Pong", "Random" };

    B.f (P::masterVolume, "master_volume", "Master Volume", -60, 6, -6, "dB");
    B.f (P::masterTune, "master_tune", "Master Tune", -50, 50, 0, "ct");
    B.n (P::transpose, "transpose", "Transpose", -12, 12, 0, "st");
    B.n (P::octaveShift, "octave_shift", "Octave Shift", -2, 2, 0, "oct");
    B.n (P::bendRange, "bend_range", "Pitch Bend Range", 0, 24, 2, "st");
    B.bip (P::velCurve, "vel_curve", "Velocity Curve", 0);
    B.b (P::splitOn, "split_on", "Keyboard Split", false);
    B.n (P::splitNote, "split_note", "Split Point", 24, 96, 60, "note");
    B.b (P::mpeOn, "mpe_on", "MPE", false);
    B.n (P::mpeRange, "mpe_range", "MPE Bend Range", 1, 96, 48, "st");
    B.c (P::clockSource, "clock_source", "Clock Source", { "Host", "MIDI Clock", "Internal" }, 0);
    B.f (P::clockBpm, "clock_bpm", "Internal Tempo", 30, 300, 120, "bpm");
    B.n (P::ccNumber, "mod_cc", "Matrix CC Number", 1, 119, 2);

    B.pct (P::noiseLevel, "noise_level", "Noise Level", 0);
    B.c (P::pwmSource, "pwm_source", "PWM Source", { "Env 2", "LFO 1", "LFO 2", "LFO 3", "Global LFO" }, 2);
    B.bip (P::detune, "detune", "Detune", 0);

    B.b (P::fxOn, "sx_on", "Sync/X-Mod On", false);
    B.c (P::fxMode, "sx_mode", "Sync/X-Mod Mode", { "Sync", "S & X", "X-Mod" }, 0);
    B.c (P::fxDouble, "sx_link", "Sync/X-Mod Link", { "Single", "Double" }, 0);
    B.pct (P::xmodAmount, "sx_xmod", "X-Mod Intensity", 0.3f);
    B.pct (P::freqModAmount, "sx_freqmod", "Freq Mod Intensity", 0);
    B.c (P::freqModSource, "sx_source", "Freq Mod Source", { "Env 2", "LFO 1" }, 0);

    B.f (P::fltACutoff, "flta_cutoff", "Filter A Cutoff", 16, 20000, 4000, "Hz", Skew::Log);
    B.pct (P::fltARes, "flta_res", "Filter A Resonance", 0.1f);
    B.bip (P::fltAEnv, "flta_env", "Filter A Env Amount", 0.2f);
    B.f (P::fltAKey, "flta_key", "Filter A Key Track", 0, 1.5f, 0.5f, "%");
    B.pct (P::fltADrive, "flta_drive", "Filter A Drive", 0.15f);
    B.pct (P::fltASat, "flta_sat", "Filter A Saturation", 0);
    B.c (P::fltBMode, "fltb_mode", "Filter B Mode", { "LP 12", "LP 24", "HP 12", "HP 24", "BP 12", "BP 24", "Notch", "State Var" }, 2);
    B.pct (P::fltBMorph, "fltb_morph", "Filter B State Morph", 0);
    B.f (P::fltBCutoff, "fltb_cutoff", "Filter B Cutoff", 16, 20000, 20, "Hz", Skew::Log);
    B.pct (P::fltBRes, "fltb_res", "Filter B Resonance", 0);
    B.bip (P::fltBEnv, "fltb_env", "Filter B Env Amount", 0);
    B.f (P::fltBKey, "fltb_key", "Filter B Key Track", 0, 1.5f, 0, "%");
    B.pct (P::fltBDrive, "fltb_drive", "Filter B Drive", 0);
    B.pct (P::fltBSat, "fltb_sat", "Filter B Saturation", 0);
    B.c (P::fltRouting, "flt_routing", "Filter Routing", { "Serial", "Parallel", "Split" }, 0);
    B.pct (P::fltBlend, "flt_blend", "Filter A/B Blend", 0);

    B.c (P::voiceEngine, "voice_engine", "Engine", { "Classic", "Expanded" }, 1);
    B.c (P::voiceMode, "voice_mode", "Voice Mode", { "Classic Mono", "Classic Poly", "Unison/Share", "Poly 8", "Unison", "Duo", "Chord", "Stack" }, 3);
    B.c (P::priority, "voice_priority", "Note Priority", { "Last", "First", "Low", "High" }, 0);
    B.c (P::trigMode, "voice_trigger", "Trigger", { "Single", "Multiple" }, 1);
    B.b (P::autoDamp, "voice_autodamp", "Auto Damp", true);
    B.b (P::hold, "voice_hold", "Hold", false);
    B.f (P::glideTime, "glide_time", "Portamento", 0, 5, 0, "s", Skew::Pow3);
    B.c (P::glideMode, "glide_mode", "Portamento Mode", { "Always", "Legato" }, 0);
    B.c (P::stealMode, "voice_steal", "Voice Stealing", { "Oldest", "Quietest", "Lowest", "Highest" }, 0);
    B.n (P::uniVoices, "uni_voices", "Unison Voices", 1, 8, 4);
    B.pct (P::uniDetune, "uni_detune", "Unison Detune", 0.25f);
    B.pct (P::uniSpread, "uni_spread", "Unison Spread", 0.6f);
    B.pct (P::stereoDist, "stereo_dist", "Stereo Distribution", 0.2f);
    B.n (P::stackSize, "stack_size", "Stack Layers", 2, 4, 2);
    B.n (P::chordSize, "chord_size", "Chord Notes", 1, 4, 3);
    B.n (P::chord2, "chord_note2", "Chord Interval 2", -24, 24, 4, "st");
    B.n (P::chord3, "chord_note3", "Chord Interval 3", -24, 24, 7, "st");
    B.n (P::chord4, "chord_note4", "Chord Interval 4", -24, 24, 12, "st");

    B.c (P::chProfile, "char_profile", "Character Profile", { "Clean", "Vintage", "Aged" }, 1);
    B.pct (P::chAmount, "char_amount", "Vintage Amount", 0.5f);
    B.pct (P::chDrift, "char_drift", "VCO Drift", 0.4f);
    B.pct (P::chSpread, "char_spread", "VCO Spread", 0.35f);
    B.pct (P::chTolerance, "char_tolerance", "Component Tolerance", 0.4f);
    B.pct (P::chFilterAge, "char_filter", "Filter Aging", 0.3f);
    B.pct (P::chNoise, "char_noise", "Analog Noise", 0.1f);
    B.pct (P::chVoiceVar, "char_voice", "Voice Variation", 0.35f);
    B.pct (P::chInstability, "char_instability", "Oscillator Instability", 0.2f);
    B.n (P::chSeed, "char_seed", "Unit Serial", 1, 999, 81);

    B.b (P::moOn, "motion_on", "Motion On", false);
    B.f (P::moLength, "motion_length", "Motion Length", 0.05f, 30, 2, "s", Skew::Pow3);
    B.b (P::moSync, "motion_sync", "Motion Sync", false);
    B.c (P::moDivision, "motion_division", "Motion Division", divs, 2);
    B.b (P::moLoop, "motion_loop", "Motion Loop", true);
    B.c (P::moShape, "motion_shape", "Motion Interpolation", { "Smooth", "Linear", "Step" }, 0);

    B.b (P::arpOn, "arp_on", "Arpeggiator", false);
    B.b (P::arpLatch, "arp_latch", "Arp Latch", false);
    B.c (P::arpPattern, "arp_pattern", "Arp Pattern", { "Up", "Down", "Up/Down", "Random", "Played", "Chord" }, 0);
    B.n (P::arpOctaves, "arp_octaves", "Arp Octaves", 1, 4, 1);
    B.f (P::arpRate, "arp_rate", "Arp Rate", 0.1f, 30, 8, "Hz", Skew::Log);
    B.b (P::arpSync, "arp_sync", "Arp Sync", true);
    B.c (P::arpDivision, "arp_division", "Arp Division", divs, 12);
    B.f (P::arpGate, "arp_gate", "Arp Gate", 0.05f, 1, 0.5f, "%");
    B.f (P::arpSwing, "arp_swing", "Arp Swing", 0, 0.75f, 0, "%");
    B.pct (P::arpAccent, "arp_accent", "Arp Accent", 0.4f);
    B.pct (P::arpVelocity, "arp_velocity", "Arp Fixed Velocity (0 = played)", 0);
    B.n (P::arpLength, "arp_length", "Arp Length", 1, 16, 16);
    B.c (P::arpDirection, "arp_direction", "Arp Step Direction", dirs, 0);
    B.c (P::arpPriority, "arp_priority", "Arp Note Priority", { "All", "Lowest 4", "Highest 4", "Last 4" }, 0);
    B.b (P::arpOscSeq, "arp_oscseq", "Oscillator Sequence", false);
    B.b (P::arpMidiOut, "arp_midiout", "Arp MIDI Out", false);

    B.b (P::seqOn, "seq_on", "Sequencer", false);
    B.c (P::seqPolicy, "seq_policy", "Seq/Arp Policy", { "Seq transposes Arp", "Arp wins", "Seq wins" }, 0);
    B.n (P::seqLength, "seq_length", "Seq Length", 1, 16, 16);
    B.c (P::seqDirection, "seq_direction", "Seq Direction", dirs, 0);
    B.f (P::seqRate, "seq_rate", "Seq Rate", 0.1f, 30, 8, "Hz", Skew::Log);
    B.b (P::seqSync, "seq_sync", "Seq Sync", true);
    B.c (P::seqDivision, "seq_division", "Seq Division", divs, 12);
    B.f (P::seqSwing, "seq_swing", "Seq Swing", 0, 0.75f, 0, "%");
    B.pct (P::seqRandom, "seq_random", "Seq Randomize", 0);
    B.pct (P::seqVariation, "seq_variation", "Seq Variation", 0);
    B.b (P::seqMidiOut, "seq_midiout", "Seq MIDI Out", false);

    // C chorus, V drive, D delay, R reverb. Append only.
    const SV orders { "V-C-D-R", "C-V-D-R", "V-D-C-R", "V-C-R-D", "C-D-V-R", "D-V-C-R", "D-C-R-V", "R-D-C-V" };
    B.c (P::fxOrder, "fx_order", "Effect Order", orders, 0);

    auto io = [&] (int mix, const std::string& id, const std::string& nm, float def)
    {
        B.pct (mix, id + "_mix", nm + " Mix", def);
        B.f (mix + 1, id + "_in", nm + " Input", -24, 12, 0, "dB");
        B.f (mix + 2, id + "_out", nm + " Output", -24, 12, 0, "dB");
    };
    B.b (P::choOn, "cho_on", "Chorus", false);
    B.c (P::choMode, "cho_mode", "Chorus Mode", { "Classic", "Ensemble", "Dimension" }, 0);
    B.f (P::choRate, "cho_rate", "Chorus Rate", 0.05f, 8, 0.6f, "Hz", Skew::Log);
    B.pct (P::choDepth, "cho_depth", "Chorus Depth", 0.5f);
    io (P::choMix, "cho", "Chorus", 0.5f);
    B.b (P::drvOn, "drv_on", "Drive", false);
    B.c (P::drvMode, "drv_mode", "Drive Mode", { "Tube", "Transistor", "Soft Clip", "Hard Clip" }, 0);
    B.pct (P::drvAmount, "drv_amount", "Drive Amount", 0.3f);
    B.pct (P::drvTone, "drv_tone", "Drive Tone", 0.7f);
    io (P::drvMix, "drv", "Drive", 1.f);
    B.b (P::dlyOn, "dly_on", "Delay", false);
    B.c (P::dlyMode, "dly_mode", "Delay Mode", { "Analog", "Digital", "Tape", "Ping-Pong" }, 0);
    B.f (P::dlyTime, "dly_time", "Delay Time", 0.01f, 2, 0.35f, "s", Skew::Pow3);
    B.b (P::dlySync, "dly_sync", "Delay Sync", true);
    B.c (P::dlyDivision, "dly_division", "Delay Division", divs, 8);
    B.f (P::dlyFeedback, "dly_feedback", "Delay Feedback", 0, 0.95f, 0.4f, "%");
    B.pct (P::dlyTone, "dly_tone", "Delay Tone", 0.6f);
    io (P::dlyMix, "dly", "Delay", 0.25f);
    B.b (P::revOn, "rev_on", "Reverb", false);
    B.c (P::revMode, "rev_mode", "Reverb Mode", { "Room", "Plate", "Hall", "Shimmer" }, 1);
    B.pct (P::revSize, "rev_size", "Reverb Size", 0.5f);
    B.pct (P::revDamp, "rev_damp", "Reverb Damping", 0.4f);
    B.f (P::revPre, "rev_predelay", "Reverb Pre-Delay", 0, 0.2f, 0.01f, "s");
    io (P::revMix, "rev", "Reverb", 0.22f);
    B.b (P::mstOn, "mst_on", "Master FX", true);
    B.f (P::mstWidth, "mst_width", "Stereo Width", 0, 2, 1, "%");
    B.b (P::mstCompOn, "mst_comp_on", "Compressor", false);
    B.f (P::mstCompThresh, "mst_comp_thresh", "Comp Threshold", -40, 0, -14, "dB");
    B.f (P::mstCompRatio, "mst_comp_ratio", "Comp Ratio", 1, 20, 3, ":1", Skew::Log);
    B.b (P::mstLimitOn, "mst_limit_on", "Limiter", true);
    B.f (P::mstCeiling, "mst_ceiling", "Limiter Ceiling", -12, 0, -0.5f, "dB");
    io (P::mstMix, "mst", "Master FX", 1.f);

    for (int i = 0; i < kNumOsc; ++i)
    {
        const auto id = "osc" + std::to_string (i + 1) + "_", nm = "Osc " + std::to_string (i + 1) + " ";
        auto p = [&] (int f) { return P::osc (i, f); };
        B.b (p (Osc::on), id + "on", nm + "Enable", true);
        B.c (p (Osc::wave), id + "wave", nm + "Wave", { "Saw", "Square", "Triangle", "Pulse", "Morph" }, 0);
        B.pct (p (Osc::morph), id + "morph", nm + "Morph", 0.5f);
        B.c (p (Osc::octave), id + "octave", nm + "Octave", { "16'", "8'", "4'", "2'" }, 1);
        B.n (p (Osc::semi), id + "semi", nm + "Semitone", -12, 12, 0, "st");
        B.f (p (Osc::tune), id + "tune", nm + "Tune", -50, 50, 0, "ct");
        B.pct (p (Osc::level), id + "level", nm + "Level", i == 0 ? 0.8f : i == 1 ? 0.8f : 0.f);
        B.bip (p (Osc::pan), id + "pan", nm + "Pan", 0);
        B.b (p (Osc::mute), id + "mute", nm + "Mute", false);
        B.b (p (Osc::solo), id + "solo", nm + "Solo", false);
        B.c (p (Osc::route), id + "route", nm + "Route", { "A+B", "A", "B" }, 0);
        B.f (p (Osc::pw), id + "pw", nm + "Pulse Width", 0.02f, 0.98f, 0.5f, "%");
        B.pct (p (Osc::pwm), id + "pwm", nm + "PWM", 0);
        B.b (p (Osc::phaseReset), id + "phase_reset", nm + "Phase Reset", false);
        B.pct (p (Osc::phase), id + "phase", nm + "Start Phase", 0);
        B.pct (p (Osc::drift), id + "drift", nm + "Drift Amount", 0.5f);
    }
    for (int i = 0; i < kNumMatrixSlots; ++i)
    {
        const auto id = "omx" + std::to_string (i + 1) + "_", nm = "Matrix " + std::to_string (i + 1) + " ";
        B.n (P::omat (i, OMat::src), id + "src", nm + "Source Osc", 1, 4, 1);
        B.n (P::omat (i, OMat::dst), id + "dst", nm + "Target Osc", 1, 4, 2);
        B.c (P::omat (i, OMat::type), id + "type", nm + "Type", { "Off", "Sync", "Ring", "X-Mod", "FM" }, 0);
        B.pct (P::omat (i, OMat::amount), id + "amount", nm + "Amount", 0.5f);
    }
    const char* envN[] = { "Amp", "Filter", "Pitch", "Mod" };
    for (int i = 0; i < kNumEnv; ++i)
    {
        const auto id = "env" + std::to_string (i + 1) + "_", nm = std::string (envN[i]) + " Env ";
        auto p = [&] (int f) { return P::env (i, f); };
        B.f (p (Env::attack), id + "attack", nm + "Attack", 0.001f, 10, 0.003f, "s", Skew::Pow3);
        B.f (p (Env::decay), id + "decay", nm + "Decay", 0.001f, 20, i == 0 ? 0.5f : 0.4f, "s", Skew::Pow3);
        B.pct (p (Env::sustain), id + "sustain", nm + "Sustain", i == 0 ? 0.8f : i == 1 ? 0.3f : 0.f);
        B.f (p (Env::release), id + "release", nm + "Release", 0.001f, 20, i == 0 ? 0.15f : 0.25f, "s", Skew::Pow3);
        if (i == 2) B.f (p (Env::amount), id + "amount", nm + "Amount", -48, 48, 0, "st");
        else        B.pct (p (Env::amount), id + "amount", nm + "Amount", 1);
        B.pct (p (Env::vel), id + "vel", nm + "Velocity", i == 0 ? 0.4f : 0.2f);
        B.c (p (Env::retrig), id + "retrig", nm + "Retrigger", { "Always", "Legato", "From Zero" }, 0);
        B.c (p (Env::loop), id + "loop", nm + "Mode", { "Normal", "One Shot", "Loop" }, 0);
        B.b (p (Env::sync), id + "sync", nm + "Tempo Sync", false);
    }
    for (int i = 0; i < kNumLfo; ++i)
    {
        const auto id = i == 3 ? std::string ("glfo_") : "lfo" + std::to_string (i + 1) + "_";
        const auto nm = i == 3 ? std::string ("Global LFO ") : "LFO " + std::to_string (i + 1) + " ";
        auto p = [&] (int f) { return P::lfo (i, f); };
        const float rates[] = { 5.5f, 0.6f, 2.f, 0.2f };
        B.c (p (Lfo::wave), id + "wave", nm + "Wave", { "Sine", "Triangle", "Square", "Saw Up", "Saw Down", "Random", "S & H", "Smooth", "User" }, i == 1 ? 1 : 0);
        B.f (p (Lfo::rate), id + "rate", nm + "Rate", 0.02f, 40, rates[i], "Hz", Skew::Log);
        B.pct (p (Lfo::depth), id + "depth", nm + "Depth", 1);
        B.f (p (Lfo::fade), id + "fade", nm + "Fade In", 0, 10, 0, "s", Skew::Pow3);
        B.f (p (Lfo::delay), id + "delay", nm + "Delay", 0, 10, 0, "s", Skew::Pow3);
        B.pct (p (Lfo::phase), id + "phase", nm + "Phase", 0);
        B.b (p (Lfo::retrig), id + "retrig", nm + "Retrigger", i == 0);
        B.b (p (Lfo::sync), id + "sync", nm + "Sync", false);
        B.c (p (Lfo::division), id + "division", nm + "Division", divs, 6);
        B.b (p (Lfo::unipolar), id + "unipolar", nm + "Unipolar", false);
    }
    for (int i = 0; i < kNumSteps; ++i)
        B.bip (P::lfoUser (i), "lfouser_" + std::to_string (i + 1), "User Wave " + std::to_string (i + 1),
               std::sin (6.2831853f * ((float) i + 0.5f) / 16.f));

    const SV srcN { "-", "LFO 1", "LFO 2", "LFO 3", "Global LFO", "Env 1 Amp", "Env 2 Filter", "Env 3 Pitch", "Env 4 Mod", "Velocity",
                    "Aftertouch", "Poly Aftertouch", "MPE Slide", "Mod Wheel", "Pitch Bend", "Expression", "Key Position", "Random",
                    "Note Random", "MIDI CC", "Seq Mod" };
    const SV dstN { "-", "Pitch", "Osc 1 Pitch", "Osc 2 Pitch", "Osc 3 Pitch", "Osc 4 Pitch", "Slave Pitch", "Fine Tune",
                    "Osc Level", "Osc 1 Level", "Osc 2 Level", "Osc 3 Level", "Osc 4 Level", "Pulse Width", "X-Mod Amount", "FM Amount",
                    "Ring Amount", "Sync Amount", "Cutoff A", "Cutoff B", "Cutoff A+B", "Resonance A", "Resonance B", "Filter Drive", "Blend",
                    "Pan", "Stereo Width", "Amp", "Noise", "LFO 1 Rate", "LFO 2 Rate", "Chorus Mix", "Drive Amount", "Delay Mix",
                    "Delay Feedback", "Reverb Mix" };
    for (int i = 0; i < kNumModSlots; ++i)
    {
        const auto id = "mod" + std::to_string (i + 1) + "_", nm = "Mod " + std::to_string (i + 1) + " ";
        // Slot 1 defaults to the original instrument's MG1-through-wheel vibrato.
        B.c (P::mod (i, Mod::source), id + "source", nm + "Source", srcN, i == 0 ? (int) MSrc::Lfo1 : 0);
        B.c (P::mod (i, Mod::via), id + "via", nm + "Via", srcN, i == 0 ? (int) MSrc::ModWheel : 0);
        B.c (P::mod (i, Mod::dest), id + "dest", nm + "Destination", dstN, i == 0 ? (int) MDst::Pitch : 0);
        B.bip (P::mod (i, Mod::amount), id + "amount", nm + "Amount", i == 0 ? 0.12f : 0);
        B.c (P::mod (i, Mod::polarity), id + "polarity", nm + "Polarity", { "Source", "Unipolar", "Bipolar", "Inverted" }, 0);
        B.c (P::mod (i, Mod::curve), id + "curve", nm + "Curve", { "Linear", "Exponential", "Logarithmic", "S-Curve" }, 0);
        B.f (P::mod (i, Mod::smooth), id + "smooth", nm + "Smoothing", 0, 1, 0, "s", Skew::Pow3);
    }
    const char* laneId[] = { "pitch", "pwm", "level", "cutoff", "res", "xmod", "stereo" };
    const char* laneNm[] = { "Pitch", "PWM", "Osc Level", "Cutoff", "Resonance", "X-Mod", "Stereo" };
    for (int l = 0; l < kNumMotionLanes; ++l)
    {
        B.bip (P::moAmt (l), std::string ("motion_") + laneId[l] + "_amount", std::string ("Motion ") + laneNm[l] + " Amount", 0);
        for (int p = 0; p < kNumMotionPoints; ++p)
            B.bip (P::moPt (l, p), std::string ("motion_") + laneId[l] + "_" + std::to_string (p + 1),
                   std::string ("Motion ") + laneNm[l] + " " + std::to_string (p + 1), 0);
    }
    for (int s = 0; s < kNumSteps; ++s)
    {
        const auto n = std::to_string (s + 1);
        const auto id = "arps" + n + "_", nm = "Arp Step " + n + " ";
        B.b (P::arpS (s, ArpS::on), id + "on", nm + "On", true);
        B.b (P::arpS (s, ArpS::accent), id + "accent", nm + "Accent", s % 4 == 0);
        B.n (P::arpS (s, ArpS::oscMask), id + "oscs", nm + "Osc Mask", 1, 15, s % 4 == 3 ? 15 : (1 << (s % 4)));
        B.n (P::arpS (s, ArpS::ratchet), id + "ratchet", nm + "Ratchet", 1, 4, 1);
        const auto sid = "seqs" + n + "_", snm = "Seq Step " + n + " ";
        B.b (P::seqS (s, SeqS::on), sid + "on", snm + "On", true);
        B.n (P::seqS (s, SeqS::pitch), sid + "pitch", snm + "Pitch", -24, 24, 0, "st");
        B.f (P::seqS (s, SeqS::gate), sid + "gate", snm + "Gate", 0.05f, 1, 0.5f, "%");
        B.pct (P::seqS (s, SeqS::vel), sid + "vel", snm + "Velocity", 0.8f);
        B.n (P::seqS (s, SeqS::ratchet), sid + "ratchet", snm + "Ratchet", 1, 4, 1);
        B.pct (P::seqS (s, SeqS::prob), sid + "prob", snm + "Probability", 1);
        B.b (P::seqS (s, SeqS::slide), sid + "slide", snm + "Slide", false);
        B.bip (P::seqS (s, SeqS::mod), sid + "mod", snm + "Mod", 0);
    }
    return std::move (B.t);
}
}

const std::vector<ParamDef>& paramTable() { static const auto t = build(); return t; }

int paramIndex (const std::string& id)
{
    static const auto m = []
    {
        std::unordered_map<std::string, int> r;
        for (size_t i = 0; i < paramTable().size(); ++i) r[paramTable()[i].id] = (int) i;
        return r;
    }();
    auto it = m.find (id);
    return it == m.end() ? -1 : it->second;
}
ParamBlock defaultParams()
{
    ParamBlock b {}; auto& t = paramTable();
    for (size_t i = 0; i < t.size(); ++i) b[i] = t[i].def;
    return b;
}
}
