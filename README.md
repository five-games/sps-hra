# sps-hra

Hororová FPS, která se odehrává v noci v naší škole, s grafikou ve stylu PS2 / her kolem roku 2003. Hráč se musí dostat do své třídy v nejvyšším patře pro zapomenutý ISIC, najít klíče od východu a utéct, a přitom se vyhýbat učitelům.

Píšeme ji v C++20 nad vlastním malým enginem (SDL3 + OpenGL 3.3). Hlavní cíl projektu je **naučit se C++ a programování her**.

## Kde začít

- [docs/PLAN.md](docs/PLAN.md): co děláme a proč, technologie, milníky
- [docs/GAMEPLAY.md](docs/GAMEPLAY.md): herní design
- [docs/SETUP.md](docs/SETUP.md): instalace (rychlá cesta: `./scripts/install-deps.sh`)
- [docs/WORKFLOW.md](docs/WORKFLOW.md): jak pracujeme a jak píšeme kód

Pořadí čtení celé dokumentace je v [docs/README.md](docs/README.md).

## Struktura

| Složka | Co v ní je |
|---|---|
| `src/engine/` | Obecné věci: okno, vstup, čas, shadery, renderer |
| `src/game/` | Naše hra: hráč, učitelé, mapa, předměty, pravidla |
| `assets/` | Shadery, mapy, textury, zvuky |
| `external/` | Cizí knihovny vložené do repa (glad, stb_image …) |
| `docs/` | Dokumentace a naše zápisky |
| `scripts/` | Pomocné skripty |
