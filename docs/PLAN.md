# Plán projektu

Pracovní název: **sps-hra**. Školní projekt: hororová FPS, která se odehrává v noci v **naší škole**, s grafikou ve stylu PS2 / her kolem roku 2003. Píšeme ji v čistém C++ nad vlastním malým enginem.

Hlavní cíl projektu je **naučit se C++ a programování her**. Hotová hra je až druhý cíl. Proto si všechno píšeme sami, jen s pár malými knihovnami. Když stojíme před volbou „rychle to obejít“ nebo „pochopit to“, volíme pochopení.

> 📚 Jsi tu poprvé? Začni v [README.md](README.md), kde je pořadí čtení. Neznámé pojmy vysvětluje [SLOVNICEK.md](SLOVNICEK.md).

---

## 1. Hra v kostce

Student si pozdě v noci uvědomí, že nechal ve škole **ISIC**. V šatně najde baterku, v kabinetu zbraň, a pak ho **pískající učitel Jirka Vyhořelý** omráčí. Probudí se v temné tělocvičně a musí se dostat **až do své třídy v nejvyšším patře** pro ISIC, najít klíče od východu a **utéct**. Cestou řeší hádanky (bez nich se nedostane do dalšího patra nebo místnosti), sbírá klíče a peníze, léčí se u automatů a vyhýbá se učitelům, z nichž každý umí ublížit jinak.

| | |
|---|---|
| **Místo** | Naše skutečná škola v noci (víc pater) + park před ní. |
| **Cíl hráče** | Dojít do své třídy v nejvyšším patře pro **ISIC**, najít **klíče od východu** a **utéct**. |
| **Nepřátelé** | **Učitelé.** Hlavní je Jirka Vyhořelý, další mají každý jinou schopnost. Řídí je stavový automat. |
| **Hráč má** | **Baterku** (nevybíjí se), **zbraň** s malým počtem nábojů (zásah učitele na chvíli vyřadí), zdraví, peníze (na léčivé automaty) a klíče. Po smrti se pokračuje od checkpointu. |
| **Délka** | Podle toho, kolik toho zvládneme. Rozhodne se během vývoje. |
| **Atmosféra** | Tma, stísněné chodby, nízké rozlišení, hrubé textury, pískání v dálce. |

👉 **Celý herní design** (průchod hrou krok za krokem, postavy, mechaniky, artstyle, otevřené otázky) je v **[GAMEPLAY.md](GAMEPLAY.md)**.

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

