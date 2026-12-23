# CLAUDE.md

Instrukce pro AI agenty (Claude Code a další), kteří pracují v tomhle repu. Platí pro oba autory.

## Osobní instrukce

V kořeni repa může být osobní soubor `<jmeno>-claude.md` (např. `jonda-claude.md`). Je v `.gitignore`, takže v gitu není. **Když existuje soubor pro člověka, se kterým mluvíš, přečti ho jako první** a řiď se jím: je v něm, jak chce vysvětlovat, na čem právě dělá a co už umí.

## O projektu

Školní projekt dvou studentů SPŠ Jihlava: hororová FPS ve stylu PS2, odehrává se v noci v naší škole. Píšeme ji v **C++20 nad vlastním malým enginem**, bez Unity.

**Hlavní cíl je naučit se C++ a programování her**, ne mít hru co nejrychleji. Z toho plynou pravidla pro agenty níž.

| Kdo | GitHub | Role |
|---|---|---|
| Jonáš (Jonda) | `jonashubeny` | engine: okno, smyčka, vstup, kreslení |
| Vítek | `smoliicek` | build, CI, infrastruktura, review |

## Pravidla pro agenty

- **Nepiš za nás hotový kód, pokud o to výslovně nepožádáme.** Vysvětli, naveď, dej pseudokód, zkontroluj, co jsme napsali. Kód píšeme sami.
- **Vysvětluj proč, ne jen co.** Jsme začátečníci v C++.
- Odpovídej **česky**. Kód (jména proměnných, funkcí, tříd) **anglicky**.
- Když navrhuješ změnu, drž se pravidel z `docs/WORKFLOW.md`.
- Odkazuj na oficiální dokumentaci: SDL wiki, cppreference, learncpp, learnopengl, Khronos refpages.
- Bez souhlasu necommituj, nepushuj, neotvírej PR a nic na GitHubu neměň.

## Technologie

- C++20, CMake s presety, Ninja, GCC, Fedora (oba)
- **SDL3**: okno, vstup, čas
- **OpenGL 3.3 core** přes **glad** (`external/glad/`)
- **glm**: matematika (vektory, matice)
- **AddressSanitizer** v debug buildu
- CI: GitHub Actions, `.github/workflows/build.yml`, Fedora kontejner, presety `debug` a `release`

## Build a spuštění

```bash
cmake --preset debug             # jednou, nebo po změně CMakeLists.txt
cmake --build --preset debug
./build/debug/sps-hra
```

Release: totéž s `release`. Instalace závislostí: `./scripts/install-deps.sh`.

Cesty k assetům se skládají přes makro `ASSETS_DIR` (absolutní cesta k `assets/`, nastavuje `CMakeLists.txt`), takže hra najde shadery odkudkoli.

## Struktura

| Složka | Co v ní je |
|---|---|
| `src/engine/` | obecné věci enginu: `Window` (SDL okno + OpenGL kontext), `Shader` (načtení, kompilace, RAII) |
| `src/game/` | herní kód (zatím prázdné) |
| `src/main.cpp` | herní smyčka: `processInput`, `update(dt)`, `render` |
| `assets/shaders/` | GLSL shadery (`basic.*`, `triangle.*`) |
| `external/` | cizí knihovny vložené do repa (glad) |
| `docs/` | plán, gameplay, setup, workflow, slovníček, zdroje, plány týdnů |
| `docs/notes/` | naše zápisky, pojmenování `jmeno-tema.md` |
| `scripts/` | pomocné skripty |

## Dokumentace

Než začneš na issue, přečti si issue a tohle:

- `docs/WORKFLOW.md`: postup issue → větev → commit → PR → review, pravidla psaní kódu
- `docs/TYDEN-1.md` (a další týdny): co se tento týden dělá a co máme pochopit
- `docs/SLOVNICEK.md`: vysvětlení pojmů. Používej stejné pojmy
- `docs/PLAN.md`, `docs/GAMEPLAY.md`: kam projekt míří

## Pravidla kódu (shrnutí z WORKFLOW.md)

- jména anglicky; funkce, metody a proměnné `camelCase`, členy třídy `m_camelCase`, třídy `PascalCase`
- komentáře klidně česky; komentář říká proč, ne co
- formátování podle `.clang-format`
- hlavička `.h` (deklarace) + `.cpp` (definice), `#pragma once`, kód enginu v `namespace engine`
- prostředky (okno, OpenGL objekty) přes **RAII**; třída, která něco vlastní, řeší rule of five (kopírování zakázané, přesun povolený)
- chyby při vytváření objektů: výjimka (`std::runtime_error`), `main` ji chytí a skončí s kódem 1
- `-Wall -Wextra -Wpedantic`: varování opravujeme

## Workflow

- větev `typ/cislo-issue-popis` (např. `feature/8-trojuhelnik`); do `main` se necommituje přímo
- commit zprávy česky, krátká věta v rozkazovacím způsobu („Přidat…“, „Opravit…“)
- PR s `Closes #N`, popisem co, jak vyzkoušet a na co se podívat; review od druhého
- na `main` je ruleset: PR musí projít CI (`build (debug)`, `build (release)`)

## Známé věci

- **ASan po zavření hlásí únik paměti z ovladače grafiky** (cesta vede přes `SDL_GL_LoadLibrary` / `SDL_GL_CreateContext` do `<unknown module>`). Není z našeho kódu. Na náš kód se ověří přes `./build/debug/sps-hra 2>&1 | grep sps-hra/src`: náš únik by měl řádek z `src/` těsně nad `malloc`/`new`.
- Pro celý stack trace: `ASAN_OPTIONS=fast_unwind_on_malloc=0 ./build/debug/sps-hra`.
- Okno je 640 × 480, ale bez projekční matice se kreslí do čtverce −1 až 1, takže je obraz roztažený do šířky. Vyřeší kamera.
- OpenGL funkce se smí volat až po vytvoření `engine::Window` (kontext + glad). OpenGL objekty musí zaniknout dřív než okno.
