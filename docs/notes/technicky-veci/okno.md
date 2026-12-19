# Okno, SDL3 a OpenGL kontext (PR #17, issue #4)

Zápisek k tomu, jak funguje `engine::Window`: co dělá který řádek, co znamenají pojmy kolem SDL a OpenGL, jak řešíme chyby a C++ syntaxe, na které jsem se zasekl.

Kód: `src/engine/Window.h`, `src/engine/Window.cpp`, `src/main.cpp`.

---

## 1. O co jde

Program otevře okno, připojí k němu grafickou kartu (OpenGL 3.3 core), každý snímek ho vybarví tmavomodrou a zavře se po kliknutí na křížek. Je to základ, na kterém stojí všechno další kreslení.

---

## 2. Velký obrázek: od spuštění po kreslení

Kreslení je jako malování. Než můžeš malovat, musíš postupně připravit dílnu, rám, plátno a barvy:

```
 1. SDL_Init            → odemknout dílnu          (zapne SDL)
 2. SDL_GL_SetAttribute → objednat plátno          (jaké OpenGL chceme)
 3. SDL_CreateWindow    → pověsit prázdný rám      (okno)
 4. SDL_GL_CreateContext→ vložit plátno do rámu    (OpenGL kontext)
 5. gladLoadGL          → najít barvy a štětce     (adresy gl… funkcí)
 6. herní smyčka        → malovat pořád dokola
 7. úklid               → v opačném pořadí: kontext → okno → SDL_Quit
```

Každý krok potřebuje ten předchozí. Pořadí se nedá prohodit.

---

## 3. SDL3

**SDL** je knihovna, která za nás řeší věci, které jsou na každém systému jiné: okno, klávesnici, myš, gamepad, čas. Je to tlumočník mezi hrou a operačním systémem. Stejný kód pak funguje na Linuxu (X11 i Wayland) i na Windows.

### `SDL_Init`

```cpp
if (!SDL_Init(SDL_INIT_VIDEO)) { ... chyba ... }
```

- **Zapne vybrané části (subsystémy) SDL.** Než se zavolá, nejde vytvořit okno ani číst události.
- `SDL_INIT_VIDEO` zapne část na okna a grafiku. SDL se při tom připojí k zobrazovacímu systému (na Linuxu Wayland nebo X11) a zjistí, jaké máme monitory.
- Video automaticky zapne i **události** (`SDL_INIT_EVENTS`), takže funguje `SDL_PollEvent`.
- V SDL3 vrací **`bool`**: `true` = povedlo se, `false` = nepovedlo. (Ve starém SDL2 vracelo číslo, 0 = OK. Pozor na staré návody!)
- Když selže, důvod řekne `SDL_GetError()`.

Další subsystémy, které se dají zapnout (spojují se přes `|`):

| Příznak | Na co |
| --- | --- |
| `SDL_INIT_VIDEO` | okna, grafika (+ události) |
| `SDL_INIT_AUDIO` | zvuk (my ho nepoužijeme, máme miniaudio) |
| `SDL_INIT_GAMEPAD` | herní ovladače |
| `SDL_INIT_EVENTS` | jen fronta událostí |

Příklad: `SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)`.

### `SDL_Quit`

Vypne všechno, co `SDL_Init` zapnul. Volá se **jednou, úplně na konci**, až po zničení okna a kontextu.

### `SDL_GL_SetAttribute`

```cpp
SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
```

Objednávka, jaké OpenGL chceme. **Musí být PŘED `SDL_CreateWindow`**, jinak se nepoužije. Je to jako objednat rozměry plátna dřív, než se vyrobí rám.

| Atribut | Hodnota | Lidsky |
| --- | --- | --- |
| `MAJOR_VERSION` / `MINOR_VERSION` | 3 / 3 | OpenGL 3.3 |
| `PROFILE_MASK` | `CORE` | moderní OpenGL bez starých funkcí |
| `DOUBLEBUFFER` | 1 | dva obrazy (viz níže) |
| `DEPTH_SIZE` | 24 | hloubková paměť, 24 bitů na pixel |

