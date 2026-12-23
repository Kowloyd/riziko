# Status

## Provereno

Provere u prvoj tabeli su pokrenute na Linux x64, g++ 13, JUCE 9.0.7. Windows provere su ispod nje.

| Provera | Rezultat |
|---|---|
| `mpx_core_tests` | 122 provere, 0 grešaka |
| `mpx_integration_tests` (procesor, preseti, sesija, interfejs) | 31 provera, 0 grešaka |
| AddressSanitizer + UndefinedBehaviorSanitizer na jezgru | bez nalaza |
| ThreadSanitizer: učitavanje svih 300 preseta dok zvuk radi | bez nalaza |
| Svih 300 preseta renderovano | svi daju zvuk; 296 je u okviru 1,5 dB od cilja, 4 kratka ili tamna su tiša |
| CPU, najteži slučaj (8 glasova, 32 VCO-a, dva stereo filtera, svi efekti) | oko 32 % jednog jezgra |
| CPU, mono preset | oko 1,5 % jednog jezgra |

Windows x64, Visual Studio 2022, GitHub Actions ([Windows build](https://github.com/Kowloyd/riziko/actions/workflows/windows.yml), 23. 12. 2026):

| Provera | Rezultat |
|---|---|
| VST3 i Standalone | izgrađeni |
| `mpx_core_tests` i `mpx_integration_tests` | prolaze |
| pluginval, strogost 10, nad gotovim VST3 | prolazi |
| Standalone se pokreće i ostaje otvoren 12 sekundi | prolazi |
| Instaler (Inno Setup) i prenosivi ZIP | napravljeni; sama instalacija nije isprobana |

Testovi pokrivaju oblike talasa, aliasing, visinu tona, sync, ring, X-MOD, nagib i stabilnost filtera (44,1-192 kHz), envelope, LFO, svaki izvor i odredište matrice, raspodelu glasova prema tabelama iz uputstva, zaglavljene note, pedalu, MPE, tajming arpeđatora i sekvencera, vezu sa DAW-om i MIDI satom, efekte, limiter, DC, banke, A/B i vraćanje sesije.

## Nije provereno

- Plugin nije isproban u pravom DAW-u (Ableton, FL Studio, Cubase, Reaper...), samo kroz pluginval.
- macOS (AU, VST3) i Linux plugin nisu izgrađeni.
- Windows fajlovi nisu digitalno potpisani.
- Zvuk nije upoređen sa pravim instrumentom. Podešen je prema brojevima iz dokumentacije i merenjima.
- Prozori za izbor fajla i dijalozi u interfejsu nisu isprobani ručno; funkcije iza njih jesu.

## Svesna odstupanja i ograničenja

- Mod Matrix je na donjoj traci umesto u desnoj koloni, da kontrole ostanu čitljive.
- Redosled efekata se bira između 8 rasporeda, ne slobodnim prevlačenjem.
- MPE podržava donju zonu (kanal 1 je glavni).
- Kod originala točkić u položaju PITCH, dok su efekti uključeni, menja samo master oscilatore. Ovde menja sve; slave oscilatori se posebno voze kroz odredište "Slave Pitch".
- Master Volume je deo preseta, jer nosi usklađenu glasnoću. Master Tune, MPE i izbor sata se učitavanjem fabričkog preseta ne menjaju.
- Diskretne promene (vrsta talasa, tip filtera) se primenjuju na početku bloka, bez pretapanja.
- Kad se svira uživo, reverb i delay repovi se pri promeni preseta ne čuvaju odvojeno.

## Predlozi za dalje

1. Isprobati VST3 u bar dva DAW-a i izgraditi macOS verziju.
2. Uporediti filter i X-MOD sa snimcima pravog instrumenta i doterati konstante u `ClassicLadder.h`.
3. SIMD obrada levog i desnog kanala filtera, za manji CPU.
4. Prevlačenje MIDI obrasca iz sekvencera pravo u DAW.
