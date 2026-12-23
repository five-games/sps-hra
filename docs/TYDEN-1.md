# Týden 1: Základ (19. 12. – 28. 12. 2026)

**Cíl týdne:** postavit kostru, na které bude stát všechno ostatní.

Po tomhle týdnu umí náš program jedinou věc: otevře okno a v něm se **točí barevný trojúhelník**. Zní to málo, ale pod tím je skoro všechno, co hra potřebuje: build systém, okno, spojení s grafickou kartou, herní smyčka, měření času, ovládání a první shader. Na tom pak postavíme chodby, učitele i celou školu.

Milník na GitHubu: **Týden 1 – Základ**. Neznámé pojmy jsou ve [SLOVNICEK.md](SLOVNICEK.md).

---

## ✅ Definition of done (kdy je týden hotový)

Týden je hotový, když platí **všechno** z tohoto:

- [x] Oba sestavíme projekt na čistém klonu **jedním příkazem** (CMake preset).
- [x] Spustí se okno s **OpenGL 3.3 core** kontextem a v něm se **točí barevný trojúhelník**.
- [x] Rychlost otáčení nezávisí na FPS (používá **delta time**).
- [x] **FPS** se ukazuje v titulku okna.
- [ ] **ESC** ukončí hru čistě, bez pádu a bez chyb od AddressSanitizeru. *Skoro: ASan po zavření hlásí únik paměti z ovladače grafiky, ne z našeho kódu. Řeší #18.*
- [x] **Myš je zachycená** v okně (relative mouse mode).
- [x] **CI na PR je zelené.**

Výsledek týdne je na konci dokumentu.

---

## 0️⃣ Než začneš

1. Projdi celý **[SETUP.md](SETUP.md)**: nainstaluj balíčky, nastav git a GitHub, nainstaluj editor.
2. Přečti si **[WORKFLOW.md](WORKFLOW.md)**, hlavně kapitolu 2 (postup krok za krokem). Podle ní budeš dělat každé issue.
3. Přečti si **[PLAN.md](PLAN.md)** a **[GAMEPLAY.md](GAMEPLAY.md)**, abys věděl, kam celá hra míří.

---

## 👥 Rozdělení práce

### Vítek: build a infrastruktura, potom review

| Issue | Co | Labely | Čeká na |
|---|---|---|---|
| #1 | Kostra repa: `.gitignore`, `.clang-format`, složky `src/engine`, `src/game`, `assets/`, `external/` | build | – |
| #2 | CMake + `CMakePresets.json` (debug s `-Wall -Wextra` + ASan, release), SDL3 a glm přes `find_package`, glad v `external/` | build | #1 |
| #3 | GitHub Actions: build na každý PR ve Fedora kontejneru | build | #2 |
| #9 | *(konec týdne / začátek týdne 2)* Načtení mapy z PNG přes stb_image do 2D pole políček | gameplay | #2 |

Vítek začíná, protože **bez #2 nejde nic sestavit**. Pak dělá **review všech Jonášových PR**.

### Jonáš: engine

| Issue | Co | Labely | Čeká na |
|---|---|---|---|
| #4 | Okno + OpenGL 3.3 core kontext přes SDL3, načtení funkcí přes glad | engine, learning | #2 |
| #5 | Herní smyčka s delta time + FPS v titulku | engine, learning | #4 |
| #6 | Vstup: ESC ukončí, zachycení myši, WASD zatím jen výpis do konzole | engine | #5 |
| #7 | Třída `Shader`: načtení ze souboru, kompilace, výpis chyb, RAII (rule of five) | engine, learning | #4 |
| #8 | Barevný trojúhelník přes VBO/VAO, točí se pomocí delta time | engine, learning | #5, #7 |

**Co dělat, než bude #2 hotové:** čti zdroje k #4, #5 a #7 (odkazy jsou v issues) a klidně si zkoušej věci v **samostatném pokusném projektu** mimo repo. Rozjet okno poprvé „načisto“ je skvělý trénink.

### Pořadí (co na čem závisí)

Sloupec **Čeká na** v tabulkách výš říká, co musí být hotové dřív. Třeba #8 jde dělat, až jsou hotové **#5 i #7**. Na GitHubu je to u každého issue vidět jako „Blocked by“.

---

## 🧠 Co pochopit

Cílem týdne **není trojúhelník, ale pochopit tyhle čtyři věci**. U každé jsou otázky. Až na ně umíš odpovědět vlastními slovy, rozumíš tomu. Odpovědi si napiš do zápisku v `docs/notes/` (viz [notes/README.md](notes/README.md)).

