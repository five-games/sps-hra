# Jak pracujeme

Tenhle dokument popisuje **přesný postup**, jak se úloha dostane od zadání až do hotové hry, a **pravidla, jak psát kód**. Na začátku to vypadá jako hodně kroků, ale po druhém, třetím PR to půjde samo.

Neznámá slova (branch, commit, PR, CI…) jsou vysvětlená ve [SLOVNICEK.md](SLOVNICEK.md).

---

## 1. Velký obrázek

```
  ISSUE            BRANCH              PULL REQUEST            MAIN
 ┌──────┐   ┌──────────────────┐   ┌──────────────────┐   ┌─────────┐
 │ #4   │──▶│ feature/4-okno   │──▶│ PR „Okno + GL“   │──▶│ hotový  │
 │ Okno │   │ commit, commit,  │   │ CI ✅ + review ✅ │   │ kód     │
 └──────┘   │ commit …         │   └──────────────────┘   └─────────┘
            └──────────────────┘
  co udělat    kde to dělám           kontrola druhým       kam to patří
```

- **`main`** je hlavní větev. Je v ní vždycky **funkční kód**, který jde sestavit. Nikdo do ní necommituje přímo.
- Každá úloha (**issue**) se dělá ve vlastní **větvi** (branch). Tam si můžeš dělat, co chceš, rozbít to, zkoušet. `main` to neovlivní.
- Když je úloha hotová, otevřeš **pull request (PR)**: „prosím, vezměte moje změny do `main`“.
- Na PR automaticky proběhne **CI**, tedy kontrola, že se projekt sestaví. Druhý z nás udělá **review**, tedy přečte kód a okomentuje ho.
- Až je CI zelené a review schválené, PR se **mergne** do `main`.

