# Shader: co potřebuju vědět, abych ho mohl používat

Zápisek k třídě `engine::Shader` z PR #21 (issue #7). Není o tom, jak je třída napsaná uvnitř, ale **jak ji používat** při kreslení (issue #8).

Kód: `src/engine/Shader.h`, `src/engine/Shader.cpp`, `assets/shaders/basic.vert`, `assets/shaders/basic.frag`.

---

## 1. Co je shader

Náš C++ kód běží na **procesoru (CPU)**. Grafická karta (**GPU**) je samostatný počítač s vlastní pamětí a vlastními programy. Těm programům se říká **shadery**. Píšou se v jazyce **GLSL**, který vypadá skoro jako C.

GPU umí jednu věc spočítat **tisíckrát najednou**, třeba barvu všech pixelů na obrazovce současně. Proto kreslí ona, ne CPU.

**V OpenGL 3.3 core se bez shaderu nenakreslí nic.**

### Dva druhy shaderů

Analogie: malíř kreslí trojúhelník.

| Shader | Co dělá | Kolikrát běží | Analogie |
| --- | --- | --- | --- |
| **vertex shader** (`.vert`) | spočítá, **kde** na obrazovce leží každý roh (vrchol) | jednou pro každý vrchol (trojúhelník = 3×) | zatlouct hřebíky, kde budou rohy |
| **fragment shader** (`.frag`) | spočítá **barvu** každého pixelu uvnitř | jednou pro každý pixel | vybarvit plochu mezi hřebíky |

```
 C++ (CPU)                     GPU
┌───────────┐  vrcholy  ┌────────────────┐         ┌─────────────────┐
│ nakresli  │ ────────► │ vertex shader  │ ──────► │ fragment shader │ ──► pixely
│ trojúhel. │           │ KDE jsou rohy? │  rohy   │ JAKÁ barva?     │
└───────────┘           └────────────────┘         └─────────────────┘
```

### Kompilace a linkování

Shadery jsou obyčejné textové soubory. **Ovladač grafické karty je přeloží až za běhu hry**, stejně jako `g++` překládá C++:

| C++ | Shadery |
| --- | --- |
| každý `.cpp` se zkompiluje | vertex a fragment shader se zkompilují zvlášť |
| linker je spojí do programu | ovladač je slinkuje do **shader programu** |

Tohle všechno dělá třída `Shader` v konstruktoru. Já to řešit nemusím.

### GPU dává jen číslo

Shader program leží **na grafické kartě**. Program dostane jen jeho **číslo** (ID), jako **lísteček v šatně**. Třída `Shader` ten lísteček drží a v destruktoru ho sama vrátí (`glDeleteProgram`). To je **RAII**, stejně jako u `Window`.

---

## 2. Naše shadery: co z nich potřebuju znát

### `basic.vert`

```glsl
layout (location = 0) in vec3 aPos;   // VSTUP: pozice vrcholu (x, y, z)
uniform mat4 uTransform;              // z C++: matice pro posun / otočení
...
gl_Position = uTransform * vec4(aPos, 1.0);
vertexColor = vec4(0.5, 0.0, 0.0, 1.0);   // tmavě červená
```

Co z toho plyne pro mě:

| Řádek | Co to znamená pro můj kód |
| --- | --- |
| `layout (location = 0) in vec3 aPos` | vrcholy (3 čísla x, y, z na každý) musím poslat na **pozici 0**. To se nastavuje přes VAO v #8 (`glVertexAttribPointer(0, 3, ...)`) |
| `uniform mat4 uTransform` | z C++ pošlu matici přes `setMat4("uTransform", ...)`. Tím trojúhelník otáčím nebo posouvám |
| `vertexColor = vec4(0.5, 0.0, 0.0, 1.0)` | všechno bude **tmavě červené**. Barvu zatím určuje shader, ne C++ |

### `basic.frag`

```glsl
in vec4 vertexColor;    // barva od vertex shaderu
out vec4 FragColor;     // výsledná barva pixelu
FragColor = vertexColor;
```

Jen předá barvu dál. `in vertexColor` se spojí s `out vertexColor` z vertex shaderu. **Jméno i typ musí přesně sedět.**

### Slovníček GLSL

| Pojem | Význam |
| --- | --- |
| `vec3`, `vec4` | trojice / čtveřice čísel (pozice, barva) |
| `mat4` | matice 4×4, umí bod posunout, otočit, zvětšit |
| `in` | vstup do shaderu |
| `out` | výstup ze shaderu |
| `uniform` | hodnota z C++, **stejná pro všechny vrcholy a pixely** |
| `gl_Position` | speciální výstup vertex shaderu: kde vrchol skončí na obrazovce |
| `#version 330 core` | píšu pro OpenGL 3.3 core |

---

## 3. Jak třídu `Shader` používat

| Co | Kód | Kdy |
| --- | --- | --- |
| vytvořit | `engine::Shader shader("assets/shaders/basic.vert", "assets/shaders/basic.frag");` | jednou, před smyčkou |
| zapnout | `shader.use();` | každý snímek, **před kreslením** |
| poslat matici | `shader.setMat4("uTransform", matrix);` | každý snímek, **po `use()`** |

Potřebné include:

```cpp
#include "engine/Shader.h"
#include <glm/gtc/matrix_transform.hpp>   // jen když budu matici otáčet (glm::rotate)
```

### Kam to patří v `main.cpp`

