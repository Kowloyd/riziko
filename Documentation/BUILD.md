# Građenje

## Windows, bez instaliranja alata

GitHub sam gradi Windows verziju kad se promeni kod, a može i ručno: [Windows build](https://github.com/Kowloyd/riziko/actions/workflows/windows.yml) -> Run workflow. Gotovi fajlovi su na dnu stranice završenog builda, pod Artifacts (`MonoPolyX-Windows-x64`), i čuvaju se 90 dana. Za preuzimanje treba biti prijavljen na GitHub.

Unutra su instaler i prenosivi ZIP. Instaler nije digitalno potpisan, pa Windows SmartScreen može da prikaže upozorenje.

## Alati

| Sistem | Potrebno |
|---|---|
| Windows x64 | Visual Studio 2022 (Desktop development with C++), CMake 3.22+, Git |
| macOS (Intel i Apple Silicon) | Xcode 14+, CMake 3.22+, Git |
| Linux x64 | g++ 11+ ili clang 14+, CMake 3.22+, Ninja, paketi ispod |

```
sudo apt install build-essential cmake ninja-build git libasound2-dev libjack-jackd2-dev libfreetype-dev libfontconfig1-dev \
  libx11-dev libxext-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libxrender-dev libxcomposite-dev
```

CMake sam preuzima JUCE 9.0.7. Ako ga već imaš, dodaj `-DJUCE_DIR=/putanja/do/JUCE`.

## Konfiguracija

```
# Windows
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
# macOS, univerzalni binarni fajl
cmake -S . -B build -G Xcode -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"
# Linux
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
```

## Svaki format posebno

```
cmake --build build --config Release --target MonoPolyX_VST3
cmake --build build --config Release --target MonoPolyX_AU            # samo macOS
cmake --build build --config Release --target MonoPolyX_Standalone
```

Rezultat je u `build/MonoPolyX_artefacts/Release/`. Ništa se ne kopira automatski u sistemske foldere.

| Format | Gde se kopira |
|---|---|
| VST3, Windows | `C:\Program Files\Common Files\VST3` |
| VST3, macOS | `~/Library/Audio/Plug-Ins/VST3` |
| VST3, Linux | `~/.vst3` |
| AU, macOS | `~/Library/Audio/Plug-Ins/Components`, pa `auval -v aumu Mpx1 Mplx` |

Za deljenje na macOS-u potrebni su potpisivanje i notarizacija (Apple Developer nalog), a na Windows-u je preporučljiv sertifikat za potpisivanje.

## Opcije

| Opcija | Podrazumevano | Značenje |
|---|---|---|
| `MPX_BUILD_PLUGIN` | ON | VST3, AU, Standalone i integracioni test |
| `MPX_BUILD_TESTS` | ON | Testovi |
| `MPX_BUILD_TOOLS` | OFF | Alati za fabričku banku |

## Testovi

```
cmake --build build --config Release --target mpx_core_tests mpx_integration_tests
ctest --test-dir build -C Release --output-on-failure
```

Na Linux-u bez ekrana integracioni test pokreni kroz `xvfb-run`. Ako mu daš folder kao argument, upisuje i slike interfejsa.

## Izmena fabričke banke

```
mpx_param_dump > params.json
python3 Tools/calibrate_factory_bank.py ./mpx_render_bank params.json FactoryPresets/factory_presets.txt Resources/FactoryBank.json FactoryPresets/volumes.json
```

Alat prevodi tekstualni izvor, usklađuje glasnoću svih preseta i ispisuje parove koji zvuče previše slično.
