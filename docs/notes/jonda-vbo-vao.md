# VBO, VAO a točící se trojúhelník (issue #8)

Zápisek k issue #8: jak se z pole čísel v C++ stane barevný trojúhelník, který se točí. Hlavně co je **VBO**, co je **VAO** a **co si VAO pamatuje**.

Kód: `src/main.cpp`, `assets/shaders/triangle.vert`, `assets/shaders/triangle.frag`.

---

## 1. Cesta dat od pole k pixelu

1. V C++ připravím **pole čísel** s pozicemi a barvami vrcholů.
2. Pole zkopíruju do paměti grafické karty, do **VBO**.
3. Ve **VAO** popíšu, jak ta čísla číst: kde je pozice, kde barva.
4. Každý snímek zapnu **shader** a **VAO** a řeknu „kresli 3 vrcholy jako trojúhelník“.
5. **Vertex shader** spočítá pro každý roh, kde leží na obrazovce (a otočí ho maticí).
6. **Fragment shader** spočítá barvu každého pixelu uvnitř. Barvy mezi rohy GPU samo plynule namíchá.

Kroky 1 až 3 se dělají **jednou** před smyčkou. Krok 4 **každý snímek** v `render`, protože `glClear` obraz na začátku snímku vždycky smaže.

---

## 2. Data vrcholů

```cpp
// pozice (x, y, z)       barva (r, g, b)
const float vertices[] = {
    -0.5f, -0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   // vlevo dole, cervena
     0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   // vpravo dole, zelena
     0.0f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   // nahore, modra
};
```

- **Souřadnice:** OpenGL nepočítá v pixelech. Okno je pro něj čtverec od **−1 do 1** v obou směrech, střed okna je (0, 0), **y roste nahoru**.
- **Prokládání (interleaved):** u každého vrcholu je nejdřív pozice, hned za ní barva, pak další vrchol. Všechno o jednom vrcholu leží pohromadě, GPU to čte rychle.
- **Velikosti:** `float` = 4 bajty. Jeden vrchol = 6 floatů = **24 bajtů**. Celé pole = 3 × 24 = **72 bajtů** (`sizeof(vertices)`).
- **C++ vs C#:** v C++ je `[]` u jména (`float vertices[]`), v C# u typu (`float[] vertices`). Pole v C++ je obyčejný kus paměti, nemá `.Length`.

---

## 3. VBO: krabice s čísly na grafické kartě

**VBO** (Vertex Buffer Object) je kus paměti **na grafické kartě**. Jsou v něm jen čísla za sebou, GPU zatím neví, co znamenají. Analogie: **krabice s díly nábytku**.

```cpp
GLuint vbo = 0;
glGenBuffers(1, &vbo);                      // vyrob 1 krabici, číslo zapiš do vbo
glBindBuffer(GL_ARRAY_BUFFER, vbo);         // polož ji na stůl
glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);  // nasyp data
```

| Funkce | Co dělá |
|---|---|
| `glGenBuffers(1, &vbo)` | vyrobí krabici, do `vbo` zapíše její číslo (jako lísteček ze šatny) |
| `glBindBuffer(GL_ARRAY_BUFFER, vbo)` | „polož krabici na stůl“ na místo pro data vrcholů |
| `glBufferData(...)` | **zkopíruje** data do krabice, která je na stole. Po tomhle má GPU vlastní kopii |
| `GL_STATIC_DRAW` | nápověda pro GPU: data se nebudou měnit a budou se často kreslit |

### „Na stole“ (bind)

Většina funkcí OpenGL **nedostává**, s čím má pracovat. Pracuje s tím, co je **právě aktivní** (bound). Analogie: na pracovním stole leží v jednu chvíli jedna krabice a všechno, co děláš, se týká jí. Proto se vždycky nejdřív **bind** a pak se s tím pracuje.

---

## 4. VAO: návod, jak čísla číst