### `SDL_CreateWindow`

```cpp
SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_OPENGL)
```

Vytvoří okno a vrátí **ukazatel** na něj (`SDL_Window*`). Když selže, vrátí `nullptr` (prázdný ukazatel). `SDL_WINDOW_OPENGL` říká, že se do okna bude kreslit přes OpenGL.

### Události: `SDL_PollEvent`

SDL sbírá všechno, co se stalo (klávesa, myš, křížek), do **fronty**, jako dopisy ve schránce. `SDL_PollEvent(&event)` vytáhne jeden dopis a vrátí `true`. Když je schránka prázdná, vrátí `false`. Proto je to ve `while`: vybereme všechno, co se nastřádalo.

`SDL_EVENT_QUIT` = uživatel chce zavřít okno (křížek, Alt+F4).

---

## 4. OpenGL, kontext a glad

**OpenGL** je sada funkcí `gl…`, kterými program říká **grafické kartě**, co má kreslit.

**OpenGL kontext** je „spojení“ grafické karty s jedním oknem. Drží celý stav OpenGL (jaká barva se maže, jaké textury jsou načtené…). Okno bez kontextu je **prázdný rám**. Kontext je **plátno v něm**. Bez kontextu nefunguje žádná `gl…` funkce.

**Core profile** je moderní OpenGL bez zastaralých funkcí (např. `glBegin`/`glEnd`). Všechno se kreslí přes shadery a buffery. Starší návody na internetu to často používají, tak pozor.

Kontext může mít i **vyšší** verzi, než jsme chtěli. U Vítka se vypíše `4.6 Core Profile`. To je v pořádku, 4.6 umí všechno co 3.3.

### Proč glad

OpenGL funkce **nejsou** normálně přilinkované v programu. Jsou v **ovladači grafické karty** a jejich adresy se musí zjistit **za běhu**, až když existuje kontext.

**glad je telefonní seznam**: `gladLoadGL` projde všechny `gl…` funkce a u ovladače si zjistí jejich adresy. Na hledání použije pomocníka od SDL:

```cpp
gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)
```

- `SDL_GL_GetProcAddress` umí najít jednu funkci podle jména („kde je `glClear`?“).
- Předáváme ji **bez závorek**: nevoláme ji, dáváme ji gladu, ať si ji volá sám.
- `(GLADloadfunc)` je přetypování, aby si typy SDL a gladu rozuměly.
- Vrátí `0` = nepovedlo se.

**Pořadí je povinné:** nejdřív kontext, potom glad. Bez gladu by první `gl…` volání skočilo do prázdna a program by spadl (segfault).

---

## 5. Herní smyčka

```cpp
while (!window.shouldClose()) {
    window.pollEvents();                                   // 1. co hráč udělal?
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);    // 2. smaž obraz
    window.swapBuffers();                                  // 3. ukaž ho
}
```

Každá hra je v jádru tohle: **vstup → aktualizace → kreslení → zobrazit**, pořád dokola. Jedné otočce se říká **snímek (frame)**. Později sem přibude pohyb hráče, kreslení mapy atd.

- `glClearColor(0.05f, 0.05f, 0.12f, 1.0f)` se volá **jednou** před smyčkou. Nastaví barvu na mazání (červená, zelená, modrá, průhlednost; hodnoty 0.0 až 1.0). OpenGL si ji pamatuje.
- `glClear(...)` smaže obraz. `GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT` = barvu i hloubku zároveň (`|` spojí volby).

### Double buffering a swap

Program má **dva obrazy**: do **zadního** kreslí potajmu, **přední** je vidět. Když je snímek hotový, `SDL_GL_SwapWindow` je prohodí. Díky tomu nikdy nevidíš napůl nakreslený obraz a nic nebliká.

### Vsync

```cpp
SDL_GL_SetSwapInterval(1);
```

