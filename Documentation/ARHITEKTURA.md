# Arhitektura

```
MIDI ulaz -> KeyState -> [Arpeggiator | StepSequencer] -> VoiceManager -> 8 x Voice -> decimacija -> EffectsEngine -> izlaz
                                                                              |
     4 x VCO -> OscillatorMatrix -> OscMixer -> Filter A / Filter B -> VCA ---+
     4 x EG, 3 x LFO, Motion, AnalogCharacter, ModMatrix (po glasu)      Globalni LFO
```

| Folder | Odgovornost | JUCE |
|---|---|---|
| `Parameters` | Jedna tabela od 681 parametra: ID, opseg, jedinica, podrazumevana vrednost | samo `PluginParameters` |
| `Oscillators` | VCO sa polyBLEP/polyBLAMP korekcijom svih ivica, i kod sync reseta | ne |
| `OscillatorMatrix` | SYNC / S&X / X-MOD (Single, Double) i 4 slobodne veze | ne |
| `Mixer` | Nivo, panorama, mute, solo, rutiranje | ne |
| `Filters` | A: nelinearni 24 dB ladder bez kašnjenja u povratnoj sprezi. B: multimode SVF | ne |
| `Envelopes`, `LFO`, `Modulation`, `MotionModulation`, `AnalogCharacter` | Modulacija po glasu | ne |
| `VoiceManager` | Raspodela nota u svih 8 režima | ne |
| `Arpeggiator`, `Sequencer` | Koraci tačni u uzorak, slobodni ili vezani za DAW / MIDI sat | ne |
| `Effects` | Chorus, Drive (4x oversampling), Delay, Reverb, Master | ne |
| `SynthEngine` | Glas i celina instrumenta | ne |
| `Presets`, `Plugin`, `GUI` | Banke, omotač, interfejs | da |

## Šta je uzeto iz Korg dokumentacije

| Izvor | Primena |
|---|---|
| Uputstvo, str. 20, tabela UNISON/SHARE | Tačna raspodela VCO-a za 1, 2, 3, 4 i 5+ tastera |
| Uputstvo, str. 21-22, POLY | "Reset" dodela, a uz arpeđator "continuous" (VCO 1-2-3-4 redom) |
| Uputstvo, UNISON | Prioritet poslednje note i povratak na prethodnu |
| Uputstvo, AUTO DAMP, SINGLE/MULTIPLE, HOLD, CHORD MEMORY | Istoimeni parametri |
| Uputstvo, str. 31-34 | SINGLE: 1 -> 2,3,4. DOUBLE: 1 -> 2 i 3 -> 4. FREQ MOD deluje samo na slave oscilatore |
| Servis, specifikacije | DETUNE: VCO 2 i VCO 4 u suprotnim smerovima do 35 centi; KBD TRACK 0-150 % |
| Servis, str. 21, VCF | 24 dB/okt, samooscilacija od položaja 7, opseg tona pri rezonanci |
| Servis, blok šema | U režimu CLASSIC četiri VCO-a dele jedan VCF i jedan VCA |

Uputstvo za X-MOD na više jezika navodi različite mete; primenjen je engleski tekst i dijagram (VCO 1 na 2, 3 i 4).

## Pravila

- **Niti.** Audio nit čita parametre kroz atomike, ne alocira i ne čeka. GUI dobija stanje (lampice, koraci, nivo) takođe kroz atomike. Preseti i fajlovi rade samo na message niti.
- **Vreme.** Blok se deli na MIDI događajima, koracima i kontrolnim segmentima od oko 0,33 ms, pa rezultat ne zavisi od veličine bafera.
- **Oversampling.** Ispod 80 kHz VCO-i, matrica i filteri rade na 2x, a Drive na 4x. Ostalo radi na osnovnoj frekvenciji.
- **Analog Character.** Tolerancije su vezane za "Unit Serial", pa se preset uvek otvara isto. Zbir odstupanja je ograničen na 35 centi. CLEAN isključuje modul.
- **Sekvencer i arpeđator.** Note pravi samo jedan modul: "Seq transposes Arp" (podrazumevano), "Arp wins" ili "Seq wins".
- **Kompatibilnost.** ID parametra i redosled izbora u listama se posle objave ne menjaju, samo dopisuju. Kad se parametar preimenuje, dodaje se korak u `PresetManager::migrate`.

## Format preseta

JSON fajl `.mpx`: `format`, `version`, `name`, `category`, `family`, `author`, `tags`, `params`. Korisnički preset čuva svih 681 vrednosti; nepoznati ID se preskače, a onaj koji nedostaje dobija podrazumevanu vrednost. Banka je `.mpxbank`.
Korisnički preseti su u `MonoPolyX/Presets` unutar korisničkog foldera za podatke aplikacija (Windows: `%APPDATA%`, macOS: `~/Library/Application Support`, Linux: `~/.config`).
