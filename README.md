# MONO/POLY X

Virtuelni analogni sintisajzer sa 8 glasova i 4 oscilatora po glasu. Ista C++17 baza je namenjena za VST3 (Windows, macOS, Linux), AU (macOS) i Standalone.
DSP jezgro (`mpx_core`) ne zavisi ni od čega: ni od JUCE-a, ni od operativnog sistema. JUCE se koristi samo za plugin omotač, presete i interfejs.

![Interfejs](Documentation/slike/page_arp.png)

- [Kako se gradi](Documentation/BUILD.md)
- [Arhitektura](Documentation/ARHITEKTURA.md)
- [Šta je urađeno, šta je provereno, šta su ograničenja](Documentation/STATUS.md)
- [Spisak svih parametara](Documentation/PARAMETRI.md)

## Windows verzija

Instaler i ZIP: [Windows build](https://github.com/Kowloyd/riziko/actions/workflows/windows.yml) -> poslednji uspešan build -> Artifacts. Zvučni primeri su u folderu `Audio`.

## Testovi na svom računaru

```
cmake -S . -B build -DMPX_BUILD_PLUGIN=OFF
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Ovo gradi i pušta testove zvuka, bez JUCE-a i bez plugina. Uputstvo za plugin je u `Documentation/BUILD.md`.

## Licence

- JUCE 9: AGPLv3 ili komercijalna JUCE licenca. Za prodaju zatvorenog koda potrebna je komercijalna.
- Fontovi TeX Gyre Heros: GUST Font License (`Resources/Fonts`), slobodni za ugradnju.
- Kod ne sadrži Korg kod, uzorke, fabričke presete ni grafiku. "Mono/Poly" je ime Korgovog instrumenta; pre javne distribucije proveri da li smeš da koristiš naziv MONO/POLY X.