Prohození počká na obnovení monitoru (typicky 60× za sekundu). Bez vsync by hra kreslila třeba tisíce snímků za sekundu, zbytečně by topila grafikou a obraz by se trhal (tearing). Když vsync nejde zapnout, jen to vypíšeme (`SDL_Log`) a pokračujeme. Hra funguje i bez něj.

### Depth buffer

Ke každému pixelu si pamatuje, **jak daleko** je to, co je na něm nakreslené. Ve 3D díky tomu bližší zeď zakryje vzdálenější. Teď se ještě nepoužívá, ale pro FPS bude potřeba.

---

## 6. Chyby

### 6.1 Kdy chyba vznikne

| Kdy | Kdo ji hlásí | Příklad | Jak poznám |
| --- | --- | --- | --- |
| **při překladu** | kompilátor (`g++`) | překlep, chybí `;`, zakázaná kopie (`= delete`) | `error:` u konkrétního řádku |
| **při linkování** | linker | funkce je deklarovaná v `.h`, ale chybí v `.cpp` nebo v `CMakeLists.txt` | `undefined reference to …` |
| **za běhu** | náš kód (výjimka) | okno nejde vytvořit | naše hláška `Chyba: …` |
| **za běhu, pád** | systém | přístup na `nullptr` | `Segmentation fault` |
| **za běhu, debug** | AddressSanitizer | únik paměti, sáhnutí mimo pole | dlouhý výpis od ASanu |

Čím dřív chyba vznikne, tím líp. Chyba při překladu se nedá přehlédnout.

### 6.2 Jak hlásí chyby SDL a glad

Knihovny v C neumí výjimky. Chybu hlásí **návratovou hodnotou**:

| Funkce | Úspěch | Chyba |
| --- | --- | --- |
| `SDL_Init`, `SDL_GL_SetSwapInterval` | `true` | `false` |
| `SDL_CreateWindow`, `SDL_GL_CreateContext` | ukazatel | `nullptr` |
| `gladLoadGL` | číslo ≠ 0 | `0` |

Důvod chyby u SDL vrátí `SDL_GetError()` jako text. **Musí se zavolat hned**, protože další SDL funkce ho může přepsat.

Proto se po každém kroku, který může selhat, opakuje stejný vzor:

```cpp
NECO_UDELEJ();
if (!POVEDLO_SE) {
    throw std::runtime_error("popis: " + duvod);
}
```

### 6.3 Výjimky v C++ (`throw`, `try`, `catch`)

Náš kód převádí chyby z SDL na **výjimky**:

```cpp
// Window.cpp: něco se pokazilo
throw std::runtime_error(std::string("Nejde vytvorit okno: ") + SDL_GetError());

// main.cpp: chytíme to
try {
    engine::Window window("sps-hra", 640, 480);
    ...
} catch (const std::exception& e) {
    std::cerr << "Chyba: " << e.what() << "\n";
    return 1;
}
```

Analogie: **trapéz se sítí**. `try` = akrobat skáče, `throw` = spadne, `catch` = síť ho chytí. Bez `catch` by program spadl s nečitelnou hláškou (`terminate called after throwing…`).

Když se hodí výjimka, funkce **okamžitě končí** a chyba letí nahoru, dokud ji někdo nechytí. Cestou se **samo uklidí** všechno, co už vzniklo (viz RAII níže).

### 6.4 Typy výjimek ze standardní knihovny

Všechny standardní výjimky mají společného předka `std::exception`. Proto `catch (const std::exception& e)` chytí **jakoukoli** z nich. Každá má `e.what()`, které vrátí text chyby.

```
std::exception
├── std::runtime_error       chyba, kterou nejde předem odhalit v kódu (soubor chybí, okno nejde vytvořit)
│   ├── std::range_error
│   ├── std::overflow_error
│   └── std::system_error    chyba od operačního systému (má kód chyby)
├── std::logic_error         chyba v logice programu, programátor ji mohl zabránit
│   ├── std::invalid_argument   špatný argument (např. záporná šířka)
│   ├── std::out_of_range       index mimo rozsah (vector.at(100) u vectoru s 5 prvky)
│   └── std::length_error
├── std::bad_alloc           nedostatek paměti (new selhal)
└── … a další
```