Tomuhle postupu se říká [GitHub flow](https://docs.github.com/en/get-started/using-github/github-flow).

---

## 2. Krok za krokem

Příklad: dělám issue **#4 Okno + OpenGL kontext**.

### Krok 0: Vezmi si úlohu

1. Na GitHubu otevři **Projects → sps-hra** a najdi issue, které je přiřazené tobě a které **nic neblokuje** (všechna issues v „Blokováno“ jsou hotová).
2. Přesuň ho do sloupce **In Progress**.
3. Přečti si celé issue, hlavně **Hotovo když** a **📚 Dokumentace**.

### Krok 1: Stáhni si aktuální `main`

```bash
cd ~/projekty/sps-hra
git switch main      # přepni se na hlavní větev
git pull             # stáhni, co mezitím přibylo na GitHubu
```

### Krok 2: Vytvoř větev

```bash
git switch -c feature/4-okno
```

Název větve: **`typ/cislo-issue-kratky-popis`**, malými písmeny, bez diakritiky, pomlčky místo mezer.

| Typ | Kdy | Příklad |
|---|---|---|
| `feature/` | nová funkce | `feature/7-shader` |
| `fix/` | oprava chyby | `fix/12-pad-pri-esc` |
| `docs/` | jen dokumentace | `docs/zapisky-delta-time` |
| `build/` | CMake, CI, nástroje | `build/2-cmake-presety` |

### Krok 3: Pracuj po malých krocích

- **Sestavuj často** (`cmake --build --preset debug`), klidně po každých pár řádcích. Deset chyb najednou se opravuje mnohem hůř než jedna.
- **Spouštěj debug build**: AddressSanitizer odhalí chyby v paměti hned.
- Kdykoli se podívej, co jsi změnil:

```bash
git status           # které soubory se změnily
git diff             # co přesně se v nich změnilo
```

### Krok 4: Commituj

Commit je **uložený stav** s popisem. Dělej ho pokaždé, když máš malý kus hotový a **jde to sestavit**, třeba „okno se otevře“, pak „přidán glad“, pak „úklid na konci“.

```bash
git add src/engine/Window.cpp src/engine/Window.h   # vyber soubory do commitu
git commit -m "Přidat otevření okna přes SDL3"
```

**Jak psát zprávu commitu:**

- česky, **krátká věta**, co commit udělá (do ~60 znaků): „Přidat…“, „Opravit…“, „Přesunout…“
- ✅ `Přidat výpis chyb kompilace shaderu`
- ✅ `Opravit dvojité smazání programu v move přiřazení`
- ❌ `oprava`, ❌ `asdf`, ❌ `hotovo`, ❌ `změny`
- Jestli je potřeba víc vysvětlit, nech prázdný řádek a pod něj napiš delší popis ([proč a jak psát zprávy commitů](https://cbea.ms/git-commit/)).

> ⚠️ Necommituj složku `build/` ani nic vygenerovaného. To hlídá `.gitignore` (issue #1). Než dáš `git add`, podívej se do `git status`, co přidáváš.

### Krok 5: Pushni větev na GitHub

```bash
git push -u origin feature/4-okno
```

`-u` stačí napoprvé, příště jen `git push`.

### Krok 6: Otevři pull request

Nejjednodušší je přes `gh`:

```bash
gh pr create --reviewer smoliicek
```

(Vítek dává jako reviewera `jonashubeny`.) Zeptá se na název a popis. Popis PR má obsahovat:

```markdown
Closes #4

## Co jsem udělal
- okno přes SDL3, OpenGL 3.3 core kontext, glad
- úklid v opačném pořadí

## Jak to vyzkoušet
cmake --build --preset debug && ./build/debug/sps-hra → otevře se tmavomodré okno

## Na co se podívat / čím si nejsem jistý
- nevím, jestli je dobře řešená chyba při vytváření kontextu
```

`Closes #4` zařídí, že se issue po mergi **samo zavře** ([jak to funguje](https://docs.github.com/en/issues/tracking-your-work-with-issues/using-issues/linking-a-pull-request-to-an-issue)). Na webu jde totéž: po pushi se na stránce repa objeví žluté tlačítko **Compare & pull request**.

> 💡 PR můžeš otevřít i **dřív, než je hotový**, jako **Draft** (`gh pr create --draft`). Hodí se, když se chceš zeptat „jdu správným směrem?“.

### Krok 7: Počkej na CI

Na stránce PR dole uvidíš kontrolu buildu:
- 🟡 běží
- ✅ prošlo
- ❌ selhalo: klikni na **Details**, najdi první chybu, oprav ji, commitni a pushni. CI se spustí znovu samo.

### Krok 8: Review a opravy

Druhý okomentuje kód. Na **každý komentář** reaguj:
- **opravíš** to: commit + push do stejné větve, PR se sám aktualizuje. Do komentáře napiš „opraveno v abc123“.
- nebo **vysvětlíš**, proč to tak je. Diskuse je v pořádku, review není zkouška.

Když reviewer klikne **Approve** a CI je zelené, můžeš mergovat.

### Krok 9: Merge

Merguje **autor PR**, až po schválení. Na stránce PR klikni **Squash and merge** a potom **Delete branch**.

*Squash* znamená, že se všechny commity z PR spojí do jednoho, takže historie `main` zůstane přehledná: jeden PR = jeden commit.

### Krok 10: Úklid

```bash
git switch main
git pull
git branch -D feature/4-okno    # smaž lokální větev, už není potřeba
```

(`-D` s velkým D je potřeba, protože po squashi git nepozná, že větev už je v `main`. Mazej ji až **po** mergi!)

V Projects se issue samo přesune do **Done**. A zpátky na krok 0. 🎉

---

## 3. Jak dělat review

Review je **nejlepší způsob, jak se něco naučit**, a to pro oba. Autor dostane zpětnou vazbu, reviewer musí cizímu kódu porozumět.

### Postup reviewera

1. Přečti si issue: co mělo být uděláno a co je v **Hotovo když**.
2. Stáhni si PR k sobě a **vyzkoušej ho**:
   ```bash
   gh pr checkout 12            # číslo PR
   cmake --build --preset debug
   ./build/debug/sps-hra
   ```
3. Na GitHubu v záložce **Files changed** projdi kód. Komentář k řádku přidáš kliknutím na **+** vedle čísla řádku.
4. Nakonec **Review changes** a vyber:
   - **Approve**: můžeme mergovat (drobnosti klidně zmíněné, ale neblokují),
   - **Request changes**: je tam něco, co se musí opravit,
   - **Comment**: jen otázky nebo poznámky.

### Na co se dívat (checklist)

- [ ] Dělá kód to, co říká issue? Jsou splněné body **Hotovo když**?
- [ ] Jde to sestavit bez varování? Běží to bez hlášek ASanu?
- [ ] **Paměť a prostředky:** uvolňuje se všechno, co se vytvořilo? Nic se neuvolní dvakrát? (RAII!)
- [ ] **Chyby:** co se stane, když soubor neexistuje nebo funkce SDL / OpenGL selže?
- [ ] **Srozumitelnost:** pochopíš kód bez vysvětlování? Jsou názvy výstižné?
- [ ] Dodržuje pravidla z kapitoly 4 níže?

### Dobrý vs. špatný komentář

| ❌ Nepomůže | ✅ Pomůže |
|---|---|
| „LGTM“ | „Vyzkoušel jsem, funguje. Jen ř. 42: `glDeleteProgram` se zavolá i když je `m_id == 0`. Neškodí to, ale stálo by za to zmínit v komentáři, proč je to OK.“ |
| „Tohle je špatně.“ | „Tady move konstruktor nenastaví `other.m_id` na 0, takže oba objekty smažou stejný program. Viz `std::exchange`.“ |
| „Přepiš to.“ | „Co kdyby `loadFile` vracela `std::optional<std::string>` místo prázdného stringu? Jinak nejde rozlišit prázdný soubor od chyby.“ |
| (nic) | „Proč `float` a ne `double` pro čas? Nejsem si jistý, jen se ptám.“ |

Dobrý komentář **ukazuje na konkrétní řádek, říká proč a ideálně navrhuje řešení.** Otázky jsou taky super komentáře.

> **Pro Vítka:** umíš C++ dobře, takže tvoje review je pro Jonáše hlavní zdroj učení. „LGTM“ nestačí. I když je kód v pořádku, napiš aspoň jednu věc, kterou by šlo udělat jinak, nebo jednu otázku „proč“.

Víc v dokumentaci GitHubu: [Reviewing proposed changes in a pull request](https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/reviewing-changes-in-pull-requests/reviewing-proposed-changes-in-a-pull-request).

---

## 4. Jak psát kód

### 4.1 Kde co je

| Složka | Co tam patří | Pravidlo |
|---|---|---|
| `src/engine/` | Obecné věci: okno, vstup, čas, shader, renderer | **Nesmí** includovat nic z `src/game/`. |
| `src/game/` | Věci specifické pro naši hru: hráč, učitelé, mapa, předměty, pravidla | Smí používat `engine`. |
| `assets/` | Shadery (`assets/shaders/`), mapy, textury, zvuky | Žádný C++ kód. |
| `external/` | Cizí knihovny vložené do repa (glad, stb_image …) | **Neupravujeme.** |

Každá třída má **dva soubory se stejným jménem**: `Shader.h` (deklarace: *co* třída umí) a `Shader.cpp` (definice: *jak* to dělá). Hlavičkový soubor začíná řádkem `#pragma once`, který zabrání tomu, aby se vložil dvakrát ([proč](https://www.learncpp.com/cpp-tutorial/header-guards/)).

### 4.2 Pojmenování

*Tohle je návrh. Pokud se dohodneme jinak, změníme to tady.*

| Co | Styl | Příklad |
|---|---|---|
| Třídy, struktury, `enum class` | `PascalCase` | `Shader`, `GameLoop`, `Tile` |
| Funkce a metody | `camelCase` | `loadFromFile()`, `update()` |
| Proměnné a parametry | `camelCase` | `deltaTime`, `windowWidth` |
| Členské proměnné třídy | `m_` + `camelCase` | `m_programId`, `m_window` |
| Konstanty (`constexpr`) | `UPPER_SNAKE_CASE` | `MAX_AMMO`, `TILE_SIZE` |
| Jmenné prostory | malými | `engine`, `game` |
| Soubory | jako třída | `Shader.h`, `Shader.cpp` |

**Názvy v kódu píšeme anglicky** (`loadMap`, ne `nactiMapu`), protože knihovny, dokumentace i chybové hlášky jsou anglicky. **Komentáře klidně česky.**

### 4.3 Formátování

Formátování neřešíme ručně, dělá ho **clang-format** podle souboru `.clang-format` v repu (issue #1). Ve VS Code zapni **Format On Save** (`Ctrl+,` → hledej *format on save* → zaškrtni). Při každém uložení se soubor naformátuje sám a v review se pak nehádáme o mezery.

### 4.4 Pravidla C++

Tohle jsou pravidla, která nám ušetří nejvíc hledání chyb:

1. **Žádné ruční `new` a `delete`.** Objekty dávej na zásobník (obyčejné proměnné), do `std::vector`, nebo do `std::unique_ptr`. Co vlastní prostředek (okno, shader, buffer), to ho **samo uvolní v destruktoru** (RAII).
2. **Kontroluj chyby.** Většina funkcí SDL vrací `false` / `nullptr`, když selžou. Vždy to zkontroluj a vypiš `SDL_GetError()`. U shaderů čti log kompilace.
3. **Inicializuj všechny proměnné.** `int count = 0;`, ne `int count;`.
4. **`const` všude, kde to jde.** Parametry, které funkce nemění, metody, které nemění objekt.
5. **Žádné globální proměnné** (kromě `constexpr` konstant). Data patří do tříd.
6. **`enum class`** místo obyčejného `enum` a místo „magických čísel“.
7. **`using namespace std;` nikdy v hlavičkovém souboru.**
8. **Varování překladače jsou chyby.** Když build vypíše `warning`, oprav to, i když to „funguje“.
9. **Malé funkce.** Když funkce nepřeleze obrazovku, je to dobré znamení. Když potřebuje komentář „teď se dělá X“, nejspíš by X měla být vlastní funkce.
10. **Komentář říká *proč*, ne *co*.** `// smažeme shader až po slinkování, OpenGL ho do té doby potřebuje` je užitečné. `// zvýší i o 1` ne.

### 4.5 Učení a cizí kód

- **Kód z tutoriálu je v pořádku, když mu rozumíš.** Rozumíš mu, když ho umíš v review vysvětlit řádek po řádku. Když z něčeho vycházíš, dej odkaz do komentáře nebo do popisu PR.
- **AI (ChatGPT, Claude…) používej jako učitele, ne jako autora.** Ptej se „proč tohle padá?“ nebo „co dělá `glVertexAttribPointer`?“. Kód ale piš sám, tenhle projekt je o tom, abychom se to naučili.
- **Zaseknutý víc než ~30 minut?** Napiš tomu druhému. Popiš, co děláš, co čekáš, co se děje místo toho, a přilož celou chybovou hlášku.
- **Co ses naučil, zapiš** do `docs/notes/` (viz [notes/README.md](notes/README.md)).

---

## 5. Když se něco pokazí

| Situace | Co udělat |
|---|---|
| **Chci zahodit změny v souboru** (ještě necommitnuté) | `git restore cesta/k/souboru` ⚠️ změny jsou nenávratně pryč |
| **Chci se přepnout na jinou větev, ale mám rozdělanou práci** | `git stash`, přepni se, vrať se zpět, `git stash pop` |
| **Omylem jsem začal dělat na `main`** (ještě necommitnuto) | `git switch -c feature/x-nazev`, změny se přenesou do nové větve |
| **Omylem jsem commitnul do `main`** (ještě nepushnuto) | Napiš tomu druhému, vyřešíme spolu. Nic nemaž! |
| **V PR je konflikt** (oba jsme měnili stejné řádky) | `git switch moje-vetev`, `git fetch origin`, `git merge origin/main`. Git označí konfliktní místa značkami `<<<<<<<` / `=======` / `>>>>>>>`. Uprav je tak, jak to má být, smaž značky, `git add`, `git commit`, `git push`. Podrobně: [Resolving a merge conflict](https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/addressing-merge-conflicts/resolving-a-merge-conflict-using-the-command-line) |
| **CI je červené a nevím proč** | Details → najdi **první** řádek s `error`. Zkus stejný příkaz lokálně. |
| **Nevím, v jakém stavu je repo** | `git status`, ten vždycky poradí i další krok. |

Na učení gitu: kniha [Pro Git v češtině](https://git-scm.com/book/cs/v2) (kapitoly 2 a 3) a interaktivní hra [Learn Git Branching](https://learngitbranching.js.org/).