```cpp
engine::Window window("sps-hra", 640, 480);                  // 1. okno a OpenGL kontext
engine::Shader shader("assets/shaders/basic.vert",
                      "assets/shaders/basic.frag");          // 2. shader AŽ PO okně

while (!window.shouldClose()) {
    // ... dt, processInput, update ...
    // render:
    //   glClear(...)
    //   shader.use();
    //   shader.setMat4("uTransform", matrix);
    //   nakreslit (#8: VAO + glDrawArrays)
    //   window.swapBuffers();
}
```

Matice, která nic nemění (jednotková): `glm::mat4(1.0f)`.
Otočení kolem osy Z (dopředu do obrazovky): `glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0.0f, 0.0f, 1.0f))`, kde `angle` je v **radiánech** (celé otočení = 2π ≈ 6,28).

---

## 4. Pravidla a pasti

### Shader až PO oknu

`Shader` volá OpenGL funkce. Ty fungují až po vytvoření **OpenGL kontextu** a po `gladLoadGL`, a to dělá konstruktor `Window`. Shader vytvořený před oknem = pád programu.

### Shader se uklidí PŘED oknem, a to samo

Proměnné ve funkci zanikají **v opačném pořadí**, než vznikly (jako členy třídy, věž z kostek). Když je `shader` deklarovaný **pod** `window`, zanikne **dřív**. Smaže se tedy, dokud OpenGL kontext ještě existuje. Správně. **Nepřehazovat pořadí.**

### `use()` vždycky před `setMat4()`

`setMat4` pošle matici do shaderu, **který je právě zapnutý** (`glUseProgram`), ne nutně do toho, na kterém ho volám. Když budou shaderů víc:

```cpp
a.use();
b.setMat4("uTransform", m);   // ✗ matice skončí v A!
```

Správně:

```cpp
b.use();
b.setMat4("uTransform", m);   // ✓
```

### Překlep ve jméně uniformu = tichá chyba

```cpp
shader.setMat4("uTransfrom", m);   // překlep
```

Žádná chyba, žádné varování. Matice se prostě nepošle a trojúhelník se nebude otáčet. **Když se něco nehýbe, zkontroluj jméno** proti `basic.vert`.

### Shader nejde kopírovat

```cpp
engine::Shader b = a;   // ✗ error: use of deleted function
```

Je to záměr (dvě kopie by smazaly stejný program dvakrát). Když ho potřebuju předat do funkce, předám **referencí**: `void render(engine::Window& window, const engine::Shader& shader)`. `const` stačí, protože `use()` a `setMat4()` jsou `const` metody.

Kdybych ho opravdu potřeboval přesunout jinam (vrátit z funkce, dát do `std::vector`): `std::move(a)`. Po přesunu `a` už **nepoužívat**.

### Spouštět z kořene repa

Cesty `assets/shaders/...` jsou **relativní**: hledají se od složky, ze které hru spouštím.

```bash
cd ~/PROJEKTY/sps-hra
./build/debug/sps-hra          # ✓
```

Z jiné složky (nebo z CLionu s jinou pracovní složkou) vyjde `Nejde otevrit soubor`. V CLionu se to nastaví v **Run → Edit Configurations → Working directory** na kořen projektu.

---

## 5. Chybové hlášky

Když se něco pokazí, konstruktor `Shader` hodí výjimku, `main` ji chytí a vypíše `Chyba: ...`.

| Hláška | Co se stalo | Co dělat |
| --- | --- | --- |
| `Nejde otevrit soubor: assets/shaders/basi.vert` | soubor neexistuje nebo spouštím z jiné složky | zkontrolovat cestu a pracovní složku |
| `Chyba kompilace assets/shaders/basic.frag: 0:8(14): error: 'verteColor' undeclared` | chyba v GLSL. `0:8(14)` = **řádek 8, znak 14** | otevřít shader na tom řádku |
| `Chyba linkovani ...` | shadery jsou každý zvlášť OK, ale nesedí k sobě (např. `out` a `in` mají jiné jméno nebo typ) | porovnat `out` ve `.vert` a `in` ve `.frag` |
| `error: use of deleted function 'engine::Shader::Shader(const engine::Shader&)'` | někde kopíruju shader (třeba předávám do funkce bez `&`) | přidat `&` |
| nic se nevykreslí, žádná chyba | zapomněl jsem `use()`, překlep ve jméně uniformu, nebo chyba ve VAO | projít body výš, `glGetError()` |

---

## 6. Na později

Tohle teď znát nepotřebuju. Vrátím se k tomu, až budu psát vlastní RAII třídu (třeba pro VBO/VAO):

- přesun: `Shader&&`, `std::move`, `std::exchange`, `noexcept`
- rule of five
- `catch (...)` a `throw;` (úklid při chybě a poslání výjimky dál)
- seznam inicializace členů `: m_programId(...)`
- anonymní `namespace { }`
- čtení souboru přes `std::ifstream` a `std::stringstream`

---

## 7. Odkazy

- [learnopengl – Shaders](https://learnopengl.com/Getting-started/Shaders)
- [learnopengl – Hello Triangle](https://learnopengl.com/Getting-started/Hello-Triangle) (#8)
- [learnopengl – Transformations](https://learnopengl.com/Getting-started/Transformations) (otáčení přes matice a glm)
- [glUseProgram](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glUseProgram.xhtml), [glUniform](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glUniform.xhtml)
- [glm – manuál](https://github.com/g-truc/glm/blob/master/manual.md)