**Kterou použít:**

- `std::runtime_error`: něco venku se nepovedlo (SDL, soubor, grafika). **To je náš případ.**
- `std::logic_error` / `std::invalid_argument`: někdo zavolal funkci špatně.

Hlavička: `#include <stdexcept>` pro `runtime_error` a spol., `#include <exception>` pro `std::exception`.

### 6.5 Výjimka, nebo jen výpis?

Ne každá chyba musí shodit program:

| Situace | Co děláme | Proč |
| --- | --- | --- |
| okno, kontext, glad selže | `throw` | bez toho hra nemůže běžet |
| vsync nejde zapnout | `SDL_Log` a pokračujeme | hra funguje i bez něj |

### 6.6 Návratový kód programu

- `return 0;` = všechno OK
- `return 1;` = něco se pokazilo

V terminálu to zjistíš po skončení programu přes `echo $?`.

### 6.7 Jak vyzkoušet chybové stavy

```bash
SDL_VIDEO_DRIVER=nesmysl ./build/debug/sps-hra    # SDL_Init selže
```

Nebo dočasně přepsat verzi ve `Window.cpp` na 9.9: vytvoření kontextu selže, protože taková verze neexistuje.

### 6.8 ASan a únik paměti po zavření

Debug build hlásí po zavření únik asi 6,5 kB. Ve výpisu není žádný řádek z našeho kódu a stejné to je i u prázdného okna, takže to vypadá na knihovnu pod SDL (ovladač grafiky, Wayland, dbus). Obvyklé řešení je soubor s výjimkami pro LeakSanitizer (`LSAN_OPTIONS=suppressions=soubor.supp`). Zatím nedořešeno.

---

## 7. C++ syntaxe, na které jsem narazil

### 7.1 `.h` vs `.cpp`

**`.h` říká, CO existuje. `.cpp` říká, JAK to funguje.** Jako tlačítka na ovladači od TV (`.h`) a elektronika uvnitř (`.cpp`).

| | `.h` (hlavička) | `.cpp` (zdroják) |
| --- | --- | --- |
| Obsahuje | deklarace (končí `;`) | definice (mají `{ }`) |
| Kdo ho čte | ostatní soubory přes `#include` | překladač, každý zvlášť |
| V `CMakeLists.txt` | ne | ano |

- `#include` doslova **zkopíruje** obsah souboru na to místo (Ctrl+C, Ctrl+V).
- Překladač překládá **každý `.cpp` zvlášť** a o ostatních neví. Proto potřebuje `.h`, aby věděl, že funkce existuje. Linker pak všechno spojí.
- `#pragma once` = vlož tenhle soubor jen jednou, i když ho includuje víc souborů.
- `"engine/Window.h"` = náš soubor, `<iostream>` = knihovna.
- Výjimka: hodně krátká funkce může mít tělo rovnou v `.h` (`shouldClose`).

### 7.2 Funkce

```
 co vrací   jméno        (co dostane)          { co dělá }
   bool   shouldClose    ()                    { return m_shouldClose; }
```

- `void` = nic nevrací.
- Funkce **se jménem třídy a bez návratového typu** = **konstruktor**, spustí se při vzniku objektu.
- `~JmenoTridy()` = **destruktor**, spustí se při zániku objektu.
- V `.cpp` se píše cesta `Window::pollEvents()`, aby překladač věděl, čí funkce to je.

### 7.3 `const` a `&`

```cpp
Window(const std::string& title, int width, int height);
```

- `&` u parametru = **reference**: „nekopíruj, půjč mi originál“. U textu se to vyplatí, u `int` ne.
- `const` u parametru = „slibuju, že to nezměním“.
- **Pravidlo:** velké věci, které funkce jen čte, se předávají jako `const Typ& jmeno`.

```cpp
bool shouldClose() const { ... }
```

