# sps-hra

Hororová FPS, která se odehrává v noci v naší škole, s grafikou ve stylu PS2 / her kolem roku 2003. Hráč se musí dostat do své třídy v nejvyšším patře pro zapomenutý ISIC, najít klíče od východu a utéct, a přitom se vyhýbat učitelům.

Píšeme ji v C++20 nad vlastním malým enginem (SDL3 + OpenGL 3.3). Hlavní cíl projektu je **naučit se C++ a programování her**.

## Stav

| | |
|---|---|
| **Teď umí** | Okno s OpenGL 3.3 core, herní smyčka s delta time, FPS v titulku, ESC ukončí, zachycená myš, WASD do konzole, barevný točící se trojúhelník (třída `Shader`, VBO a VAO). |
| **Hotovo** | [Týden 1 – Základ](https://github.com/five-games/sps-hra/milestone/1) ([plán](docs/TYDEN-1.md)) |
| **Právě děláme** | [Týden 2 – Bludiště](https://github.com/five-games/sps-hra/milestone/2) ([plán](docs/TYDEN-2.md)): 3D, FPS kamera a pohyb, zdi z PNG mapy, kolize |
| **Míříme na** | Milník **M1 Bludiště** (viz [PLAN.md](docs/PLAN.md), kapitola 3) |

Úkoly jsou na tabuli [Projects → sps-hra](https://github.com/orgs/five-games/projects/1).

## Build a spuštění

Na Fedoře, po instalaci závislostí (`./scripts/install-deps.sh`, podrobně v [SETUP.md](docs/SETUP.md)):

```bash
cmake --preset debug          # jednou, nebo po změně CMakeLists.txt
cmake --build --preset debug  # po každé změně kódu
./build/debug/sps-hra
```

Ovládání: myš (zatím jen zachycená), WASD (zatím výpis do konzole), **ESC** ukončí hru.

## Kde začít

- [docs/PLAN.md](docs/PLAN.md): co děláme a proč, technologie, milníky
- [docs/GAMEPLAY.md](docs/GAMEPLAY.md): herní design
- [docs/SETUP.md](docs/SETUP.md): instalace
- [docs/WORKFLOW.md](docs/WORKFLOW.md): jak pracujeme a jak píšeme kód

Pořadí čtení celé dokumentace je v [docs/README.md](docs/README.md).

## Struktura

| Složka | Co v ní je |
|---|---|
| `src/engine/` | Obecné věci enginu: `Window` (okno + OpenGL kontext), `Shader` |
| `src/game/` | Naše hra: hráč, učitelé, mapa, předměty, pravidla (zatím prázdné) |
| `src/main.cpp` | Herní smyčka: `processInput`, `update(dt)`, `render` |
| `assets/` | Shadery, později mapy, textury, zvuky |
| `external/` | Cizí knihovny vložené do repa (glad, později stb_image …) |
| `docs/` | Dokumentace a naše zápisky |
| `scripts/` | Pomocné skripty |
