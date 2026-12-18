# Plán projektu

Pracovní název: **sps-hra**. Školní projekt, krátká hororová FPS ve stylu PS2. Píšeme ji v čistém C++ nad vlastním malým enginem.

Hlavní cíl projektu je **naučit se C++ a programování her**. Hotová hra je až druhý cíl. Proto si všechno píšeme sami, jen s pár malými knihovnami. Když stojíme před volbou „rychle to obejít“ nebo „pochopit to“, volíme pochopení.

> 📚 Jsi tu poprvé? Začni v [README.md](README.md), kde je pořadí čtení. Neznámé pojmy vysvětluje [SLOVNICEK.md](SLOVNICEK.md).

---

## 1. Hra v kostce

| | |
|---|---|
| **Místo** | Jedna budova: škola v noci. Chodby, třídy, schodiště, sklep. |
| **Cíl hráče** | Najít **3 pojistky / klíče**, zapnout jimi proud (nebo odemknout hlavní dveře) a **utéct**. |
| **Nepřítel** | **Jeden.** Řídí ho stavový automat (viz níže). |
| **Hráč má** | **Baterku** (hlavní zdroj světla) a zbraň s **velmi malým počtem nábojů**. Střílet se dá, ale spíš je lepší se schovat. |
| **Délka** | 10–15 minut hraní. |
| **Atmosféra** | Tma, mlha, nízké rozlišení, rozpixelované textury, tiché kroky, šum. |

### Nepřítel: stavový automat

```
          slyší zvuk                 vidí hráče
 BLOUDÍ ───────────────▶ SLYŠÍ ─────────────────▶ PRONÁSLEDUJE
   ▲  (náhodné body      (jde k místu               │   │
   │   na mapě)            zvuku)                   │   │ je blízko
   │                         │                      │   ▼
   │      nic nenašel        │     ztratil hráče    │  ÚTOČÍ
   └─────────────────────────┴──────────────────────┘   │
                                                        │ hráč utekl
                                                        └──▶ PRONÁSLEDUJE
```

- **Bloudí**: chodí mezi náhodnými body na mapě.
- **Slyší**: hráč vydal zvuk (běh, výstřel), nepřítel jde na místo, odkud zvuk přišel.
- **Pronásleduje**: vidí hráče a jde za ním. Když ho delší dobu nevidí, vrátí se k bloudění.
- **Útočí**: je u hráče, způsobí zranění a má cooldown.