- `const` **za závorkou** metody = „metoda nemění objekt, jen se dívá“ (jako podívat se na teploměr).

⚠️ `&` má dva významy:

| Kde | Význam |
| --- | --- |
| v typu parametru: `const std::string& title` | reference (půjčka) |
| před proměnnou: `SDL_PollEvent(&event)` | **adresa** proměnné („tady bydlí, zapiš to sem“) |

### 7.4 `public` a `private`

- `public:` = může používat kdokoli (třeba `main`).
- `private:` = jen třída sama. `main` nesmí sáhnout na `m_shouldClose`, ale může se zeptat přes `shouldClose()`.
- Předpona `m_` = člen třídy (**m**ember).

### 7.5 Zákaz kopírování: `= delete`

```cpp
SdlGuard(const SdlGuard&) = delete;             // zakáže: SdlGuard b = a;
SdlGuard& operator=(const SdlGuard&) = delete;  // zakáže: b = a;
```

- C++ si kopírování objektů normálně vymyslí samo.
- `SdlGuard` při zániku volá `SDL_Quit()`. Dvě kopie = dvakrát `SDL_Quit()` = chyba.
- `= delete` = „tahle funkce je zakázaná“. Pokus o kopii skončí chybou **už při překladu**.
- Dva řádky, protože kopírovat jde dvěma způsoby: **kopírovací konstruktor** (vzniká nový objekt) a **kopírovací přiřazení** (přepisuje se existující).
- `operator=` = funkce, která se spustí při `=`. Znaménka jsou v C++ taky funkce.

### 7.6 RAII, `unique_ptr` a deleter

**RAII**: co si objekt vezme, to při zániku sám vrátí. Jako půjčovna kol, kde se kolo vrátí samo, když odejdeš. Nemůžeš zapomenout.

```cpp
struct WindowDeleter {
    void operator()(SDL_Window* window) const { SDL_DestroyWindow(window); }
};
std::unique_ptr<SDL_Window, WindowDeleter> m_window;
```

- `std::unique_ptr` = chytrý ukazatel, **jediný vlastník**. Když zanikne, věc smaže.
- Normálně maže přes `delete`, ale SDL okno se musí mazat přes `SDL_DestroyWindow`. **Deleter** je návod, jak to udělat.
- `.reset(x)` = „od teď drž x“.
- `.get()` = „ukaž obyčejný ukazatel“ (pro C funkce z SDL). Vlastnictví zůstává. Jako lísteček ze šatny: kabát zůstává v šatně.
- `if (!m_window)` = „je prázdný?“

### 7.7 Pořadí členů = pořadí úklidu

```cpp
SdlGuard m_sdl;          // vznikne 1. → zanikne poslední
... m_window;            // vznikne 2.
... m_context;           // vznikne 3. → zanikne první
```

Členy třídy **vznikají shora dolů** (ještě před tělem konstruktoru) a **zanikají zdola nahoru**. Jako věž z kostek: rozebírá se od vrchu. Díky tomu:

- `SDL_Init` proběhne dřív než `SDL_GL_SetAttribute` v těle konstruktoru,
- úklid je automaticky kontext → okno → `SDL_Quit`,
- když konstruktor uprostřed selže, uklidí se jen to, co už vzniklo.

⚠️ **Členy se nesmí přeskládat**, jinak se rozbije pořadí úklidu.

### 7.8 Tahák symbolů

