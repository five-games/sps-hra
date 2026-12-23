# Slovníček pojmů

Vysvětlení slov, která se v projektu pořád opakují. Řazeno podle témat. Když tu něco chybí, doplň to.

---

## C++ a překlad

**Zdrojový kód (`.cpp`)**: Text programu, který píšeme. Procesor mu nerozumí, musí se přeložit.

**Hlavičkový soubor (`.h`)**: Soubor s **deklaracemi**, tedy popisem, *co* existuje (třída `Shader` má metodu `use()`). Ostatní soubory ho vloží přes `#include`, aby věděly, co můžou používat. Samotný kód funkcí je v `.cpp`. → [learncpp: Header files](https://www.learncpp.com/cpp-tutorial/header-files/)

**Překladač / kompilátor (compiler)**: Program (u nás `g++`), který přeloží jeden `.cpp` soubor na **objektový soubor** (`.o`) se strojovým kódem.

**Linker**: Spojí všechny objektové soubory a knihovny (SDL3, OpenGL…) do jednoho **spustitelného souboru**. Chyba `undefined reference to …` je chyba linkeru: něco je deklarované, ale nikde to není definované nebo připojené. → [learncpp: Compiler, linker, libraries](https://www.learncpp.com/cpp-tutorial/introduction-to-the-compiler-linker-and-libraries/)

**Knihovna (library)**: Hotový kód, který někdo napsal a my ho používáme (SDL3, glm, stb_image). Nemusíme psát vlastní otevírání oken pro každý systém.

**Header-only / single-header knihovna**: Knihovna, která je celá v jednom `.h` souboru (glm, stb_image, miniaudio). Stačí ji vložit do projektu.

**Standard C++ (C++20)**: Verze jazyka. Novější verze přidávají nové možnosti. My používáme C++20.

**Zásobník vs. halda (stack vs. heap)**: Proměnné ve funkci žijí na **zásobníku** a samy zmizí na konci bloku `{ }`. Na **haldě** žije to, co alokujeme dynamicky (`new`, `std::vector` uvnitř), a někdo to musí uvolnit.

**RAII** (*Resource Acquisition Is Initialization*): Hlavní myšlenka C++: **objekt vlastní prostředek** (paměť, soubor, okno, OpenGL shader). Konstruktor ho získá, destruktor ho uvolní. Na nic se nezapomene. → [cppreference: RAII](https://en.cppreference.com/w/cpp/language/raii)

**Konstruktor / destruktor**: Speciální metody třídy. Konstruktor se zavolá při vzniku objektu, destruktor (`~Shader()`) při jeho zániku.

**Kopírování vs. přesun (copy vs. move)**: **Kopie** vytvoří druhý nezávislý objekt se stejným obsahem. **Přesun** předá vlastnictví a původní objekt zůstane „prázdný“. U věcí jako OpenGL shader dává smysl jen přesun.

**Rule of three / five / zero**: Pravidlo: když třída potřebuje vlastní destruktor, potřebuje si promyslet i kopírování a přesun (celkem 5 speciálních funkcí). Třída, která nic sama nevlastní, nepotřebuje žádnou (rule of zero). → [cppreference: Rule of three/five/zero](https://en.cppreference.com/w/cpp/language/rule_of_three)

**`std::unique_ptr`**: Chytrý ukazatel, **jediný vlastník** objektu. Když zanikne, objekt smaže. Nejde zkopírovat, jen přesunout.

**`const`**: „Tohle se nezmění.“ Překladač pohlídá, že to opravdu nezměníš.

**`enum class`**: Výčet pojmenovaných hodnot, např. `Tile::Wall`, `Tile::Floor`. Je bezpečnější než obyčejná čísla.

---

## Build

**Build**: Celý proces od zdrojového kódu ke spustitelnému programu (překlad + linkování).

**CMake**: Nástroj, kterému v souboru `CMakeLists.txt` popíšeme, z jakých souborů a knihoven se program skládá. CMake pak vygeneruje pokyny pro Ninju. Výhoda: stejný popis funguje na Linuxu i Windows.

**Ninja**: Rychlý nástroj, který podle pokynů od CMake skutečně spouští překladač. Přeloží jen soubory, které se změnily.

**Preset (CMake preset)**: Pojmenovaná sada nastavení v `CMakePresets.json` (např. `debug`, `release`), díky které stačí `cmake --preset debug` a nemusíš si pamatovat dlouhé příkazy.

**Debug / release build**: **Debug** je pomalejší, ale obsahuje informace pro debugger a kontroly (ASan). **Release** je optimalizovaný a rychlý, ale chyby se v něm hledají špatně.

**Varování (warning)**: Překladač říká „tohle je podezřelé“. Program se sestaví, ale často jde o skutečnou chybu. Proto `-Wall -Wextra` a proto varování opravujeme.

**`compile_commands.json`**: Soubor od CMake se seznamem, jak se který soubor překládá. Čte ho editor (clangd), aby rozuměl projektu.

---

## Ladění

**Bug**: Chyba v programu.

**Debugger (gdb)**: Nástroj, který umí program **zastavit** na zvoleném řádku (**breakpoint**), ukázat hodnoty proměnných a krokovat řádek po řádku.

**AddressSanitizer (ASan)**: Kontrola zabudovaná do debug buildu. Když program sáhne do paměti, kam nemá (mimo pole, do už smazaného objektu, smaže něco dvakrát), **okamžitě ho zastaví a vypíše, kde se to stalo**.

**Segfault (Segmentation fault)**: Pád programu kvůli přístupu do zakázané paměti. Nejčastěji `nullptr` nebo smazaný objekt.

**Únik paměti (memory leak)**: Paměť, kterou jsme si vzali a nikdy nevrátili. ASan ji na konci programu nahlásí.

---

## Grafika

**GPU / grafická karta**: Specializovaný procesor na kreslení. Má vlastní paměť a vlastní programy (shadery).

**OpenGL**: Rozhraní (sada funkcí `gl…`), přes které náš program říká grafické kartě, co má kreslit. Používáme verzi **3.3 core**.

**Core profile**: „Moderní“ OpenGL bez starých funkcí. Všechno se kreslí přes shadery a buffery.

**OpenGL kontext**: „Spojení“ mezi naším programem a grafickou kartou, které patří k jednomu oknu. Bez něj nejde volat žádnou `gl…` funkci. Vytváří ho SDL.

**glad**: Vygenerovaný kód, který po vytvoření kontextu **najde adresy všech OpenGL funkcí** v ovladači. Bez něj by `glClear` a další nešly zavolat.

**SDL3**: Knihovna, která za nás řeší **okno, klávesnici, myš, čas** (a zvuk, ale na ten máme miniaudio) na Linuxu i Windows.

**glm**: Knihovna na matematiku pro grafiku: vektory (`glm::vec3`), matice (`glm::mat4`), rotace.

**Vrchol (vertex)**: Bod v prostoru s vlastnostmi (pozice, barva, souřadnice textury). Trojúhelník má tři vrcholy.

**VBO (Vertex Buffer Object)**: Kus paměti **na grafické kartě** s daty vrcholů. Jen bajty.

**VAO (Vertex Array Object)**: **Popis, jak číst data z VBO**: kde v bajtech je pozice, kde barva, z kterého bufferu. Při kreslení stačí VAO „zapnout“ (bind).

**Shader**: Malý program, který běží **na grafické kartě**. Píše se v jazyce **GLSL** (podobný C). **Vertex shader** se spustí pro každý vrchol a spočítá jeho pozici na obrazovce. **Fragment shader** se spustí pro každý pixel a spočítá jeho barvu.

**Shader program**: Vertex + fragment shader slinkované dohromady. Tohle „zapínáme“ před kreslením.

**Uniform**: Hodnota, kterou pošleme z C++ do shaderu a je stejná pro všechny vrcholy, třeba rotační matice nebo čas.

**Matice (4×4)**: Tabulka čísel, která umí posunout, otočit a zvětšit body. Kamera i rotace trojúhelníku jsou matice.

**Model, view, projection (MVP)**: Tři matice, kterými projde každý vrchol. **Model** umístí objekt do světa, **view** posune svět podle kamery, **projection** udělá perspektivu (vzdálené je menší). Ve shaderu se násobí `projection * view * model * pozice`.

**Perspektiva (perspektivní projekce)**: Vzdálené věci jsou menší, jako v reálném světě. Vytváří ji `glm::perspective` ze zorného úhlu, poměru stran okna a vzdáleností `near` a `far`.

**Poměr stran (aspect ratio)**: Šířka okna děleno výškou (640 / 480). Bez něj v projekci je obraz roztažený.

**Yaw a pitch**: Úhly natočení kamery. **Yaw** = doleva a doprava (vrtění hlavou „ne“), **pitch** = nahoru a dolů (kývání „ano“).

**Normalizace vektoru**: Zkrácení nebo prodloužení vektoru na délku 1, směr zůstane stejný. Díky ní není chůze šikmo rychlejší (`glm::normalize`).

**EBO (Element Buffer Object)**: Buffer s **indexy** vrcholů. Kostka má 8 rohů, ale 12 trojúhelníků. S indexy stačí každý roh uložit jednou a trojúhelníky jen říkají „vezmi vrchol 0, 1, 2“.

**Mesh**: Hotový tvar připravený ke kreslení: VAO + VBO (+ EBO) pohromadě. U nás třída `engine::Mesh`.

**Wireframe (drátový model)**: Kreslí se jen hrany trojúhelníků. Hodí se při ladění, je vidět, z čeho se scéna skládá (`glPolygonMode`).

**Framebuffer**: Plocha, do které se kreslí. Normálně je to okno. Můžeme si ale vytvořit vlastní, malý (320×240), kreslit do něj a pak ho roztáhnout. Tak vznikne PS2 look.

**Textura**: Obrázek nahraný na grafickou kartu a „nalepený“ na povrch (zeď, podlahu).

**`GL_NEAREST` vs. `GL_LINEAR`**: Způsob, jak se textura zvětšuje. **Nearest** = ostré čtverečky (pixel art, PS2). **Linear** = rozmazané přechody.

**Double buffering / swap**: Kreslíme do **zadního** bufferu, který není vidět, a když je snímek hotový, prohodíme ho s **předním** (`SDL_GL_SwapWindow`). Díky tomu obraz nebliká.

**Vsync**: Prohození bufferů počká na obnovení monitoru (typicky 60× za sekundu). Bez vsync může hra běžet na stovkách FPS.

**Depth buffer (z-buffer)**: Pro každý pixel si pamatuje vzdálenost, aby bližší zeď zakryla vzdálenější, a ne naopak.

**Spotlight**: Světlo ve tvaru kužele, u nás baterka.

**Dithering**: Míchání omezeného počtu barev do vzoru teček, aby to z dálky vypadalo jako víc barev. Typické pro starou grafiku.

---

## Hra

**Herní smyčka (game loop)**: Nekonečný cyklus „zpracuj vstup → aktualizuj svět → vykresli“, který běží, dokud hráč hru nevypne.

**Snímek (frame)**: Jedna otočka herní smyčky, jeden obrázek na obrazovce.

**FPS (frames per second)**: Kolik snímků za sekundu hra stihne. Taky zkratka pro *first-person shooter* (střílečka z pohledu první osoby). Z kontextu je vždycky jasné, co se myslí.

**Delta time (`dt`)**: Čas, který uplynul od minulého snímku (v sekundách). Pohyb násobíme `dt`, aby hra běžela stejně rychle na pomalém i rychlém počítači.

**Fixed timestep**: Svět se aktualizuje vždy po stejném kroku (např. 1/60 s), bez ohledu na FPS. Stabilnější pro fyziku.

**Stavový automat (state machine)**: Objekt je vždy v jednom **stavu** (bloudí / slyší / pronásleduje / útočí) a podle událostí **přechází** do jiných. Takhle budou řízení učitelé (nepřátelé).

**Kolize**: Zjištění, jestli do sebe dvě věci narazily (hráč a zeď). U mřížky stačí zjistit, jestli je cílové políčko zeď.

**Klouzání po zdi (wall sliding)**: Když hráč jde šikmo do zdi, nezastaví se úplně, ale pokračuje podél ní. Dělá se tak, že se pohyb řeší po osách zvlášť.

**Head bob**: Jemné houpání kamery nahoru a dolů při chůzi, aby pohyb působil jako kroky.

**Vertical slice**: Malá, ale **kompletní** verze hry: všechny hlavní systémy fungují dohromady od začátku do konce, jen je málo obsahu.

**Asset**: Cokoli, co není kód: obrázky, zvuky, mapy, shadery, modely.

**Spawn**: Místo a okamžik, kdy se hráč (nebo učitel) objeví ve hře.

**Interakce**: Akce „použij věc před sebou“ (otevřít skříňku nebo dveře, sebrat předmět, použít automat), typicky na klávesu `E`.

**Inventář**: Seznam věcí, které hráč nese (baterka, zbraň, klíče, ISIC, peníze).

**UI / HUD**: Všechno, co se kreslí „přes“ hru a není součástí 3D světa: ukazatel zdraví, náboje, peníze, nápovědy. HUD (*heads-up display*) je ta část, která je vidět pořád během hraní.

**Skriptovaná událost**: Předem připravená situace, která se spustí na určitém místě nebo po určité akci (pískání, omráčení hráče, přesun do tělocvičny). Spouští ji **spouštěč** (*trigger*), u nás políčko na mapě.

**Billboard**: 2D obrázek ve 3D světě, který se vždycky natočí čelem k hráči. Levný způsob, jak zobrazit postavu bez 3D modelu.

**Checkpoint**: Uložené místo ve hře. Když hráč umře, pokračuje odsud, a ne od úplného začátku.

**Cooldown**: Doba, po kterou něco nejde znovu použít nebo kdy postava „odpočívá“. U nás třeba učitel, kterého hráč trefil, na chvíli nic nedělá.

**Mockup**: Obrázek, jak bude něco (např. UI) vypadat, nakreslený dřív, než se to začne programovat.

---

## Git a GitHub

**Git**: Program, který si pamatuje **historii všech změn** v projektu. Dá se kdykoli vrátit zpět a víc lidí může pracovat najednou.

**Repozitář (repo)**: Projekt pod gitem, se vší historií. Máme ho u sebe i na GitHubu.

**Commit**: Uložený stav projektu s popisem („Přidat okno“). Historie je řada commitů.

**Branch (větev)**: Samostatná linie commitů. Na větvi můžeš pracovat, aniž bys rozbil `main`.

**`main`**: Hlavní větev. Vždy funkční kód.

**Clone**: Stažení repozitáře z GitHubu k sobě.

**Push / pull**: **Push** pošle tvoje commity na GitHub, **pull** stáhne cizí commity k tobě.

**Merge**: Spojení změn z jedné větve do druhé.

**Konflikt**: Dva lidé změnili stejné řádky různě a git neví, která verze je správná. Musí rozhodnout člověk.

**Issue**: Úkol na GitHubu: co je potřeba udělat, kdo to dělá, kdy je hotovo.

**Pull request (PR)**: Žádost „prosím vezměte změny z mojí větve do `main`“. Na PR probíhá review a CI.

**Review**: Druhý člověk přečte změny, vyzkouší je a okomentuje, ještě než se dostanou do `main`.

**CI (Continuous Integration)**: Automatická kontrola na GitHubu (GitHub Actions), která na každém PR zkusí projekt sestavit. Zelená = OK, červená = něco je rozbité.

**Milník (milestone)**: Skupina issues s termínem, např. „Týden 1 – Základ“.

**Label**: Barevný štítek na issue (`engine`, `build`, `learning`…) pro rychlou orientaci.

**GitHub Projects**: Tabule s úkoly (Todo / In Progress / Done), kde vidíme, kdo na čem dělá.