Na stavový automat je dobrá kapitola [State](https://gameprogrammingpatterns.com/state.html) v Game Programming Patterns.

---

## 2. Technické volby

### Proč vlastní engine a ne Unity / Godot?

**Engine** je základ, na kterém hra stojí: otevře okno, kreslí 3D grafiku, čte ovládání, přehrává zvuky. Unity nebo Godot tohle všechno umí hotové. My ho ale **píšeme sami**, protože se chceme naučit, **jak to funguje uvnitř**: jak se kreslí trojúhelník, jak funguje herní smyčka, jak se v C++ správně hospodaří s pamětí. Hra bude jednodušší, než by byla v Unity, ale budeme rozumět každému řádku.

Nepíšeme ale úplně všechno od nuly. Na nudné nebo hodně složité věci, které nás nic nenaučí (komunikace s operačním systémem, dekódování PNG), použijeme malé, osvědčené knihovny:

| Oblast | Volba | Proč |
|---|---|---|
| Jazyk | **C++20** | Moderní C++ (RAII, `std::unique_ptr`, move sémantika) a rozumná podpora v GCC i Clangu. |
| Okno, vstup, časovač | **SDL3** | Multiplatformní, na Fedoře je v balíčku `SDL3-devel`. |
| Grafika | **OpenGL 3.3 core** | Nejstarší „moderní“ OpenGL. Běží všude a tutoriál learnopengl.com je napsaný přesně pro ni. |
| Načítání OpenGL funkcí | **glad** (glad2, generátor [gen.glad.sh](https://gen.glad.sh/)) | Vygenerované soubory commitneme do `external/glad/`. |
| Matematika | **glm** | Vektory a matice se stejnými jmény jako v GLSL. |
| Obrázky | **stb_image** | Jeden hlavičkový soubor pro textury a mapy z PNG. |
| Zvuk | **miniaudio** | Jeden soubor, umí přehrávat i míchat zvuky. |
| Modely (později) | **cgltf** | Načítání glTF modelů z Blenderu. |
| Build | **CMake + presety + Ninja** | Jeden příkaz na sestavení, stejný lokálně i v CI. |

### Level jako obrázek

Mapa patra je **PNG obrázek, kde 1 pixel = 1 políčko mřížky**. Barva pixelu určuje, co na políčku je. Příklad (barvy upřesníme v issue o mapě):

| Barva | Význam |
|---|---|
| černá | zeď |
| bílá | podlaha |
| zelená | start hráče |
| červená | start nepřítele |
| žlutá | pojistka / klíč |
| modrá | východ |

Mapu nakreslí kdokoli v GIMPu nebo Asepritu a engine z ní postaví 3D zdi. Kolize s mřížkou je jednoduchá: hráč nesmí vejít do políčka se zdí.

**Proč ne rovnou 3D model z Blenderu?** Načítání modelů, kolize s libovolnými tvary a export z Blenderu jsou samy o sobě velké projekty. Mřížka z obrázku nám dá hratelné bludiště za zlomek práce. Blender si necháme až po M3.

### PS2 look

Hra má vypadat jako z doby PlayStation 2 (rok 2000), i když běží na moderním počítači. Nízké rozlišení a tma se navíc skvěle hodí k hororu: hráč nevidí všechno a fantazie si domyslí zbytek. Postup:

1. **Malé rozlišení**: celá scéna se vykreslí do vlastního framebufferu, např. **320×240**, a ten se nakonec roztáhne na celé okno.
2. **`GL_NEAREST`** filtrování textur i výsledného framebufferu, takže pixely zůstanou ostré a čtverečkové.
3. **Mlha**: s rostoucí vzdáleností mizí barva do tmy. Šetří výkon i nervy hráče.
4. **Dithering**: omezená paleta barev a Bayerova matice, takže přechody vypadají „zrnitě“.
5. **Baterka jako spotlight**: kužel světla z pozice kamery. Hlavní světelný zdroj ve hře.

Podklady: [Framebuffers](https://learnopengl.com/Advanced-OpenGL/Framebuffers), [Textures (filtrování)](https://learnopengl.com/Getting-started/Textures), [Light casters (spotlight)](https://learnopengl.com/Lighting/Light-casters), [Ordered dithering](https://en.wikipedia.org/wiki/Ordered_dithering).

---

## 3. Milníky

**Milník** je mezicíl, kdy má hra umět něco konkrétního, co jde ukázat. Každý milník se skládá z týdenních plánů (`TYDEN-1.md`, `TYDEN-2.md` …) a ty z jednotlivých issues na GitHubu.

| # | Milník | Obsah | Hotovo když |
|---|---|---|---|
| **M1** | **Bludiště** | Okno, herní smyčka, FPS kamera (myš + WASD), zdi postavené z PNG mapy, kolize se zdmi. | Dá se chodit po bludišti z PNG a neprojde se zdí. |
| **M2** | **PS2 look** | Render do 320×240 + `GL_NEAREST`, textury, mlha, dithering, baterka (spotlight). | Screenshot vypadá jako PS2 hra. |
| **M3** | **Vertical slice** | Pojistky/klíče, východ, nepřítel se stavovým automatem, střelba s omezenými náboji, zdraví, zvuky, menu, výhra/prohra. | **Hra je hratelná od začátku do konce.** Cíl: **za 1–2 měsíce** od startu. |
| **M4** | **Obsah** | Celá škola, lepší textury, zvuky, ladění obtížnosti, „lekačky“. | Hra trvá 10–15 minut a dá se dohrát. |
| **M5** | **Release** | Windows build, stránka a upload na itch.io (nástroj [butler](https://itch.io/docs/butler/)). | Hru si může stáhnout kdokoli. |

> ⚠️ **Po M3 nepřidáváme žádné nové systémy.** Od té doby jen obsah, ladění a opravy chyb. Nápady na nové systémy se zapíšou do seznamu níže a počkají.

### Až po M3 (parkoviště nápadů)

Tyhle věci jsou zajímavé, ale **před dokončením M3 je neděláme**:

- skeletální animace
- víc nepřátel / víc typů nepřátel
- level modelovaný v Blenderu (místo PNG mřížky)
- Dear ImGui debug UI ([ocornut/imgui](https://github.com/ocornut/imgui))

Nový nápad sem jen připište, nezačínejte ho programovat.

---

## 4. Struktura repozitáře

```
sps-hra/
├── src/
│   ├── engine/     # okno, renderer, shadery, vstup, čas: nic specifického pro tuhle hru
│   └── game/       # hráč, nepřítel, mapa, pravidla hry
├── assets/         # mapy (PNG), textury, zvuky, shadery
├── external/       # knihovny přibalené do repa (glad, stb_image, miniaudio …)
├── docs/           # plán, návody, zdroje, osobní zápisky
├── CMakeLists.txt  # popis buildu (issue #2)
└── CMakePresets.json
```

Pravidlo: `engine` nesmí includovat nic z `game`. Opačně to jde. Díky tomu zůstane engine obecný a herní logika se nebude míchat s kreslením. Podrobněji v [WORKFLOW.md](WORKFLOW.md), kapitola 4.

---

## 5. Pravidla spolupráce

Krátké shrnutí. **Přesný postup krok za krokem (příkazy, review, merge) je ve [WORKFLOW.md](WORKFLOW.md).**

1. **Každá úloha = issue.** Co nemá issue, to se nedělá. Issue má cíl, kroky, checklist „Hotovo když“ a odkazy na dokumentaci.
2. **Každá featura = vlastní branch + pull request.** Pojmenování: `feature/4-kratky-popis`, `fix/…`, `docs/…`. Do `main` se nepushuje napřímo.
3. **PR odkazuje issue**: v popisu PR napiš `Closes #číslo`, issue se pak po mergi samo zavře ([jak to funguje](https://docs.github.com/en/issues/tracking-your-work-with-issues/using-issues/linking-a-pull-request-to-an-issue)).
4. **Druhý dělá review.** Autor svůj PR nemerguje bez schválení.
   - **Vítek umí C++ dobře, takže jeho review má být konkrétní, ne jen „LGTM“.** Dobré review ukáže na konkrétní řádek a vysvětlí proč, třeba: „tady se shader smaže dvakrát, protože chybí move konstruktor“. Může taky navrhnout lepší řešení nebo položit otázku („proč tady `float` a ne `double`?“).
   - Autor na každý komentář odpoví nebo ho opraví. Review je hlavně příležitost se něco naučit.
5. **CI musí být zelené**, než se PR mergne.
6. **Zápisky**: co se kdo naučil, si zapíše do `docs/notes/` (viz [notes/README.md](notes/README.md)).
7. **Nekopírovat kód naslepo.** Kód z tutoriálu je v pořádku, když mu rozumíš a umíš ho vysvětlit v review.

Instalace: [SETUP.md](SETUP.md). Postup práce a pravidla kódu: [WORKFLOW.md](WORKFLOW.md). Týdenní plány: [TYDEN-1.md](TYDEN-1.md). Dokumentace a tutoriály: [ZDROJE.md](ZDROJE.md).