**VAO** (Vertex Array Object) říká GPU, **co čísla v krabici znamenají**: „první 3 jsou pozice, další 3 barva, a pak znovu pro další vrchol“. Analogie: **návod k sestavení** nábytku.

```cpp
GLuint vao = 0;
glGenVertexArrays(1, &vao);
glBindVertexArray(vao);

// pozice: vstup 0, 3 floaty, stride 24 B, offset 0 B
glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
glEnableVertexAttribArray(0);

// barva: vstup 1, 3 floaty, stride 24 B, offset 12 B
glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
glEnableVertexAttribArray(1);
```

### Argumenty `glVertexAttribPointer`

| # | Pozice | Barva | Význam |
|---|---|---|---|
| 1 | `0` | `1` | **který vstup shaderu** (`layout (location = …)`) |
| 2 | `3` | `3` | kolik čísel na vrchol |
| 3 | `GL_FLOAT` | `GL_FLOAT` | typ čísel |
| 4 | `GL_FALSE` | `GL_FALSE` | nepřepočítávat (u `float` vždycky `GL_FALSE`) |
| 5 | `6 * sizeof(float)` | `6 * sizeof(float)` | **stride**: o kolik bajtů skočit k dalšímu vrcholu (24) |
| 6 | `(void*)0` | `(void*)(3 * sizeof(float))` | **offset**: kde uvnitř vrcholu daná věc začíná (0 / 12) |

### Stride a offset

- **Stride** = šířka jednoho vrcholu v bajtech. Je stejný pro pozici i barvu, protože vrcholy jsou pořád stejně dlouhé.
- **Offset** = kolik bajtů přeskočit od začátku vrcholu. Pozice je hned na začátku (0), barva až za třemi floaty pozice (3 × 4 = 12).
- GPU si začátek věci ve vrcholu N spočítá jako **N × stride + offset**. Barva vrcholu 0 je na bajtu 12, vrcholu 1 na 36, vrcholu 2 na 60.
- Analogie: regál s krabicemi bot. Každá krabice je 24 cm široká (stride), bota je v ní na 0 cm, tkaničky na 12 cm (offset).

### Proč `(void*)`

Historická zvláštnost. Ve starých verzích OpenGL (bez VBO) tu byla opravdová adresa v paměti, proto má argument typ ukazatele. Dnes je to jen počet bajtů od začátku VBO, ale typ zůstal. Číslo se proto musí „převléct“ za ukazatel.

Závorky jsou nutné: `(void*)(3 * sizeof(float))`. Přetypování se váže jen na to, co stojí hned za ním, takže bez závorek by se převlékla jen trojka.

### Nezapomenout zapnout

`glEnableVertexAttribArray(N)` vstup **zapne**. Bez toho se popis nepoužije a GPU dostane nuly. Častá chyba: všechno popsané, nic zapnuté.

---

## 5. Co si VAO pamatuje

| VAO si pamatuje | Odkud |
|---|---|
| jak číst každý vstup: počet čísel, typ, stride, offset | `glVertexAttribPointer` |
| **ze kterého VBO** daný vstup číst | VBO, který byl na stole (`GL_ARRAY_BUFFER`) **ve chvíli** volání `glVertexAttribPointer` |
| které vstupy jsou zapnuté | `glEnableVertexAttribArray` |

Díky tomu při kreslení stačí `glBindVertexArray(vao)` a GPU ví všechno. Nemusí se znovu bindovat VBO ani popisovat vstupy.

Pozor: samotné „co je na stole“ pro `GL_ARRAY_BUFFER` si VAO **nepamatuje**. Pamatuje si jen, které VBO patří ke kterému vstupu, a to se zapíše při `glVertexAttribPointer`. Proto musí být správné VBO na stole právě v tu chvíli.

---

## 6. Shadery

### `triangle.vert`

```glsl
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec4 vertexColor;

uniform mat4 uTransform;

void main()
{
    gl_Position = uTransform * vec4(aPos, 1.0);
    vertexColor = vec4(aColor, 1.0);
}
```