### 1. Herní smyčka

Běžný program (třeba kalkulačka) **čeká**, až něco uděláš. Hra ale musí běžet pořád: Jirka Vyhořelý chodí a píská, i když se nehýbeš. Proto je celá hra **jedna velká smyčka**, která se točí, dokud ji hráč nevypne. Jedné otočce se říká **snímek** (frame) a každý snímek má tři kroky:

1. **Vstup**: zjisti, co hráč udělal od minulého snímku (stiskl klávesu, pohnul myší, zavřel okno). SDL to sbírá do fronty **událostí** a my je všechny vybereme.
2. **Update**: posuň svět dopředu. Pohni hráčem, učitelem, otoč trojúhelník…
3. **Render**: smaž obrazovku, nakresli všechno znovu a ukaž to (`SDL_GL_SwapWindow`).

**Otázky:**
- Proč se události zpracovávají ve `while` cyklu („dokud jsou nějaké ve frontě“), a ne jen jedna za snímek?
- Proč se každý snímek kreslí **celá** scéna znovu, a ne jen to, co se změnilo?
- Co se stane, když smyčka běží bez vsync? Kolik FPS ti to ukáže?

📖 [Game Loop – Game Programming Patterns](https://gameprogrammingpatterns.com/game-loop.html): čtivá kapitola, přečti celou.

### 2. Delta time

Představ si, že každý snímek otočíme trojúhelník o 1°. Počítač A zvládne 500 snímků za sekundu, počítač B jen 60. Na A se trojúhelník točí **osmkrát rychleji**! Ve hře by to znamenalo, že na rychlém počítači běháš osmkrát rychleji.

**Řešení:** každý snímek změříme, **kolik času uplynulo od minulého** (to je **delta time**, `dt`, třeba 0,016 s), a pohyb tím vynásobíme:

> nový úhel = starý úhel + (rychlost ve stupních **za sekundu**) × `dt`

Na rychlém počítači je `dt` malé a kroků je hodně, na pomalém je `dt` velké a kroků je málo. Za sekundu se trojúhelník otočí **stejně** na obou.

**Otázky:**
- Proč měřit čas jako celé číslo nanosekund (`SDL_GetTicksNS`, typ `Uint64`), a ne jako desetinné číslo sekund?
- Co se stane, když se hra na 2 sekundy zasekne (třeba v debuggeru) a `dt` je najednou 2? Proč je dobré `dt` omezit shora?
- Co je „fixed timestep“ a proč ho někdo vymyslel? (stačí pochopit myšlenku, zatím ho neděláme)

📖 [Fix Your Timestep! – Glenn Fiedler](https://gafferongames.com/post/fix_your_timestep/), [SDL_GetTicksNS](https://wiki.libsdl.org/SDL3/SDL_GetTicksNS)

### 3. RAII a rule of five u třídy `Shader`

Když v OpenGL vytvoříš shader program, grafická karta si ho pamatuje a dá ti jen jeho **číslo** (např. 3). Až ho nepotřebuješ, musíš ho smazat (`glDeleteProgram(3)`), jinak zabírá místo. Zapomenout na to je snadné.

**RAII** to řeší: zabalíme to číslo do třídy `Shader`. **Konstruktor** program vytvoří, **destruktor** ho smaže. A destruktor C++ zavolá **vždycky automaticky**, když objekt zanikne. Nejde zapomenout.

**Háček:** co když objekt `Shader` **zkopíruješ**? Pak máš dva objekty `a` a `b` a **oba drží stejné číslo programu**, třeba 3. Je to jako dva lidi s klíčkem od jedné šatní skříňky: každý si myslí, že je jeho.

Když zanikne `b`, smaže program 3. Jenže `a` ho pořád používá a až zanikne, smaže ho **podruhé**. 💥 Proto:

- **kopírování zakážeme**: program nejde rozumně „zkopírovat“,
- **přesun (move) povolíme**: číslo se předá novému objektu a starý si nechá 0, takže jeho destruktor nic nesmaže.

Tohle je **rule of five**: když třída potřebuje vlastní destruktor, musíš si promyslet i dalších 4 speciální funkce (copy konstruktor, copy přiřazení, move konstruktor, move přiřazení). Opak je **rule of zero**: třída, která nic sama nevlastní, nepotřebuje ani jednu z nich.

**Otázky:**
- Co by se stalo bez zákazu kopírování? Zkus to schválně a podívej se, co řekne AddressSanitizer nebo OpenGL.
- Proč by move konstruktor měl být `noexcept`?
- K čemu se hodí `std::exchange`?
- Šlo by místo vlastní třídy použít `std::unique_ptr` s vlastním deleterem? Proč to u čísla (`GLuint`) není úplně přímočaré?

📖 [RAII](https://en.cppreference.com/w/cpp/language/raii), [Rule of three/five/zero](https://en.cppreference.com/w/cpp/language/rule_of_three). Jednodušší úvod do přesunu je na [learncpp](https://www.learncpp.com/cpp-tutorial/introduction-to-smart-pointers-move-semantics/).

### 4. VBO vs. VAO

Abychom nakreslili trojúhelník, musí grafická karta dostat jeho **3 vrcholy** (každý s pozicí a barvou). Na to jsou dva objekty:

- **VBO (Vertex Buffer Object)**: **krabice s daty** v paměti grafické karty. Jsou v ní jen čísla za sebou: `x y z r g b x y z r g b …`. GPU zatím neví, co znamenají.
- **VAO (Vertex Array Object)**: **návod, jak krabici číst**: „první 3 čísla jsou pozice, další 3 barva, a pak to celé znovu pro další vrchol“. Zároveň si pamatuje, *ze které krabice* se čte.

Při kreslení pak stačí říct „použij tenhle VAO“ a nakreslit. VAO si pamatuje všechno ostatní. V OpenGL 3.3 core je VAO **povinné**: bez něj se nevykreslí nic. OpenGL přitom samo nic nevypíše, chybu uvidíš, jen když se na ni sám zeptáš (`glGetError`, viz [Debugging](https://learnopengl.com/In-Practice/Debugging)).

**Otázky:**
- Co přesně si uloží `glVertexAttribPointer` do právě zapnutého VAO?
- Co znamenají parametry `stride` (krok) a `offset` (posun)? Nakresli si to na papír pro naše data.
- Měly by VBO a VAO mít taky RAII třídu, jako `Shader`?

📖 [Hello Triangle – learnopengl.com](https://learnopengl.com/Getting-started/Hello-Triangle), [glVertexAttribPointer](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glVertexAttribPointer.xhtml)

---

> ⚠️ **learnopengl.com používá GLFW, my SDL3.** Část „vytvoř okno a kontext“ je u nás jiná: SDL_Init → SDL_GL_SetAttribute → SDL_CreateWindow → SDL_GL_CreateContext → gladLoadGL. Všechno od `glViewport` dál (shadery, buffery, kreslení) je ale **stejné**. Odpovídající SDL funkce najdeš v [ZDROJE.md](ZDROJE.md).

---

## 📅 Na konci týdne

- Projdeme spolu **Definition of done** nahoře a zaškrtneme, co je hotové.
- Každý ukáže **jeden zápisek** z `docs/notes/` a vysvětlí ho tomu druhému.
- Co nestihneme, přesuneme do týdne 2. To je v pořádku, plán je odhad, ne slib.
- Napíšeme `docs/TYDEN-2.md`.

---

## 📊 Výsledek týdne (stav k 23. 12. 2026)

| Issue | Co | Stav |
|---|---|---|
| #1, #2, #3 | Kostra repa, CMake + presety, CI | ✅ hotovo |
| #12 | Skript `scripts/install-deps.sh` (navíc, nebylo v plánu) | ✅ hotovo |
| #4 | Okno + OpenGL 3.3 core kontext | ✅ hotovo (PR #17) |
| #5 | Herní smyčka, delta time, FPS v titulku | ✅ hotovo (PR #19, #20) |
| #6 | Vstup: ESC, zachycená myš, WASD do konzole | ✅ hotovo (PR #22) |
| #7 | Třída `Shader` | ✅ hotovo (PR #21) |
| #8 | Barevný točící se trojúhelník | ✅ hotovo (PR #24) |
| #9 | Mapa z PNG | ⏳ rozpracované, pokračuje v týdnu 2 |
| #18 | Únik paměti z ovladače grafiky v ASan | ⏳ otevřené, pokračuje v týdnu 2 |

**Co zůstalo po #8** (přesunuto do #26): chybí `glDeleteVertexArrays`, FPS a `dt` měří dvoje různé stopky a v `processInput` je zbytečná podmínka.

**Zápisky z týdne 1:** [jonda-okno.md](notes/jonda-okno.md), [jonda-shadery.md](notes/jonda-shadery.md), [jonda-vbo-vao.md](notes/jonda-vbo-vao.md).

Pokračování: **[TYDEN-2.md](TYDEN-2.md)**.
