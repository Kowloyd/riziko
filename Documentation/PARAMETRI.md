# Parametri

Ukupno 681. Tabela je napravljena iz `Source/Parameters/ParamTable.cpp`. ID se posle objave ne menja.

| ID | Naziv | Opseg | Podrazumevano |
|---|---|---|---|
| `master_volume` | Master Volume | -60 .. 6 dB | -6 |
| `master_tune` | Master Tune | -50 .. 50 ct | 0 |
| `transpose` | Transpose | -12 .. 12 st | 0 |
| `octave_shift` | Octave Shift | -2 .. 2 oct | 0 |
| `bend_range` | Pitch Bend Range | 0 .. 24 st | 2 |
| `vel_curve` | Velocity Curve | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `split_on` | Keyboard Split | 0 .. 1 | 0 |
| `split_note` | Split Point | 24 .. 96 note | 60 |
| `mpe_on` | MPE | 0 .. 1 | 0 |
| `mpe_range` | MPE Bend Range | 1 .. 96 st | 48 |
| `clock_source` | Clock Source | Host / MIDI Clock / Internal | Host |
| `clock_bpm` | Internal Tempo | 30 .. 300 bpm | 120 |
| `mod_cc` | Matrix CC Number | 1 .. 119 | 2 |
| `noise_level` | Noise Level | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `pwm_source` | PWM Source | Env 2 / LFO 1 / LFO 2 / LFO 3 / Global LFO | LFO 2 |
| `detune` | Detune | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `sx_on` | Sync/X-Mod On | 0 .. 1 | 0 |
| `sx_mode` | Sync/X-Mod Mode | Sync / S & X / X-Mod | Sync |
| `sx_link` | Sync/X-Mod Link | Single / Double | Single |
| `sx_xmod` | X-Mod Intensity | 0 .. 1 (0-1 = 0-100 %) | 0.3 |
| `sx_freqmod` | Freq Mod Intensity | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `sx_source` | Freq Mod Source | Env 2 / LFO 1 | Env 2 |
| `flta_cutoff` | Filter A Cutoff | 16 .. 20000 Hz | 4000 |
| `flta_res` | Filter A Resonance | 0 .. 1 (0-1 = 0-100 %) | 0.1 |
| `flta_env` | Filter A Env Amount | -1 .. 1 (0-1 = 0-100 %) | 0.2 |
| `flta_key` | Filter A Key Track | 0 .. 1.5 % | 0.5 |
| `flta_drive` | Filter A Drive | 0 .. 1 (0-1 = 0-100 %) | 0.15 |
| `flta_sat` | Filter A Saturation | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `fltb_mode` | Filter B Mode | LP 12 / LP 24 / HP 12 / HP 24 / BP 12 / BP 24 / Notch / State Var | HP 12 |
| `fltb_morph` | Filter B State Morph | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `fltb_cutoff` | Filter B Cutoff | 16 .. 20000 Hz | 20 |
| `fltb_res` | Filter B Resonance | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `fltb_env` | Filter B Env Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `fltb_key` | Filter B Key Track | 0 .. 1.5 % | 0 |
| `fltb_drive` | Filter B Drive | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `fltb_sat` | Filter B Saturation | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `flt_routing` | Filter Routing | Serial / Parallel / Split | Serial |
| `flt_blend` | Filter A/B Blend | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `voice_engine` | Engine | Classic / Expanded | Expanded |
| `voice_mode` | Voice Mode | Classic Mono / Classic Poly / Unison/Share / Poly 8 / Unison / Duo / Chord / Stack | Poly 8 |
| `voice_priority` | Note Priority | Last / First / Low / High | Last |
| `voice_trigger` | Trigger | Single / Multiple | Multiple |
| `voice_autodamp` | Auto Damp | 0 .. 1 | 1 |
| `voice_hold` | Hold | 0 .. 1 | 0 |
| `glide_time` | Portamento | 0 .. 5 s | 0 |
| `glide_mode` | Portamento Mode | Always / Legato | Always |
| `voice_steal` | Voice Stealing | Oldest / Quietest / Lowest / Highest | Oldest |
| `uni_voices` | Unison Voices | 1 .. 8 | 4 |
| `uni_detune` | Unison Detune | 0 .. 1 (0-1 = 0-100 %) | 0.25 |
| `uni_spread` | Unison Spread | 0 .. 1 (0-1 = 0-100 %) | 0.6 |
| `stereo_dist` | Stereo Distribution | 0 .. 1 (0-1 = 0-100 %) | 0.2 |
| `stack_size` | Stack Layers | 2 .. 4 | 2 |
| `chord_size` | Chord Notes | 1 .. 4 | 3 |
| `chord_note2` | Chord Interval 2 | -24 .. 24 st | 4 |
| `chord_note3` | Chord Interval 3 | -24 .. 24 st | 7 |
| `chord_note4` | Chord Interval 4 | -24 .. 24 st | 12 |
| `char_profile` | Character Profile | Clean / Vintage / Aged | Vintage |
| `char_amount` | Vintage Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `char_drift` | VCO Drift | 0 .. 1 (0-1 = 0-100 %) | 0.4 |
| `char_spread` | VCO Spread | 0 .. 1 (0-1 = 0-100 %) | 0.35 |
| `char_tolerance` | Component Tolerance | 0 .. 1 (0-1 = 0-100 %) | 0.4 |
| `char_filter` | Filter Aging | 0 .. 1 (0-1 = 0-100 %) | 0.3 |
| `char_noise` | Analog Noise | 0 .. 1 (0-1 = 0-100 %) | 0.1 |
| `char_voice` | Voice Variation | 0 .. 1 (0-1 = 0-100 %) | 0.35 |
| `char_instability` | Oscillator Instability | 0 .. 1 (0-1 = 0-100 %) | 0.2 |
| `char_seed` | Unit Serial | 1 .. 999 | 81 |
| `motion_on` | Motion On | 0 .. 1 | 0 |
| `motion_length` | Motion Length | 0.05 .. 30 s | 2 |
| `motion_sync` | Motion Sync | 0 .. 1 | 0 |
| `motion_division` | Motion Division | 4 bars / 2 bars / 1/1 / 1/2. / 1/2 / 1/4. / 1/4 / 1/4T / 1/8. / 1/8 / 1/8T / 1/16. / 1/16 / 1/16T / 1/32 / 1/32T | 1/1 |
| `motion_loop` | Motion Loop | 0 .. 1 | 1 |
| `motion_shape` | Motion Interpolation | Smooth / Linear / Step | Smooth |
| `arp_on` | Arpeggiator | 0 .. 1 | 0 |
| `arp_latch` | Arp Latch | 0 .. 1 | 0 |
| `arp_pattern` | Arp Pattern | Up / Down / Up/Down / Random / Played / Chord | Up |
| `arp_octaves` | Arp Octaves | 1 .. 4 | 1 |
| `arp_rate` | Arp Rate | 0.1 .. 30 Hz | 8 |
| `arp_sync` | Arp Sync | 0 .. 1 | 1 |
| `arp_division` | Arp Division | 4 bars / 2 bars / 1/1 / 1/2. / 1/2 / 1/4. / 1/4 / 1/4T / 1/8. / 1/8 / 1/8T / 1/16. / 1/16 / 1/16T / 1/32 / 1/32T | 1/16 |
| `arp_gate` | Arp Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `arp_swing` | Arp Swing | 0 .. 0.75 % | 0 |
| `arp_accent` | Arp Accent | 0 .. 1 (0-1 = 0-100 %) | 0.4 |
| `arp_velocity` | Arp Fixed Velocity (0 = played) | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `arp_length` | Arp Length | 1 .. 16 | 16 |
| `arp_direction` | Arp Step Direction | Forward / Reverse / Ping-Pong / Random | Forward |
| `arp_priority` | Arp Note Priority | All / Lowest 4 / Highest 4 / Last 4 | All |
| `arp_oscseq` | Oscillator Sequence | 0 .. 1 | 0 |
| `arp_midiout` | Arp MIDI Out | 0 .. 1 | 0 |
| `seq_on` | Sequencer | 0 .. 1 | 0 |
| `seq_policy` | Seq/Arp Policy | Seq transposes Arp / Arp wins / Seq wins | Seq transposes Arp |
| `seq_length` | Seq Length | 1 .. 16 | 16 |
| `seq_direction` | Seq Direction | Forward / Reverse / Ping-Pong / Random | Forward |
| `seq_rate` | Seq Rate | 0.1 .. 30 Hz | 8 |
| `seq_sync` | Seq Sync | 0 .. 1 | 1 |
| `seq_division` | Seq Division | 4 bars / 2 bars / 1/1 / 1/2. / 1/2 / 1/4. / 1/4 / 1/4T / 1/8. / 1/8 / 1/8T / 1/16. / 1/16 / 1/16T / 1/32 / 1/32T | 1/16 |
| `seq_swing` | Seq Swing | 0 .. 0.75 % | 0 |
| `seq_random` | Seq Randomize | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `seq_variation` | Seq Variation | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `seq_midiout` | Seq MIDI Out | 0 .. 1 | 0 |
| `fx_order` | Effect Order | V-C-D-R / C-V-D-R / V-D-C-R / V-C-R-D / C-D-V-R / D-V-C-R / D-C-R-V / R-D-C-V | V-C-D-R |
| `cho_on` | Chorus | 0 .. 1 | 0 |
| `cho_mode` | Chorus Mode | Classic / Ensemble / Dimension | Classic |
| `cho_rate` | Chorus Rate | 0.05 .. 8 Hz | 0.6 |
| `cho_depth` | Chorus Depth | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `cho_mix` | Chorus Mix | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `cho_in` | Chorus Input | -24 .. 12 dB | 0 |
| `cho_out` | Chorus Output | -24 .. 12 dB | 0 |
| `drv_on` | Drive | 0 .. 1 | 0 |
| `drv_mode` | Drive Mode | Tube / Transistor / Soft Clip / Hard Clip | Tube |
| `drv_amount` | Drive Amount | 0 .. 1 (0-1 = 0-100 %) | 0.3 |
| `drv_tone` | Drive Tone | 0 .. 1 (0-1 = 0-100 %) | 0.7 |
| `drv_mix` | Drive Mix | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `drv_in` | Drive Input | -24 .. 12 dB | 0 |
| `drv_out` | Drive Output | -24 .. 12 dB | 0 |
| `dly_on` | Delay | 0 .. 1 | 0 |
| `dly_mode` | Delay Mode | Analog / Digital / Tape / Ping-Pong | Analog |
| `dly_time` | Delay Time | 0.01 .. 2 s | 0.35 |
| `dly_sync` | Delay Sync | 0 .. 1 | 1 |
| `dly_division` | Delay Division | 4 bars / 2 bars / 1/1 / 1/2. / 1/2 / 1/4. / 1/4 / 1/4T / 1/8. / 1/8 / 1/8T / 1/16. / 1/16 / 1/16T / 1/32 / 1/32T | 1/8. |
| `dly_feedback` | Delay Feedback | 0 .. 0.95 % | 0.4 |
| `dly_tone` | Delay Tone | 0 .. 1 (0-1 = 0-100 %) | 0.6 |
| `dly_mix` | Delay Mix | 0 .. 1 (0-1 = 0-100 %) | 0.25 |
| `dly_in` | Delay Input | -24 .. 12 dB | 0 |
| `dly_out` | Delay Output | -24 .. 12 dB | 0 |
| `rev_on` | Reverb | 0 .. 1 | 0 |
| `rev_mode` | Reverb Mode | Room / Plate / Hall / Shimmer | Plate |
| `rev_size` | Reverb Size | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `rev_damp` | Reverb Damping | 0 .. 1 (0-1 = 0-100 %) | 0.4 |
| `rev_predelay` | Reverb Pre-Delay | 0 .. 0.2 s | 0.01 |
| `rev_mix` | Reverb Mix | 0 .. 1 (0-1 = 0-100 %) | 0.22 |
| `rev_in` | Reverb Input | -24 .. 12 dB | 0 |
| `rev_out` | Reverb Output | -24 .. 12 dB | 0 |
| `mst_on` | Master FX | 0 .. 1 | 1 |
| `mst_width` | Stereo Width | 0 .. 2 % | 1 |
| `mst_comp_on` | Compressor | 0 .. 1 | 0 |
| `mst_comp_thresh` | Comp Threshold | -40 .. 0 dB | -14 |
| `mst_comp_ratio` | Comp Ratio | 1 .. 20 :1 | 3 |
| `mst_limit_on` | Limiter | 0 .. 1 | 1 |
| `mst_ceiling` | Limiter Ceiling | -12 .. 0 dB | -0.5 |
| `mst_mix` | Master FX Mix | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `mst_in` | Master FX Input | -24 .. 12 dB | 0 |
| `mst_out` | Master FX Output | -24 .. 12 dB | 0 |
| `osc1_on` | Osc 1 Enable | 0 .. 1 | 1 |
| `osc1_wave` | Osc 1 Wave | Saw / Square / Triangle / Pulse / Morph | Saw |
| `osc1_morph` | Osc 1 Morph | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `osc1_octave` | Osc 1 Octave | 16' / 8' / 4' / 2' | 8' |
| `osc1_semi` | Osc 1 Semitone | -12 .. 12 st | 0 |
| `osc1_tune` | Osc 1 Tune | -50 .. 50 ct | 0 |
| `osc1_level` | Osc 1 Level | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `osc1_pan` | Osc 1 Pan | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `osc1_mute` | Osc 1 Mute | 0 .. 1 | 0 |
| `osc1_solo` | Osc 1 Solo | 0 .. 1 | 0 |
| `osc1_route` | Osc 1 Route | A+B / A / B | A+B |
| `osc1_pw` | Osc 1 Pulse Width | 0.02 .. 0.98 % | 0.5 |
| `osc1_pwm` | Osc 1 PWM | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc1_phase_reset` | Osc 1 Phase Reset | 0 .. 1 | 0 |
| `osc1_phase` | Osc 1 Start Phase | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc1_drift` | Osc 1 Drift Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `osc2_on` | Osc 2 Enable | 0 .. 1 | 1 |
| `osc2_wave` | Osc 2 Wave | Saw / Square / Triangle / Pulse / Morph | Saw |
| `osc2_morph` | Osc 2 Morph | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `osc2_octave` | Osc 2 Octave | 16' / 8' / 4' / 2' | 8' |
| `osc2_semi` | Osc 2 Semitone | -12 .. 12 st | 0 |
| `osc2_tune` | Osc 2 Tune | -50 .. 50 ct | 0 |
| `osc2_level` | Osc 2 Level | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `osc2_pan` | Osc 2 Pan | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `osc2_mute` | Osc 2 Mute | 0 .. 1 | 0 |
| `osc2_solo` | Osc 2 Solo | 0 .. 1 | 0 |
| `osc2_route` | Osc 2 Route | A+B / A / B | A+B |
| `osc2_pw` | Osc 2 Pulse Width | 0.02 .. 0.98 % | 0.5 |
| `osc2_pwm` | Osc 2 PWM | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc2_phase_reset` | Osc 2 Phase Reset | 0 .. 1 | 0 |
| `osc2_phase` | Osc 2 Start Phase | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc2_drift` | Osc 2 Drift Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `osc3_on` | Osc 3 Enable | 0 .. 1 | 1 |
| `osc3_wave` | Osc 3 Wave | Saw / Square / Triangle / Pulse / Morph | Saw |
| `osc3_morph` | Osc 3 Morph | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `osc3_octave` | Osc 3 Octave | 16' / 8' / 4' / 2' | 8' |
| `osc3_semi` | Osc 3 Semitone | -12 .. 12 st | 0 |
| `osc3_tune` | Osc 3 Tune | -50 .. 50 ct | 0 |
| `osc3_level` | Osc 3 Level | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc3_pan` | Osc 3 Pan | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `osc3_mute` | Osc 3 Mute | 0 .. 1 | 0 |
| `osc3_solo` | Osc 3 Solo | 0 .. 1 | 0 |
| `osc3_route` | Osc 3 Route | A+B / A / B | A+B |
| `osc3_pw` | Osc 3 Pulse Width | 0.02 .. 0.98 % | 0.5 |
| `osc3_pwm` | Osc 3 PWM | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc3_phase_reset` | Osc 3 Phase Reset | 0 .. 1 | 0 |
| `osc3_phase` | Osc 3 Start Phase | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc3_drift` | Osc 3 Drift Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `osc4_on` | Osc 4 Enable | 0 .. 1 | 1 |
| `osc4_wave` | Osc 4 Wave | Saw / Square / Triangle / Pulse / Morph | Saw |
| `osc4_morph` | Osc 4 Morph | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `osc4_octave` | Osc 4 Octave | 16' / 8' / 4' / 2' | 8' |
| `osc4_semi` | Osc 4 Semitone | -12 .. 12 st | 0 |
| `osc4_tune` | Osc 4 Tune | -50 .. 50 ct | 0 |
| `osc4_level` | Osc 4 Level | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc4_pan` | Osc 4 Pan | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `osc4_mute` | Osc 4 Mute | 0 .. 1 | 0 |
| `osc4_solo` | Osc 4 Solo | 0 .. 1 | 0 |
| `osc4_route` | Osc 4 Route | A+B / A / B | A+B |
| `osc4_pw` | Osc 4 Pulse Width | 0.02 .. 0.98 % | 0.5 |
| `osc4_pwm` | Osc 4 PWM | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc4_phase_reset` | Osc 4 Phase Reset | 0 .. 1 | 0 |
| `osc4_phase` | Osc 4 Start Phase | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `osc4_drift` | Osc 4 Drift Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `omx1_src` | Matrix 1 Source Osc | 1 .. 4 | 1 |
| `omx1_dst` | Matrix 1 Target Osc | 1 .. 4 | 2 |
| `omx1_type` | Matrix 1 Type | Off / Sync / Ring / X-Mod / FM | Off |
| `omx1_amount` | Matrix 1 Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `omx2_src` | Matrix 2 Source Osc | 1 .. 4 | 1 |
| `omx2_dst` | Matrix 2 Target Osc | 1 .. 4 | 2 |
| `omx2_type` | Matrix 2 Type | Off / Sync / Ring / X-Mod / FM | Off |
| `omx2_amount` | Matrix 2 Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `omx3_src` | Matrix 3 Source Osc | 1 .. 4 | 1 |
| `omx3_dst` | Matrix 3 Target Osc | 1 .. 4 | 2 |
| `omx3_type` | Matrix 3 Type | Off / Sync / Ring / X-Mod / FM | Off |
| `omx3_amount` | Matrix 3 Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `omx4_src` | Matrix 4 Source Osc | 1 .. 4 | 1 |
| `omx4_dst` | Matrix 4 Target Osc | 1 .. 4 | 2 |
| `omx4_type` | Matrix 4 Type | Off / Sync / Ring / X-Mod / FM | Off |
| `omx4_amount` | Matrix 4 Amount | 0 .. 1 (0-1 = 0-100 %) | 0.5 |
| `env1_attack` | Amp Env Attack | 0.001 .. 10 s | 0.003 |
| `env1_decay` | Amp Env Decay | 0.001 .. 20 s | 0.5 |
| `env1_sustain` | Amp Env Sustain | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `env1_release` | Amp Env Release | 0.001 .. 20 s | 0.15 |
| `env1_amount` | Amp Env Amount | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `env1_vel` | Amp Env Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.4 |
| `env1_retrig` | Amp Env Retrigger | Always / Legato / From Zero | Always |
| `env1_loop` | Amp Env Mode | Normal / One Shot / Loop | Normal |
| `env1_sync` | Amp Env Tempo Sync | 0 .. 1 | 0 |
| `env2_attack` | Filter Env Attack | 0.001 .. 10 s | 0.003 |
| `env2_decay` | Filter Env Decay | 0.001 .. 20 s | 0.4 |
| `env2_sustain` | Filter Env Sustain | 0 .. 1 (0-1 = 0-100 %) | 0.3 |
| `env2_release` | Filter Env Release | 0.001 .. 20 s | 0.25 |
| `env2_amount` | Filter Env Amount | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `env2_vel` | Filter Env Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.2 |
| `env2_retrig` | Filter Env Retrigger | Always / Legato / From Zero | Always |
| `env2_loop` | Filter Env Mode | Normal / One Shot / Loop | Normal |
| `env2_sync` | Filter Env Tempo Sync | 0 .. 1 | 0 |
| `env3_attack` | Pitch Env Attack | 0.001 .. 10 s | 0.003 |
| `env3_decay` | Pitch Env Decay | 0.001 .. 20 s | 0.4 |
| `env3_sustain` | Pitch Env Sustain | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `env3_release` | Pitch Env Release | 0.001 .. 20 s | 0.25 |
| `env3_amount` | Pitch Env Amount | -48 .. 48 st | 0 |
| `env3_vel` | Pitch Env Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.2 |
| `env3_retrig` | Pitch Env Retrigger | Always / Legato / From Zero | Always |
| `env3_loop` | Pitch Env Mode | Normal / One Shot / Loop | Normal |
| `env3_sync` | Pitch Env Tempo Sync | 0 .. 1 | 0 |
| `env4_attack` | Mod Env Attack | 0.001 .. 10 s | 0.003 |
| `env4_decay` | Mod Env Decay | 0.001 .. 20 s | 0.4 |
| `env4_sustain` | Mod Env Sustain | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `env4_release` | Mod Env Release | 0.001 .. 20 s | 0.25 |
| `env4_amount` | Mod Env Amount | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `env4_vel` | Mod Env Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.2 |
| `env4_retrig` | Mod Env Retrigger | Always / Legato / From Zero | Always |
| `env4_loop` | Mod Env Mode | Normal / One Shot / Loop | Normal |
| `env4_sync` | Mod Env Tempo Sync | 0 .. 1 | 0 |
| `lfo1_wave` | LFO 1 Wave | Sine / Triangle / Square / Saw Up / Saw Down / Random / S & H / Smooth / User | Sine |
| `lfo1_rate` | LFO 1 Rate | 0.02 .. 40 Hz | 5.5 |
| `lfo1_depth` | LFO 1 Depth | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `lfo1_fade` | LFO 1 Fade In | 0 .. 10 s | 0 |
| `lfo1_delay` | LFO 1 Delay | 0 .. 10 s | 0 |
| `lfo1_phase` | LFO 1 Phase | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `lfo1_retrig` | LFO 1 Retrigger | 0 .. 1 | 1 |
| `lfo1_sync` | LFO 1 Sync | 0 .. 1 | 0 |
| `lfo1_division` | LFO 1 Division | 4 bars / 2 bars / 1/1 / 1/2. / 1/2 / 1/4. / 1/4 / 1/4T / 1/8. / 1/8 / 1/8T / 1/16. / 1/16 / 1/16T / 1/32 / 1/32T | 1/4 |
| `lfo1_unipolar` | LFO 1 Unipolar | 0 .. 1 | 0 |
| `lfo2_wave` | LFO 2 Wave | Sine / Triangle / Square / Saw Up / Saw Down / Random / S & H / Smooth / User | Triangle |
| `lfo2_rate` | LFO 2 Rate | 0.02 .. 40 Hz | 0.6 |
| `lfo2_depth` | LFO 2 Depth | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `lfo2_fade` | LFO 2 Fade In | 0 .. 10 s | 0 |
| `lfo2_delay` | LFO 2 Delay | 0 .. 10 s | 0 |
| `lfo2_phase` | LFO 2 Phase | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `lfo2_retrig` | LFO 2 Retrigger | 0 .. 1 | 0 |
| `lfo2_sync` | LFO 2 Sync | 0 .. 1 | 0 |
| `lfo2_division` | LFO 2 Division | 4 bars / 2 bars / 1/1 / 1/2. / 1/2 / 1/4. / 1/4 / 1/4T / 1/8. / 1/8 / 1/8T / 1/16. / 1/16 / 1/16T / 1/32 / 1/32T | 1/4 |
| `lfo2_unipolar` | LFO 2 Unipolar | 0 .. 1 | 0 |
| `lfo3_wave` | LFO 3 Wave | Sine / Triangle / Square / Saw Up / Saw Down / Random / S & H / Smooth / User | Sine |
| `lfo3_rate` | LFO 3 Rate | 0.02 .. 40 Hz | 2 |
| `lfo3_depth` | LFO 3 Depth | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `lfo3_fade` | LFO 3 Fade In | 0 .. 10 s | 0 |
| `lfo3_delay` | LFO 3 Delay | 0 .. 10 s | 0 |
| `lfo3_phase` | LFO 3 Phase | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `lfo3_retrig` | LFO 3 Retrigger | 0 .. 1 | 0 |
| `lfo3_sync` | LFO 3 Sync | 0 .. 1 | 0 |
| `lfo3_division` | LFO 3 Division | 4 bars / 2 bars / 1/1 / 1/2. / 1/2 / 1/4. / 1/4 / 1/4T / 1/8. / 1/8 / 1/8T / 1/16. / 1/16 / 1/16T / 1/32 / 1/32T | 1/4 |
| `lfo3_unipolar` | LFO 3 Unipolar | 0 .. 1 | 0 |
| `glfo_wave` | Global LFO Wave | Sine / Triangle / Square / Saw Up / Saw Down / Random / S & H / Smooth / User | Sine |
| `glfo_rate` | Global LFO Rate | 0.02 .. 40 Hz | 0.2 |
| `glfo_depth` | Global LFO Depth | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `glfo_fade` | Global LFO Fade In | 0 .. 10 s | 0 |
| `glfo_delay` | Global LFO Delay | 0 .. 10 s | 0 |
| `glfo_phase` | Global LFO Phase | 0 .. 1 (0-1 = 0-100 %) | 0 |
| `glfo_retrig` | Global LFO Retrigger | 0 .. 1 | 0 |
| `glfo_sync` | Global LFO Sync | 0 .. 1 | 0 |
| `glfo_division` | Global LFO Division | 4 bars / 2 bars / 1/1 / 1/2. / 1/2 / 1/4. / 1/4 / 1/4T / 1/8. / 1/8 / 1/8T / 1/16. / 1/16 / 1/16T / 1/32 / 1/32T | 1/4 |
| `glfo_unipolar` | Global LFO Unipolar | 0 .. 1 | 0 |
| `lfouser_1` | User Wave 1 | -1 .. 1 (0-1 = 0-100 %) | 0.19509 |
| `lfouser_2` | User Wave 2 | -1 .. 1 (0-1 = 0-100 %) | 0.55557 |
| `lfouser_3` | User Wave 3 | -1 .. 1 (0-1 = 0-100 %) | 0.83147 |
| `lfouser_4` | User Wave 4 | -1 .. 1 (0-1 = 0-100 %) | 0.980785 |
| `lfouser_5` | User Wave 5 | -1 .. 1 (0-1 = 0-100 %) | 0.980785 |
| `lfouser_6` | User Wave 6 | -1 .. 1 (0-1 = 0-100 %) | 0.83147 |
| `lfouser_7` | User Wave 7 | -1 .. 1 (0-1 = 0-100 %) | 0.55557 |
| `lfouser_8` | User Wave 8 | -1 .. 1 (0-1 = 0-100 %) | 0.19509 |
| `lfouser_9` | User Wave 9 | -1 .. 1 (0-1 = 0-100 %) | -0.19509 |
| `lfouser_10` | User Wave 10 | -1 .. 1 (0-1 = 0-100 %) | -0.55557 |
| `lfouser_11` | User Wave 11 | -1 .. 1 (0-1 = 0-100 %) | -0.83147 |
| `lfouser_12` | User Wave 12 | -1 .. 1 (0-1 = 0-100 %) | -0.980785 |
| `lfouser_13` | User Wave 13 | -1 .. 1 (0-1 = 0-100 %) | -0.980785 |
| `lfouser_14` | User Wave 14 | -1 .. 1 (0-1 = 0-100 %) | -0.831469 |
| `lfouser_15` | User Wave 15 | -1 .. 1 (0-1 = 0-100 %) | -0.55557 |
| `lfouser_16` | User Wave 16 | -1 .. 1 (0-1 = 0-100 %) | -0.19509 |
| `mod1_source` | Mod 1 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | LFO 1 |
| `mod1_via` | Mod 1 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | Mod Wheel |
| `mod1_dest` | Mod 1 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | Pitch |
| `mod1_amount` | Mod 1 Amount | -1 .. 1 (0-1 = 0-100 %) | 0.12 |
| `mod1_polarity` | Mod 1 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod1_curve` | Mod 1 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod1_smooth` | Mod 1 Smoothing | 0 .. 1 s | 0 |
| `mod2_source` | Mod 2 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod2_via` | Mod 2 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod2_dest` | Mod 2 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod2_amount` | Mod 2 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod2_polarity` | Mod 2 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod2_curve` | Mod 2 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod2_smooth` | Mod 2 Smoothing | 0 .. 1 s | 0 |
| `mod3_source` | Mod 3 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod3_via` | Mod 3 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod3_dest` | Mod 3 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod3_amount` | Mod 3 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod3_polarity` | Mod 3 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod3_curve` | Mod 3 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod3_smooth` | Mod 3 Smoothing | 0 .. 1 s | 0 |
| `mod4_source` | Mod 4 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod4_via` | Mod 4 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod4_dest` | Mod 4 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod4_amount` | Mod 4 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod4_polarity` | Mod 4 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod4_curve` | Mod 4 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod4_smooth` | Mod 4 Smoothing | 0 .. 1 s | 0 |
| `mod5_source` | Mod 5 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod5_via` | Mod 5 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod5_dest` | Mod 5 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod5_amount` | Mod 5 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod5_polarity` | Mod 5 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod5_curve` | Mod 5 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod5_smooth` | Mod 5 Smoothing | 0 .. 1 s | 0 |
| `mod6_source` | Mod 6 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod6_via` | Mod 6 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod6_dest` | Mod 6 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod6_amount` | Mod 6 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod6_polarity` | Mod 6 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod6_curve` | Mod 6 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod6_smooth` | Mod 6 Smoothing | 0 .. 1 s | 0 |
| `mod7_source` | Mod 7 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod7_via` | Mod 7 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod7_dest` | Mod 7 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod7_amount` | Mod 7 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod7_polarity` | Mod 7 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod7_curve` | Mod 7 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod7_smooth` | Mod 7 Smoothing | 0 .. 1 s | 0 |
| `mod8_source` | Mod 8 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod8_via` | Mod 8 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod8_dest` | Mod 8 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod8_amount` | Mod 8 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod8_polarity` | Mod 8 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod8_curve` | Mod 8 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod8_smooth` | Mod 8 Smoothing | 0 .. 1 s | 0 |
| `mod9_source` | Mod 9 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod9_via` | Mod 9 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod9_dest` | Mod 9 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod9_amount` | Mod 9 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod9_polarity` | Mod 9 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod9_curve` | Mod 9 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod9_smooth` | Mod 9 Smoothing | 0 .. 1 s | 0 |
| `mod10_source` | Mod 10 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod10_via` | Mod 10 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod10_dest` | Mod 10 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod10_amount` | Mod 10 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod10_polarity` | Mod 10 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod10_curve` | Mod 10 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod10_smooth` | Mod 10 Smoothing | 0 .. 1 s | 0 |
| `mod11_source` | Mod 11 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod11_via` | Mod 11 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod11_dest` | Mod 11 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod11_amount` | Mod 11 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod11_polarity` | Mod 11 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod11_curve` | Mod 11 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod11_smooth` | Mod 11 Smoothing | 0 .. 1 s | 0 |
| `mod12_source` | Mod 12 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod12_via` | Mod 12 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod12_dest` | Mod 12 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod12_amount` | Mod 12 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod12_polarity` | Mod 12 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod12_curve` | Mod 12 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod12_smooth` | Mod 12 Smoothing | 0 .. 1 s | 0 |
| `mod13_source` | Mod 13 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod13_via` | Mod 13 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod13_dest` | Mod 13 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod13_amount` | Mod 13 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod13_polarity` | Mod 13 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod13_curve` | Mod 13 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod13_smooth` | Mod 13 Smoothing | 0 .. 1 s | 0 |
| `mod14_source` | Mod 14 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod14_via` | Mod 14 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod14_dest` | Mod 14 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod14_amount` | Mod 14 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod14_polarity` | Mod 14 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod14_curve` | Mod 14 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod14_smooth` | Mod 14 Smoothing | 0 .. 1 s | 0 |
| `mod15_source` | Mod 15 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod15_via` | Mod 15 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod15_dest` | Mod 15 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod15_amount` | Mod 15 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod15_polarity` | Mod 15 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod15_curve` | Mod 15 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod15_smooth` | Mod 15 Smoothing | 0 .. 1 s | 0 |
| `mod16_source` | Mod 16 Source | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod16_via` | Mod 16 Via | - / LFO 1 / LFO 2 / LFO 3 / Global LFO / Env 1 Amp / Env 2 Filter / Env 3 Pitch / Env 4 Mod / Velocity / Aftertouch / Poly Aftertouch / MPE Slide / Mod Wheel / Pitch Bend / Expression / Key Position / Random / Note Random / MIDI CC / Seq Mod | - |
| `mod16_dest` | Mod 16 Destination | - / Pitch / Osc 1 Pitch / Osc 2 Pitch / Osc 3 Pitch / Osc 4 Pitch / Slave Pitch / Fine Tune / Osc Level / Osc 1 Level / Osc 2 Level / Osc 3 Level / Osc 4 Level / Pulse Width / X-Mod Amount / FM Amount / Ring Amount / Sync Amount / Cutoff A / Cutoff B / Cutoff A+B / Resonance A / Resonance B / Filter Drive / Blend / Pan / Stereo Width / Amp / Noise / LFO 1 Rate / LFO 2 Rate / Chorus Mix / Drive Amount / Delay Mix / Delay Feedback / Reverb Mix | - |
| `mod16_amount` | Mod 16 Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `mod16_polarity` | Mod 16 Polarity | Source / Unipolar / Bipolar / Inverted | Source |
| `mod16_curve` | Mod 16 Curve | Linear / Exponential / Logarithmic / S-Curve | Linear |
| `mod16_smooth` | Mod 16 Smoothing | 0 .. 1 s | 0 |
| `motion_pitch_amount` | Motion Pitch Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_amount` | Motion PWM Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_amount` | Motion Osc Level Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_amount` | Motion Cutoff Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_amount` | Motion Resonance Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_amount` | Motion X-Mod Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_amount` | Motion Stereo Amount | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pitch_1` | Motion Pitch 1 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pitch_2` | Motion Pitch 2 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pitch_3` | Motion Pitch 3 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pitch_4` | Motion Pitch 4 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pitch_5` | Motion Pitch 5 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pitch_6` | Motion Pitch 6 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pitch_7` | Motion Pitch 7 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pitch_8` | Motion Pitch 8 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_1` | Motion PWM 1 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_2` | Motion PWM 2 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_3` | Motion PWM 3 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_4` | Motion PWM 4 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_5` | Motion PWM 5 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_6` | Motion PWM 6 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_7` | Motion PWM 7 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_pwm_8` | Motion PWM 8 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_1` | Motion Osc Level 1 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_2` | Motion Osc Level 2 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_3` | Motion Osc Level 3 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_4` | Motion Osc Level 4 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_5` | Motion Osc Level 5 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_6` | Motion Osc Level 6 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_7` | Motion Osc Level 7 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_level_8` | Motion Osc Level 8 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_1` | Motion Cutoff 1 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_2` | Motion Cutoff 2 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_3` | Motion Cutoff 3 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_4` | Motion Cutoff 4 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_5` | Motion Cutoff 5 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_6` | Motion Cutoff 6 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_7` | Motion Cutoff 7 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_cutoff_8` | Motion Cutoff 8 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_1` | Motion Resonance 1 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_2` | Motion Resonance 2 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_3` | Motion Resonance 3 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_4` | Motion Resonance 4 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_5` | Motion Resonance 5 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_6` | Motion Resonance 6 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_7` | Motion Resonance 7 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_res_8` | Motion Resonance 8 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_1` | Motion X-Mod 1 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_2` | Motion X-Mod 2 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_3` | Motion X-Mod 3 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_4` | Motion X-Mod 4 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_5` | Motion X-Mod 5 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_6` | Motion X-Mod 6 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_7` | Motion X-Mod 7 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_xmod_8` | Motion X-Mod 8 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_1` | Motion Stereo 1 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_2` | Motion Stereo 2 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_3` | Motion Stereo 3 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_4` | Motion Stereo 4 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_5` | Motion Stereo 5 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_6` | Motion Stereo 6 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_7` | Motion Stereo 7 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `motion_stereo_8` | Motion Stereo 8 | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `arps1_on` | Arp Step 1 On | 0 .. 1 | 1 |
| `arps1_accent` | Arp Step 1 Accent | 0 .. 1 | 1 |
| `arps1_oscs` | Arp Step 1 Osc Mask | 1 .. 15 | 1 |
| `arps1_ratchet` | Arp Step 1 Ratchet | 1 .. 4 | 1 |
| `arps2_on` | Arp Step 2 On | 0 .. 1 | 1 |
| `arps2_accent` | Arp Step 2 Accent | 0 .. 1 | 0 |
| `arps2_oscs` | Arp Step 2 Osc Mask | 1 .. 15 | 2 |
| `arps2_ratchet` | Arp Step 2 Ratchet | 1 .. 4 | 1 |
| `arps3_on` | Arp Step 3 On | 0 .. 1 | 1 |
| `arps3_accent` | Arp Step 3 Accent | 0 .. 1 | 0 |
| `arps3_oscs` | Arp Step 3 Osc Mask | 1 .. 15 | 4 |
| `arps3_ratchet` | Arp Step 3 Ratchet | 1 .. 4 | 1 |
| `arps4_on` | Arp Step 4 On | 0 .. 1 | 1 |
| `arps4_accent` | Arp Step 4 Accent | 0 .. 1 | 0 |
| `arps4_oscs` | Arp Step 4 Osc Mask | 1 .. 15 | 15 |
| `arps4_ratchet` | Arp Step 4 Ratchet | 1 .. 4 | 1 |
| `arps5_on` | Arp Step 5 On | 0 .. 1 | 1 |
| `arps5_accent` | Arp Step 5 Accent | 0 .. 1 | 1 |
| `arps5_oscs` | Arp Step 5 Osc Mask | 1 .. 15 | 1 |
| `arps5_ratchet` | Arp Step 5 Ratchet | 1 .. 4 | 1 |
| `arps6_on` | Arp Step 6 On | 0 .. 1 | 1 |
| `arps6_accent` | Arp Step 6 Accent | 0 .. 1 | 0 |
| `arps6_oscs` | Arp Step 6 Osc Mask | 1 .. 15 | 2 |
| `arps6_ratchet` | Arp Step 6 Ratchet | 1 .. 4 | 1 |
| `arps7_on` | Arp Step 7 On | 0 .. 1 | 1 |
| `arps7_accent` | Arp Step 7 Accent | 0 .. 1 | 0 |
| `arps7_oscs` | Arp Step 7 Osc Mask | 1 .. 15 | 4 |
| `arps7_ratchet` | Arp Step 7 Ratchet | 1 .. 4 | 1 |
| `arps8_on` | Arp Step 8 On | 0 .. 1 | 1 |
| `arps8_accent` | Arp Step 8 Accent | 0 .. 1 | 0 |
| `arps8_oscs` | Arp Step 8 Osc Mask | 1 .. 15 | 15 |
| `arps8_ratchet` | Arp Step 8 Ratchet | 1 .. 4 | 1 |
| `arps9_on` | Arp Step 9 On | 0 .. 1 | 1 |
| `arps9_accent` | Arp Step 9 Accent | 0 .. 1 | 1 |
| `arps9_oscs` | Arp Step 9 Osc Mask | 1 .. 15 | 1 |
| `arps9_ratchet` | Arp Step 9 Ratchet | 1 .. 4 | 1 |
| `arps10_on` | Arp Step 10 On | 0 .. 1 | 1 |
| `arps10_accent` | Arp Step 10 Accent | 0 .. 1 | 0 |
| `arps10_oscs` | Arp Step 10 Osc Mask | 1 .. 15 | 2 |
| `arps10_ratchet` | Arp Step 10 Ratchet | 1 .. 4 | 1 |
| `arps11_on` | Arp Step 11 On | 0 .. 1 | 1 |
| `arps11_accent` | Arp Step 11 Accent | 0 .. 1 | 0 |
| `arps11_oscs` | Arp Step 11 Osc Mask | 1 .. 15 | 4 |
| `arps11_ratchet` | Arp Step 11 Ratchet | 1 .. 4 | 1 |
| `arps12_on` | Arp Step 12 On | 0 .. 1 | 1 |
| `arps12_accent` | Arp Step 12 Accent | 0 .. 1 | 0 |
| `arps12_oscs` | Arp Step 12 Osc Mask | 1 .. 15 | 15 |
| `arps12_ratchet` | Arp Step 12 Ratchet | 1 .. 4 | 1 |
| `arps13_on` | Arp Step 13 On | 0 .. 1 | 1 |
| `arps13_accent` | Arp Step 13 Accent | 0 .. 1 | 1 |
| `arps13_oscs` | Arp Step 13 Osc Mask | 1 .. 15 | 1 |
| `arps13_ratchet` | Arp Step 13 Ratchet | 1 .. 4 | 1 |
| `arps14_on` | Arp Step 14 On | 0 .. 1 | 1 |
| `arps14_accent` | Arp Step 14 Accent | 0 .. 1 | 0 |
| `arps14_oscs` | Arp Step 14 Osc Mask | 1 .. 15 | 2 |
| `arps14_ratchet` | Arp Step 14 Ratchet | 1 .. 4 | 1 |
| `arps15_on` | Arp Step 15 On | 0 .. 1 | 1 |
| `arps15_accent` | Arp Step 15 Accent | 0 .. 1 | 0 |
| `arps15_oscs` | Arp Step 15 Osc Mask | 1 .. 15 | 4 |
| `arps15_ratchet` | Arp Step 15 Ratchet | 1 .. 4 | 1 |
| `arps16_on` | Arp Step 16 On | 0 .. 1 | 1 |
| `arps16_accent` | Arp Step 16 Accent | 0 .. 1 | 0 |
| `arps16_oscs` | Arp Step 16 Osc Mask | 1 .. 15 | 15 |
| `arps16_ratchet` | Arp Step 16 Ratchet | 1 .. 4 | 1 |
| `seqs1_on` | Seq Step 1 On | 0 .. 1 | 1 |
| `seqs1_pitch` | Seq Step 1 Pitch | -24 .. 24 st | 0 |
| `seqs1_gate` | Seq Step 1 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs1_vel` | Seq Step 1 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs1_ratchet` | Seq Step 1 Ratchet | 1 .. 4 | 1 |
| `seqs1_prob` | Seq Step 1 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs1_slide` | Seq Step 1 Slide | 0 .. 1 | 0 |
| `seqs1_mod` | Seq Step 1 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs2_on` | Seq Step 2 On | 0 .. 1 | 1 |
| `seqs2_pitch` | Seq Step 2 Pitch | -24 .. 24 st | 0 |
| `seqs2_gate` | Seq Step 2 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs2_vel` | Seq Step 2 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs2_ratchet` | Seq Step 2 Ratchet | 1 .. 4 | 1 |
| `seqs2_prob` | Seq Step 2 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs2_slide` | Seq Step 2 Slide | 0 .. 1 | 0 |
| `seqs2_mod` | Seq Step 2 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs3_on` | Seq Step 3 On | 0 .. 1 | 1 |
| `seqs3_pitch` | Seq Step 3 Pitch | -24 .. 24 st | 0 |
| `seqs3_gate` | Seq Step 3 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs3_vel` | Seq Step 3 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs3_ratchet` | Seq Step 3 Ratchet | 1 .. 4 | 1 |
| `seqs3_prob` | Seq Step 3 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs3_slide` | Seq Step 3 Slide | 0 .. 1 | 0 |
| `seqs3_mod` | Seq Step 3 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs4_on` | Seq Step 4 On | 0 .. 1 | 1 |
| `seqs4_pitch` | Seq Step 4 Pitch | -24 .. 24 st | 0 |
| `seqs4_gate` | Seq Step 4 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs4_vel` | Seq Step 4 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs4_ratchet` | Seq Step 4 Ratchet | 1 .. 4 | 1 |
| `seqs4_prob` | Seq Step 4 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs4_slide` | Seq Step 4 Slide | 0 .. 1 | 0 |
| `seqs4_mod` | Seq Step 4 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs5_on` | Seq Step 5 On | 0 .. 1 | 1 |
| `seqs5_pitch` | Seq Step 5 Pitch | -24 .. 24 st | 0 |
| `seqs5_gate` | Seq Step 5 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs5_vel` | Seq Step 5 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs5_ratchet` | Seq Step 5 Ratchet | 1 .. 4 | 1 |
| `seqs5_prob` | Seq Step 5 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs5_slide` | Seq Step 5 Slide | 0 .. 1 | 0 |
| `seqs5_mod` | Seq Step 5 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs6_on` | Seq Step 6 On | 0 .. 1 | 1 |
| `seqs6_pitch` | Seq Step 6 Pitch | -24 .. 24 st | 0 |
| `seqs6_gate` | Seq Step 6 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs6_vel` | Seq Step 6 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs6_ratchet` | Seq Step 6 Ratchet | 1 .. 4 | 1 |
| `seqs6_prob` | Seq Step 6 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs6_slide` | Seq Step 6 Slide | 0 .. 1 | 0 |
| `seqs6_mod` | Seq Step 6 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs7_on` | Seq Step 7 On | 0 .. 1 | 1 |
| `seqs7_pitch` | Seq Step 7 Pitch | -24 .. 24 st | 0 |
| `seqs7_gate` | Seq Step 7 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs7_vel` | Seq Step 7 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs7_ratchet` | Seq Step 7 Ratchet | 1 .. 4 | 1 |
| `seqs7_prob` | Seq Step 7 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs7_slide` | Seq Step 7 Slide | 0 .. 1 | 0 |
| `seqs7_mod` | Seq Step 7 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs8_on` | Seq Step 8 On | 0 .. 1 | 1 |
| `seqs8_pitch` | Seq Step 8 Pitch | -24 .. 24 st | 0 |
| `seqs8_gate` | Seq Step 8 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs8_vel` | Seq Step 8 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs8_ratchet` | Seq Step 8 Ratchet | 1 .. 4 | 1 |
| `seqs8_prob` | Seq Step 8 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs8_slide` | Seq Step 8 Slide | 0 .. 1 | 0 |
| `seqs8_mod` | Seq Step 8 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs9_on` | Seq Step 9 On | 0 .. 1 | 1 |
| `seqs9_pitch` | Seq Step 9 Pitch | -24 .. 24 st | 0 |
| `seqs9_gate` | Seq Step 9 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs9_vel` | Seq Step 9 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs9_ratchet` | Seq Step 9 Ratchet | 1 .. 4 | 1 |
| `seqs9_prob` | Seq Step 9 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs9_slide` | Seq Step 9 Slide | 0 .. 1 | 0 |
| `seqs9_mod` | Seq Step 9 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs10_on` | Seq Step 10 On | 0 .. 1 | 1 |
| `seqs10_pitch` | Seq Step 10 Pitch | -24 .. 24 st | 0 |
| `seqs10_gate` | Seq Step 10 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs10_vel` | Seq Step 10 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs10_ratchet` | Seq Step 10 Ratchet | 1 .. 4 | 1 |
| `seqs10_prob` | Seq Step 10 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs10_slide` | Seq Step 10 Slide | 0 .. 1 | 0 |
| `seqs10_mod` | Seq Step 10 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs11_on` | Seq Step 11 On | 0 .. 1 | 1 |
| `seqs11_pitch` | Seq Step 11 Pitch | -24 .. 24 st | 0 |
| `seqs11_gate` | Seq Step 11 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs11_vel` | Seq Step 11 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs11_ratchet` | Seq Step 11 Ratchet | 1 .. 4 | 1 |
| `seqs11_prob` | Seq Step 11 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs11_slide` | Seq Step 11 Slide | 0 .. 1 | 0 |
| `seqs11_mod` | Seq Step 11 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs12_on` | Seq Step 12 On | 0 .. 1 | 1 |
| `seqs12_pitch` | Seq Step 12 Pitch | -24 .. 24 st | 0 |
| `seqs12_gate` | Seq Step 12 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs12_vel` | Seq Step 12 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs12_ratchet` | Seq Step 12 Ratchet | 1 .. 4 | 1 |
| `seqs12_prob` | Seq Step 12 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs12_slide` | Seq Step 12 Slide | 0 .. 1 | 0 |
| `seqs12_mod` | Seq Step 12 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs13_on` | Seq Step 13 On | 0 .. 1 | 1 |
| `seqs13_pitch` | Seq Step 13 Pitch | -24 .. 24 st | 0 |
| `seqs13_gate` | Seq Step 13 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs13_vel` | Seq Step 13 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs13_ratchet` | Seq Step 13 Ratchet | 1 .. 4 | 1 |
| `seqs13_prob` | Seq Step 13 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs13_slide` | Seq Step 13 Slide | 0 .. 1 | 0 |
| `seqs13_mod` | Seq Step 13 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs14_on` | Seq Step 14 On | 0 .. 1 | 1 |
| `seqs14_pitch` | Seq Step 14 Pitch | -24 .. 24 st | 0 |
| `seqs14_gate` | Seq Step 14 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs14_vel` | Seq Step 14 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs14_ratchet` | Seq Step 14 Ratchet | 1 .. 4 | 1 |
| `seqs14_prob` | Seq Step 14 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs14_slide` | Seq Step 14 Slide | 0 .. 1 | 0 |
| `seqs14_mod` | Seq Step 14 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs15_on` | Seq Step 15 On | 0 .. 1 | 1 |
| `seqs15_pitch` | Seq Step 15 Pitch | -24 .. 24 st | 0 |
| `seqs15_gate` | Seq Step 15 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs15_vel` | Seq Step 15 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs15_ratchet` | Seq Step 15 Ratchet | 1 .. 4 | 1 |
| `seqs15_prob` | Seq Step 15 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs15_slide` | Seq Step 15 Slide | 0 .. 1 | 0 |
| `seqs15_mod` | Seq Step 15 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
| `seqs16_on` | Seq Step 16 On | 0 .. 1 | 1 |
| `seqs16_pitch` | Seq Step 16 Pitch | -24 .. 24 st | 0 |
| `seqs16_gate` | Seq Step 16 Gate | 0.05 .. 1 (0-1 = 0-100 %) | 0.5 |
| `seqs16_vel` | Seq Step 16 Velocity | 0 .. 1 (0-1 = 0-100 %) | 0.8 |
| `seqs16_ratchet` | Seq Step 16 Ratchet | 1 .. 4 | 1 |
| `seqs16_prob` | Seq Step 16 Probability | 0 .. 1 (0-1 = 0-100 %) | 1 |
| `seqs16_slide` | Seq Step 16 Slide | 0 .. 1 | 0 |
| `seqs16_mod` | Seq Step 16 Mod | -1 .. 1 (0-1 = 0-100 %) | 0 |