Každé **patro školy** (a park před ní) je **PNG obrázek, kde 1 pixel = 1 políčko mřížky**. Barva pixelu určuje, co na políčku je. Návrh barev (přesné RGB hodnoty určí issue #9):

| Barva | Význam |
|---|---|
| černá | zeď |
| bílá | podlaha |
| tmavě zelená | strom / keř (překážka v parku) |
| zelená | start hráče |
| červená | start učitele |
| hnědá | dveře |
| oranžová | zamčené dveře |
| šedá | skříňka (dá se prohledat) |
| fialová | automat (léčení za peníze) |
| žlutá | předmět (klíč, baterka, zbraň, peníze, ISIC…) |
| azurová | spouštěč skriptované události |
| modrá | přechod na jinou mapu (hlavní dveře, schody) / východ |

Barva říká jen, **co** na políčku je. **Které** dveře otevírá který klíč nebo co leží ve které skříňce, se bude zapisovat zvlášť (viz [GAMEPLAY.md](GAMEPLAY.md), kapitola 5).

Mapu nakreslí kdokoli v GIMPu nebo Asepritu a engine z ní postaví 3D zdi. Kolize s mřížkou je jednoduchá: hráč nesmí vejít do políčka se zdí.

**Proč ne rovnou 3D model z Blenderu?** Načítání modelů, kolize s libovolnými tvary a export z Blenderu jsou samy o sobě velké projekty. Mřížka z obrázku nám dá hratelné bludiště za zlomek práce. Blender si necháme až po M3.

### PS2 look

Hra má vypadat jako z doby PlayStation 2 a her kolem roku 2003 (inspirace: katakomby ve *Vietcongu*, UI z *Hobo: Tough Life*, viz [GAMEPLAY.md](GAMEPLAY.md), kapitola 6), i když běží na moderním počítači. Nízké rozlišení a tma se navíc skvěle hodí k hororu: hráč nevidí všechno a fantazie si domyslí zbytek. Postup:

1. **Malé rozlišení**: celá scéna se vykreslí do vlastního framebufferu, např. **320×240**, a ten se nakonec roztáhne na celé okno.
2. **`GL_NEAREST`** filtrování textur i výsledného framebufferu, takže pixely zůstanou ostré a čtverečkové.
3. **Mlha**: s rostoucí vzdáleností mizí barva do tmy. Šetří výkon i nervy hráče.
4. **Dithering**: omezená paleta barev a Bayerova matice, takže přechody vypadají „zrnitě“.
5. **Baterka jako spotlight**: kužel světla z pozice kamery. Hlavní světelný zdroj ve hře.

Podklady: [Framebuffers](https://learnopengl.com/Advanced-OpenGL/Framebuffers), [Textures (filtrování)](https://learnopengl.com/Getting-started/Textures), [Light casters (spotlight)](https://learnopengl.com/Lighting/Light-casters), [Ordered dithering](https://en.wikipedia.org/wiki/Ordered_dithering).

---

## 3. Milníky

**Milník** je mezicíl, kdy má hra umět něco konkrétního, co jde ukázat. Každý milník se skládá z týdenních plánů (`TYDEN-1.md`, `TYDEN-2.md` …) a ty z jednotlivých issues na GitHubu.

| # | Milník | Obsah | Hotovo když | Stav |
|---|---|---|---|---|
| **M1** | **Bludiště** | Okno, herní smyčka, FPS kamera (myš + WASD), zdi postavené z PNG mapy, kolize se zdmi. | Dá se chodit po bludišti z PNG a neprojde se zdí. | 🔨 rozpracované: základ hotový v [týdnu 1](TYDEN-1.md), kamera, mapa a kolize v [týdnu 2](TYDEN-2.md) |
| **M2** | **PS2 look** | Render do 320×240 + `GL_NEAREST`, textury, mlha, dithering, baterka (spotlight). | Screenshot vypadá jako PS2 hra. | – |
| **M3** | **Vertical slice** | Celý příběh ve zkrácené verzi, **každý systém aspoň jednou**: park → šatna (baterka) → kabinet (zbraň) → omráčení → tělocvična → 1 patro s Jirkou Vyhořelým, 1 klíčem, 1 hádankou a 1 automatem → třída (ISIC) → klíče → útěk. Plus interakce, inventář, zdraví, peníze, checkpoint, UI, zvuky, menu, výhra. | **Hra je hratelná od začátku do konce.** Cíl: **za 1–2 měsíce** od startu (ambiciózní, viz [GAMEPLAY.md](GAMEPLAY.md), kapitola 7). | – |
| **M4** | **Obsah** | Celá škola podle skutečnosti (všechna patra), **další učitelé** se schopnostmi, další hádanky a klíče, lepší textury, zvuky, „lekačky“, ladění obtížnosti. | Hra se dá dohrát od parku až po útěk. | – |
| **M5** | **Release** | Windows build, stránka a upload na itch.io (nástroj [butler](https://itch.io/docs/butler/)). | Hru si může stáhnout kdokoli. | – |

> ⚠️ **Po M3 nepřidáváme žádné nové systémy.** Od té doby jen obsah, ladění a opravy chyb. Nápady na nové systémy se zapíšou do seznamu níže a počkají.

### Až po M3 (parkoviště nápadů)

Tyhle věci jsou zajímavé, ale **před dokončením M3 je neděláme**:

- skeletální animace
- učitelé se zcela novou mechanikou, která nejde poskládat z toho, co umí stavový automat a schopnosti z M3 (další učitelé jako takoví patří do M4 jako obsah)
- level modelovaný v Blenderu (místo PNG mřížky)
- Dear ImGui debug UI ([ocornut/imgui](https://github.com/ocornut/imgui))

Nový nápad sem jen připište, nezačínejte ho programovat.

---

## 4. Struktura repozitáře

| Cesta | Co v ní je |
|---|---|
| `src/engine/` | okno, renderer, shadery, vstup, čas: nic specifického pro tuhle hru |
| `src/game/` | hráč, učitelé, mapa, předměty, pravidla hry |
| `src/main.cpp` | vstupní bod a herní smyčka |
| `assets/` | mapy pater (PNG), textury, zvuky, shadery |
| `external/` | knihovny přibalené do repa (glad, stb_image, miniaudio …) |
| `docs/` | plán, návody, zdroje, osobní zápisky |
| `scripts/` | pomocné skripty (`install-deps.sh`) |
| `CMakeLists.txt`, `CMakePresets.json` | popis buildu a presety `debug` / `release` |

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

Instalace: [SETUP.md](SETUP.md). Postup práce a pravidla kódu: [WORKFLOW.md](WORKFLOW.md). Týdenní plány: [TYDEN-1.md](TYDEN-1.md), [TYDEN-2.md](TYDEN-2.md). Dokumentace a tutoriály: [ZDROJE.md](ZDROJE.md).
