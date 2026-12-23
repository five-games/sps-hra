# Setup: co nainstalovat a jak

Tenhle návod tě provede od čistého počítače s **Fedorou** až po sestavený projekt. Postupuj **odshora dolů** a nic nepřeskakuj. Návod je ověřený pro **Fedoru 44 a 45**.

> 💡 **Jak číst příkazy:** Text v šedém rámečku je příkaz do **terminálu** (Konsole / GNOME Terminal). Zkopíruj ho, vlož (v terminálu `Ctrl+Shift+V`) a potvrď Enterem. Řádky začínající `#` jsou komentáře, ty se nespouštějí.

---

## 1. Co budeme potřebovat a proč

Než začneš instalovat, je dobré vědět, **co instaluješ**. C++ program neběží sám od sebe jako skript v Pythonu. Musí se nejdřív **přeložit** (zkompilovat) do spustitelného souboru, a na to potřebujeme několik nástrojů:

| Balíček | Co to je | K čemu ho potřebujeme |
|---|---|---|
| `gcc-c++` | **Překladač C++** (příkaz `g++`) | Přeloží náš `.cpp` kód do strojového kódu, kterému rozumí procesor. |
| `cmake` | **Build systém** | Popisuje, *z čeho* se program skládá a *jak* ho sestavit. Sám nepřekládá, jen vygeneruje pokyny pro Ninju. |
| `ninja-build` | **Spouštěč buildu** (příkaz `ninja`) | Podle pokynů od CMake rychle zavolá překladač na všechny soubory. |
| `git` | **Verzovací systém** | Pamatuje si historii všech změn a umožňuje nám pracovat ve dvou na stejném kódu. |
| `gh` | **GitHub CLI** | Práce s GitHubem z terminálu: přihlášení, pull requesty, issues. |
| `gdb` | **Debugger** | Umí zastavit běžící program a ukázat, co je v proměnných. Nejlepší nástroj na hledání chyb. |
| `SDL3-devel` | **Knihovna SDL3** (pro vývojáře) | Otevře okno, čte klávesnici a myš, měří čas. „-devel“ znamená, že obsahuje i hlavičkové soubory potřebné pro překlad. |
| `glm-devel` | **Knihovna glm** | Matematika pro 3D grafiku: vektory, matice, rotace. |
| `mesa-libGL-devel` | **OpenGL** (pro vývojáře) | Rozhraní, přes které mluvíme s grafickou kartou. |
| `libasan` | **AddressSanitizer** | Hlídá chyby v práci s pamětí (čtení mimo pole, použití smazané paměti…). Bez něj nejde sestavit debug verze. |
| `clang-tools-extra` | **clang-format a clangd** | `clang-format` automaticky naformátuje kód. `clangd` pomáhá editoru rozumět C++ (napovídání, podtrhávání chyb). |
| `glx-utils` | **glxinfo** | Malý pomocník: ukáže, jakou verzi OpenGL tvoje grafická karta umí. Hodí se při problémech. |

Pojmy jako *překladač*, *linker* nebo *hlavičkový soubor* jsou vysvětlené ve [SLOVNICEK.md](SLOVNICEK.md).

---

## 2. Instalace balíčků

> ⚡ **Rychlá cesta:** v naklonovaném repu (kapitola 3) stačí spustit `./scripts/install-deps.sh`. Skript nainstaluje přesně balíčky z tabulky výš a na konci ověří, že všechno funguje. Níž je stejný postup ručně, ať víš, co skript dělá.

Celé to nainstaluje jeden příkaz. `sudo` znamená „spusť jako správce“, takže se tě zeptá na heslo. Při psaní hesla se nic nezobrazuje, to je normální.

```bash
sudo dnf install gcc-c++ cmake ninja-build git gh gdb SDL3-devel glm-devel mesa-libGL-devel libasan clang-tools-extra glx-utils
```

`dnf` se zeptá `Is this ok [y/N]:`. Napiš `y` a dej Enter.

### Kontrola, že všechno je

Spusť tyhle příkazy. Každý by měl vypsat verzi, ne chybu `command not found`:

```bash
g++ --version
cmake --version
ninja --version
git --version
gh --version
gdb --version
clang-format --version
clangd --version
```

Knihovny nemají vlastní příkaz, jejich instalaci ověříš takhle (pro každou musí vypsat verzi, ne `není nainstalován`):

```bash
rpm -q SDL3-devel glm-devel mesa-libGL-devel libasan
```

A nakonec, umí tvoje grafika OpenGL 3.3?

```bash
glxinfo -B | grep -i "core profile version"
```