| Symbol | Význam | Příklad |
| --- | --- | --- |
| `;` | konec příkazu | `x = 5;` |
| `{ }` | začátek a konec bloku | tělo funkce, `if`, `while` |
| `//`, `/* */` | komentář (řádek / kus řádku) | `int main(int /*argc*/ …)` |
| `::` | „uvnitř“ (cesta) | `Window::SdlGuard`, `std::string` |
| `.` | „jeho“ (část objektu) | `event.type`, `m_window.get()` |
| `,` | odděluje argumenty | `f(a, b)` |
| `!` | „ne“ | `!m_window` |
| `=` | přiřaď | `m_shouldClose = true;` |
| `==` | rovná se? | `event.type == SDL_EVENT_QUIT` |
| `+` | sečti / spoj texty | `std::string("a") + b` |
| `<<` | pošli do výpisu | `std::cout << "ahoj"` |
| `\|` | spoj příznaky | `GL_COLOR_BUFFER_BIT \| GL_DEPTH_BUFFER_BIT` |
| `&x` | adresa proměnné | `&event` |
| `(Typ)x` | přetypování | `(GLADloadfunc)f` |
| `~` | destruktor | `~SdlGuard()` |
| `0.05f` | desetinné číslo typu `float` | `glClearColor(0.05f, …)` |
| `"\n"` | nový řádek | `"OK\n"` |
| `%s` | díra v textu pro `SDL_Log` | `SDL_Log("chyba: %s", SDL_GetError())` |

⚠️ `=` a `==` jsou dvě úplně jiné věci. `if (x = 5)` je skoro vždycky chyba.

### 7.9 `main` kvůli SDL3

```cpp
#include <SDL3/SDL_main.h>
int main(int /*argc*/, char* /*argv*/[])
```

SDL3 chce `main` v tomhle tvaru (hlavně kvůli Windows). `argc` = počet argumentů z příkazové řádky, `argv` = jejich seznam. Nepoužíváme je, tak jsou jména zakomentovaná, aby překladač nehlásil varování „nepoužitá proměnná“.

### 7.10 Výpis

- `std::cout` = normální výpis, `std::cerr` = výpis chyb.
- `std::cout << "OpenGL " << verze << "\n";` = pošli postupně tři kusy textu.
- `title.c_str()` = převeď C++ text na starý C text, protože SDL je v C.

---

## 8. Na co si dát pozor

- **Staré návody:** SDL2 vrací z `SDL_Init` číslo (0 = OK), SDL3 vrací `bool`. learnopengl.com používá GLFW místo SDL.
- `SDL_GL_SetAttribute` musí být **před** vytvořením okna.
- glad musí být **po** vytvoření kontextu.
- `SDL_GetError()` volat **hned** po chybě.
- Nepřeskládávat členy ve `Window.h`.
- Nový `.cpp` soubor se musí přidat do `add_executable` v `CMakeLists.txt`, jinak linker hlásí `undefined reference`.

---

## 9. Odkazy

- [SDL_Init](https://wiki.libsdl.org/SDL3/SDL_Init), [SDL_InitFlags](https://wiki.libsdl.org/SDL3/SDL_InitFlags)
- [SDL_GL_SetAttribute](https://wiki.libsdl.org/SDL3/SDL_GL_SetAttribute), [SDL_GLAttr](https://wiki.libsdl.org/SDL3/SDL_GLAttr)
- [SDL_CreateWindow](https://wiki.libsdl.org/SDL3/SDL_CreateWindow), [SDL_GL_CreateContext](https://wiki.libsdl.org/SDL3/SDL_GL_CreateContext)
- [SDL_PollEvent](https://wiki.libsdl.org/SDL3/SDL_PollEvent), [SDL_GL_SetSwapInterval](https://wiki.libsdl.org/SDL3/SDL_GL_SetSwapInterval)
- [glad wiki – C](https://github.com/Dav1dde/glad/wiki/C)
- [learnopengl – Hello Window](https://learnopengl.com/Getting-started/Hello-Window) (používá GLFW, princip je stejný)
- [learncpp – Header files](https://www.learncpp.com/cpp-tutorial/header-files/)
- [learncpp – Exceptions](https://www.learncpp.com/cpp-tutorial/the-need-for-exceptions/)
- [cppreference – std::exception](https://en.cppreference.com/w/cpp/error/exception) (strom všech výjimek)
- [cppreference – RAII](https://en.cppreference.com/w/cpp/language/raii)
- [cppreference – std::unique_ptr](https://en.cppreference.com/w/cpp/memory/unique_ptr)