| Řádek | Význam |
|---|---|
| `#version 330 core` | GLSL pro OpenGL 3.3 core. Musí být první řádek |
| `layout (location = 0) in vec3 aPos` | vstup „zásuvka 0“: pozice, 3 čísla. Odpovídá `glVertexAttribPointer(0, …)` |
| `layout (location = 1) in vec3 aColor` | vstup „zásuvka 1“: barva. Odpovídá `glVertexAttribPointer(1, …)` |
| `out vec4 vertexColor` | výstup do fragment shaderu. Ve `.frag` musí být `in vec4 vertexColor` se **stejným jménem i typem** |
| `uniform mat4 uTransform` | matice z C++ (`setMat4`), **stejná pro všechny vrcholy** |
| `void main()` | spustí se **pro každý vrchol** (u trojúhelníku 3×) |
| `gl_Position = uTransform * vec4(aPos, 1.0)` | povinný výstup: kde vrchol skončí. Pozice se doplní na 4 čísla (1.0 = „je to bod“) a vynásobí maticí. **Matice vlevo, bod vpravo** |
| `vertexColor = vec4(aColor, 1.0)` | barva z dat + průhlednost 1.0 (neprůhledné) |

`in` vs `uniform`: `in` je pro každý vrchol jiné (každý žák má vlastní sešit), `uniform` je pro všechny stejné (tabule, kterou vidí celá třída).

### `triangle.frag`

Stejný jako `basic.frag`: barvu, která přijde, zapíše jako barvu pixelu.

### Interpolace

Vertex shader dá barvu jen třem rohům, ale fragment shader běží pro každý pixel. GPU barvy mezi rohy **plynule namíchá** podle toho, jak blízko kterého rohu pixel je. Proto je trojúhelník přechodový, a nemusí se pro to nic psát.

---

## 7. Kreslení (`render`)

```cpp
void render(engine::Window& window, const engine::Shader& shader, GLuint vao, float angle) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader.use();
    glm::mat4 transform = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0.0f, 0.0f, 1.0f));
    shader.setMat4("uTransform", transform);

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    window.swapBuffers();
}
```

| Krok | Proč |
|---|---|
| `glClear` | smaže minulý snímek |
| `shader.use()` | kreslit tímhle shaderem. **Musí být před `setMat4`**, protože uniform se posílá do právě zapnutého shaderu |
| `setMat4("uTransform", …)` | pošle matici. Uniform, který nikdo nenastaví, je samé nuly, a trojúhelník by se smrštil do bodu |
| `glBindVertexArray(vao)` | položit návod na stůl |
| `glDrawArrays(GL_TRIANGLES, 0, 3)` | kresli: trojúhelníky, od vrcholu 0, 3 vrcholy |
| `window.swapBuffers()` | ukázat obraz |

Parametry: `const engine::Shader&`, protože shader nejde kopírovat a jen ho používáme. `GLuint vao` a `float angle` bez `&`, protože jsou to malá čísla.

---

## 8. Otáčení

```cpp
void update(float dt, float& angle) {
    const float speed = glm::radians(90.0f);   // 90 stupnu za sekundu
    angle += speed * dt;
}
```

- `angle` je proměnná **před smyčkou** v `main`, aby přežila mezi snímky. `update` ji dostává přes `&`, protože ji mění. Bez `&` by měnila kopii a nic by se netočilo.
- **„Za sekundu“ zajistí `dt`.** Rychlost × doba od minulého snímku = o kolik otočit tenhle snímek. Na rychlém počítači malé kroky a hodně snímků, na pomalém velké kroky a málo snímků. Za sekundu vždycky 90°.

| FPS | `dt` | Otočení za snímek | Za sekundu |
|---|---|---|---|
| 60 | 0,0167 s | 1,5° | 90° |
| 144 | 0,0069 s | 0,62° | 90° |
| 1000 | 0,001 s | 0,09° | 90° |