Mělo by to vypsat číslo **3.3 nebo vyšší** (typicky 4.6). Pokud ne, napiš do týmu, řešíme ovladače.

---

## 3. Git a GitHub

### 3.1 Představ se gitu

Git u každého commitu (uložené změny) zapisuje, kdo ho udělal. Nastav to jednou na celý počítač, se svým jménem a e-mailem, který máš na GitHubu:

```bash
git config --global user.name "Jméno Příjmení"
git config --global user.email "tvuj@email.cz"
git config --global init.defaultBranch main
```

### 3.2 Přihlas se ke GitHubu

```bash
gh auth login
```

Odpověz na otázky: **GitHub.com** → **HTTPS** → **Yes** (přihlásit git) → **Login with a web browser**. Ukáže se kód, ten vložíš v prohlížeči.

Pak nastav, aby git používal přihlášení z `gh` (aby se tě git pořád neptal na heslo):

```bash
gh auth setup-git
```

Kontrola:

```bash
gh auth status
```

### 3.3 Stáhni si repozitář

Vyber si složku, kde budeš mít projekty (např. `~/projekty`), a stáhni (naklonuj) repo:

```bash
mkdir -p ~/projekty
cd ~/projekty
gh repo clone five-games/sps-hra
cd sps-hra
```

Teď máš celý projekt u sebe ve složce `~/projekty/sps-hra`.

---

## 4. Editor

Kód se dá psát v čemkoli, ale dobrý editor ti hodně pomůže: podtrhne chybu dřív, než spustíš build, napoví názvy funkcí a umí skočit na definici.

Každý z nás používá jiný editor a obojí funguje. Důležité je jen, aby editor rozuměl našemu CMake projektu.

### Možnost A: CLion (Jonda)

[**CLion**](https://www.jetbrains.com/clion/) od JetBrains je IDE pro C++, pro nekomerční použití zdarma. Projekt otevřeš přes `File → Open…` a výběr složky `sps-hra`. CLion pak sám načte `CMakePresets.json`, takže v něm uvidíš profily `debug` a `release`. Build, spuštění i debugger fungují bez další konfigurace.

### Možnost B: VS Code + clangd

**1. Instalace VS Code.** Microsoft má pro Fedoru oficiální balíčkový repozitář. Postupuj podle sekce *„RHEL, Fedora, and CentOS-based distributions“* v [oficiálním návodu](https://code.visualstudio.com/docs/setup/linux). Po přidání repozitáře se VS Code nainstaluje příkazem:

```bash
sudo dnf install --refresh code
```

**2. Rozšíření.** Ve VS Code otevři panel Extensions (`Ctrl+Shift+X`) a nainstaluj:

| Rozšíření | K čemu |
|---|---|
| [**clangd**](https://marketplace.visualstudio.com/items?itemName=llvm-vs-code-extensions.vscode-clangd) (od LLVM) | Editor rozumí C++: napovídá, podtrhává chyby, skočí na definici (`F12`). |
| [**CMake Tools**](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools) (od Microsoftu) | Tlačítka pro build, spuštění a debugování. Umí číst naše CMake presety. |

**3. Otevření projektu.** Ve VS Code `File → Open Folder…` a vyber složku `sps-hra` (celou, ne jen `src`).

**4. Jak clangd ví, jak se projekt překládá?** CMake při buildu vytvoří soubor `compile_commands.json`, seznam všech souborů a přepínačů překladače. clangd ho hledá v nadřazených složkách a ve složce `build/` ([dokumentace](https://clangd.llvm.org/installation)). Naše presety ale stavějí do `build/debug/`, proto je v repu malý konfigurační soubor `.clangd`, který clangd řekne, kde hledat (`CompilationDatabase: build/debug`). Dokud jednou nesestavíš projekt, **bude clangd ukazovat chyby i tam, kde nejsou**. To je normální.

### Další možnosti

- **Neovim / Vim + clangd** jen pro ty, kdo už Vim umí. Na učení C++ je lepší neřešit zároveň i učení editoru.

---

## 5. První build

Build má dva kroky:

```bash
# 1) Konfigurace: CMake najde knihovny a připraví build do složky build/debug
cmake --preset debug

# 2) Build: Ninja přeloží všechny soubory a slinkuje program
cmake --build --preset debug
```

Konfiguraci stačí spustit jednou (a znovu, když se změní `CMakeLists.txt`). Build spouštíš po každé změně kódu a přeloží se jen to, co se změnilo.

Program se pak spustí takhle:

```bash
./build/debug/sps-hra
```

Mělo by se otevřít okno s točícím se barevným trojúhelníkem a FPS v titulku. ESC hru ukončí. Release verze je stejně, jen s `release` místo `debug` (`./build/release/sps-hra`).

> 🆕 **Přidal jsi nový `.cpp` soubor** (třeba `Camera.cpp`)? Musíš ho připsat do `add_executable` v `CMakeLists.txt`, jinak linker hlásí `undefined reference`. Po změně `CMakeLists.txt` stačí zase `cmake --build --preset debug`, CMake se přenastaví sám.

Ve VS Code s CMake Tools: dole ve stavovém řádku vyber **preset `debug`** a pak `F7` (build) nebo `Shift+F5` (spustit bez debuggeru).

### Debug vs. release

| | `debug` | `release` |
|---|---|---|
| Rychlost | pomalejší | rychlá |
| Hlídání chyb | **AddressSanitizer + varování** | žádné |
| Debugger | funguje dobře | skoro nepoužitelný |
| Kdy | **vždycky při vývoji** | jen pro zkoušku výkonu a pro vydání hry |

---

## 6. glad (už hotové, jen pro případ přegenerování)

glad je v repu od issue #2 a **nic s ním dělat nemusíš**. Tahle kapitola je tu pro případ, že bychom ho jednou potřebovali vygenerovat znovu (třeba s jiným rozšířením).

**glad** je malý vygenerovaný kód, který po startu programu „najde“ všechny OpenGL funkce v ovladači grafické karty. Neinstaluje se přes `dnf`. Vygeneruje se na webu a výsledek se uloží přímo do repa:

1. Otevři [gen.glad.sh](https://gen.glad.sh/).
2. Generator: **C/C++**. API: **gl** verze **3.3**, profil **Core**. Ostatní API nech prázdné.
3. Rozšíření nejsou potřeba. Volbu *loader* nezapínej: funkce budeme načítat přes `SDL_GL_GetProcAddress` ze SDL.
4. Stáhni zip a rozbal do `external/glad/`. Měly by tam být soubory `include/glad/gl.h`, `include/KHR/khrplatform.h` a `src/gl.c`.
5. Do PR napiš, s jakým nastavením jsi glad generoval, aby se dal kdykoli vygenerovat znovu stejně.

Jak se glad používá společně se SDL, ukazuje [glad wiki – C](https://github.com/Dav1dde/glad/wiki/C).

---

## 7. Když něco nefunguje

| Chyba | Příčina | Řešení |
|---|---|---|
| `command not found: cmake` (nebo `ninja`, `g++` …) | Balíček není nainstalovaný. | Znovu spusť instalaci z kroku 2. |
| CMake: `Could not find a package configuration file provided by "SDL3"` | Chybí `SDL3-devel`. | `sudo dnf install SDL3-devel` |
| CMake: totéž, ale s `"glm"` | Chybí `glm-devel`. | `sudo dnf install glm-devel` |
| Linker: `cannot find … libasan` nebo podobné s `asan` | Chybí runtime AddressSanitizeru. | `sudo dnf install libasan` |
| Program spadne s velkým výpisem `ERROR: AddressSanitizer: …` | **To není chyba setupu, to je chyba v kódu!** ASan ti právě ukázal, kde je. | Přečti první řádky výpisu: je tam typ chyby a soubor:řádek. Viz [ZDROJE.md](ZDROJE.md), sekce Kompilátor a ladění. |
| Editor všude podtrhává `#include <SDL3/SDL.h>` | clangd ještě nemá `compile_commands.json`. | Jednou sestav projekt (krok 5) a restartuj editor. |
| Po zavření okna ASan vypíše `ERROR: LeakSanitizer: detected memory leaks` a program skončí s kódem 1 | Únik paměti **v ovladači grafiky**, ne v našem kódu (issue #18). | Ověř, že únik není náš: `./build/debug/sps-hra 2>&1 \| grep sps-hra/src`. Když nic nevypíše, je to ovladač. Celý stack trace: `ASAN_OPTIONS=fast_unwind_on_malloc=0 ./build/debug/sps-hra`. |
| Nejde vytvořit OpenGL kontext | Grafika neumí 3.3, nebo chybí ovladač. | `glxinfo -B` a napiš do týmu. |
| `git push` chce heslo | Git nepoužívá přihlášení z `gh`. | `gh auth setup-git` |

Nevíš si rady? Zkopíruj **celou** chybovou hlášku (ne screenshot) a pošli ji tomu druhému. Většinou je odpověď přímo v ní.