- **Radiány:** glm počítá úhly v radiánech (celé otočení = 2π ≈ 6,28). `glm::radians(90.0f)` převede stupně.
- **Matice se každý snímek vyrábí znovu** z aktuálního úhlu: `glm::rotate(glm::mat4(1.0f), angle, osa)`. Nenásobí se `dt` matice, ale rychlost.
- **Osa Z** (`glm::vec3(0, 0, 1)`) míří kolmo z obrazovky. Otáčení kolem ní = po ploše, jako ručička hodin. Kladný úhel = proti směru hodinových ručiček.
- `#include <glm/gtc/matrix_transform.hpp>` kvůli `glm::rotate`.
- Unity obdoba: `transform.Rotate(0, 0, 90 * Time.deltaTime)`.

### Proč se trojúhelník při otáčení deformuje

Okno má 640 × 480, ale OpenGL ho bere jako čtverec od −1 do 1. Všechno je proto roztažené do šířky a při otáčení to vypadá, že se trojúhelník rozšiřuje a zužuje. Není to chyba. Řeší to projekční matice, která přijde s kamerou.

### Test nezávislosti na FPS

1. Normálně (vsync zapnutý): jedna otočka trvá 4 s.
2. Ve `Window.cpp` dočasně `SDL_GL_SetSwapInterval(0)`: FPS vyskočí, otočka **pořád 4 s**.
3. Vrátit na `1`.

---

## 9. Úklid VBO a VAO

```cpp
glDeleteVertexArrays(1, &vao);
glDeleteBuffers(1, &vbo);
```

- Za smyčkou, **v opačném pořadí**, než vznikly (VBO → VAO, takže mazat VAO → VBO). Stejné pravidlo jako u členů třídy: věž z kostek se rozebírá od vrchu.
- Musí to být, dokud existuje OpenGL kontext, tedy než zanikne `window`.
- **Slabina ručního úklidu:** když uprostřed smyčky vyletí výjimka, úklid se přeskočí.
- **Možnosti:** nechat ručně (jednoduché, zatím jediný objekt), nebo RAII třída jako `Shader` (destruktor maže, zákaz kopírování, přesun). Rozhodnutí: [doplnit]

---

## 10. Časté chyby

| Příznak | Příčina |
|---|---|
| prázdné okno, žádná chyba | chybí `setMat4` (nulová matice), chybí `glEnableVertexAttribArray`, nebo `render` volá starou verzi |
| `Chyba: Nejde otevrit soubor: .../assets/...` | špatná cesta nebo jméno shaderu (cesty se skládají přes `ASSETS_DIR` z `CMakeLists.txt`) |
| trojúhelník černý nebo divných barev | špatná location, stride nebo offset u barvy |
| `error: too few arguments to function 'render'` | změnila se hlavička, ale ne volání |
| `error: use of deleted function ...Shader...` | shader se předává bez `&`, tedy kopírováním |
| netočí se | `update` bez `&` u `angle`, nebo úhel vytvořený uvnitř smyčky |
| točí se jinak rychle s vsync a bez | k úhlu se nepřičítá `speed * dt`, ale pevné číslo |
| `Chyba linkovani` shaderu | `out` ve `.vert` a `in` ve `.frag` mají jiné jméno nebo typ |

`glGetError()` vrací 0, když je všechno v pořádku. Hodí se dočasně vypsat po podezřelém kroku.

---

## 11. Odkazy

- [learnopengl – Hello Triangle](https://learnopengl.com/Getting-started/Hello-Triangle) (VBO, VAO, první trojúhelník; okno přes GLFW, u nás SDL3)
- [learnopengl – Shaders](https://learnopengl.com/Getting-started/Shaders) (vstupy, výstupy, uniformy, barvy vrcholů)
- [learnopengl – Transformations](https://learnopengl.com/Getting-started/Transformations) (otáčení přes glm a uniform)
- [glVertexAttribPointer](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glVertexAttribPointer.xhtml)
- [glBufferData](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBufferData.xhtml)
