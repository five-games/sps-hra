# Týden 2: Bludiště (29. 12. 2026 – 4. 1. 2027)

**Cíl týdne:** dokončit milník **M1 Bludiště**. Z točícího se trojúhelníku se stane první opravdová scéna: **chodíš po chodbách postavených z PNG mapy a neprojdeš zdí.**

Po týdnu 1 máme okno, smyčku, čas, vstup a kreslení. Teď přidáme třetí rozměr, kameru, mapu a kolize. Je to týden, kdy hra poprvé **vypadá jako hra**.

Milník na GitHubu: **[Týden 2 – Bludiště](https://github.com/five-games/sps-hra/milestone/2)**. Výsledek minulého týdne je na konci [TYDEN-1.md](TYDEN-1.md). Neznámé pojmy jsou ve [SLOVNICEK.md](SLOVNICEK.md).

---

## ✅ Definition of done (kdy je týden hotový)

- [ ] Po spuštění stojíš na **startovním políčku** testovací mapy z PNG.
- [ ] Kolem tebe jsou **3D zdi, podlaha a strop**, obraz má správnou **perspektivu** (není roztažený).
- [ ] **Myší se rozhlížíš**, **WASD chodíš** ve směru pohledu, rychlost nezávisí na FPS.
- [ ] **Zdí nejde projít** a při chůzi šikmo do zdi kloužeš podél ní.
- [ ] V `main.cpp` není žádné ruční `glGen*` / `glDelete*` pro buffery (řeší třída `Mesh`).
- [ ] ASan nehlásí nic z našeho kódu.
- [ ] CI na všech PR je zelené.

---

## 👥 Rozdělení práce

Tenhle týden je hodně úkolů, ale jsou **malé a navazují na sebe**. Každý jde udělat za jedno až dvě odpoledne.

### Jonda: 3D, kamera a pohyb

| Issue | Co | Labely | Čeká na |
|---|---|---|---|
| #26 | Úklid po #8: smazání VAO, jedny stopky pro FPS a `dt`, zbytečná podmínka | engine | – |
| #27 | Perspektiva a 3D: matice model-view-projection, depth test, točící se kostka | engine, learning | #26 |
| #28 | FPS kamera: rozhlížení myší, třída `Camera` | engine, learning | #27 |
| #29 | Pohyb WASD ve směru pohledu | gameplay, learning | #28 |
| #30 | 🎉 Sprint na Shift a houpání kamery při chůzi (head bob) | gameplay, learning | #29 |
| #31 | 🎉 Přepínání drátového modelu (wireframe) na F1 | engine, learning | #27 |
| #32 | 🎉 Nakreslit první mapu školy v PNG (tělocvična) | gameplay | #9 |

🎉 = zábavná část. #31 a #32 nejsou na hlavní cestě, dají se dělat, když čekáš na review nebo na Vítka.

### Vítek: mapa, Mesh, kolize, review

| Issue | Co | Labely | Čeká na |
|---|---|---|---|
| #9 | Načtení mapy z PNG přes stb_image do 2D pole políček *(z týdne 1)* | gameplay | – |
| #18 | Únik paměti z ovladače grafiky: soubor s výjimkami pro LeakSanitizer *(z týdne 1)* | bug | – |
| #33 | Třída `Mesh`: RAII pro VAO, VBO a EBO (rule of five) | engine, learning | – |
| #34 | Zdi z mapy: z mřížky políček postavit 3D bludiště | gameplay, engine | #9, #33, #27 |
| #35 | Start hráče na políčku z mapy | gameplay | #9, #28 |
| #36 | Kolize hráče se zdmi mapy (klouzání po zdi) | gameplay, learning | #34, #29 |

### Pořadí a na co si dát pozor

- **Jonda by měl #26 a #27 udělat hned na začátku týdne.** Bez 3D a perspektivy (#27) nemá Vítek kde ukázat zdi z mapy (#34).
- **Vítek mezitím** dodělá #9 a #33, ty na nikom nečekají. #18 je malý, dá se vložit kamkoli.
- **#33 reviewuje Jonda.** Přesun (`std::move`, `noexcept`) ještě nezná, takže Vítek v PR vysvětlí každou z pěti speciálních funkcí. Je to nejlepší způsob, jak se to Jonda naučí.
- **`main.cpp` mění oba.** Domluvte se, kdo ho kdy upravuje, a před prací vždycky stáhněte aktuální `main` (viz [WORKFLOW.md](WORKFLOW.md), krok 1). Ušetříte si konflikty.
- **Rozhraní mezi pohybem a kolizí** (#29 a #36) si domluvte předem: pohyb spočítá „kam chci jít“, kolize řekne „kam opravdu můžu“.
- **Nový `.cpp` soubor** (`Camera.cpp`, `Mesh.cpp`, `Level.cpp`) se musí připsat do `add_executable` v `CMakeLists.txt`, jinak linker hlásí `undefined reference`.

---

## 🧠 Co pochopit

Stejně jako v týdnu 1: cílem není kostka ani bludiště, ale **pochopit tyhle věci**. Odpovědi na otázky si napiš do zápisku v `docs/notes/`.

### 1. Souřadnicové prostory a matice model, view, projection

Každý vrchol projde cestou od „kde je v modelu“ až po „kde je na obrazovce“. Na každý krok je jedna matice:

| Matice | Co dělá | V Unity |
|---|---|---|
| **model** | posune, otočí a zvětší objekt **ve světě** | `Transform` objektu (position, rotation, scale) |
| **view** | posune celý svět tak, aby kamera byla v počátku a dívala se dopředu | `Transform` kamery (ale obráceně!) |
| **projection** | udělá perspektivu: vzdálené věci jsou menší | nastavení kamery: Field of View, Clipping Planes |

Ve vertex shaderu se pak násobí `projection * view * model * pozice`. **Čte se zprava doleva:** nejdřív model, pak view, nakonec projection.

Analogie: **model** je, kam postavíš nábytek v pokoji. **View** je, kam si stoupneš s foťákem. **Projection** je objektiv foťáku.

**Otázky:**
- Proč view matice posouvá svět opačně, než se hýbe kamera? (Když jdeš dopředu, svět se hýbe dozadu.)
- Co dělají parametry `near` a `far` v `glm::perspective`? Co se stane, když je `near` 0?
- Proč se v týdnu 1 kreslilo do roztaženého čtverce a jak to vyřeší poměr stran v projekci?
- K čemu je **depth test** a co se kreslí bez něj?

📖 [Coordinate Systems – learnopengl.com](https://learnopengl.com/Getting-started/Coordinate-Systems), [Depth testing](https://learnopengl.com/Advanced-OpenGL/Depth-testing)

### 2. FPS kamera: yaw a pitch

Kamera si pamatuje **pozici** a dva úhly: **yaw** (otočení doleva a doprava, jako když vrtíš hlavou „ne“) a **pitch** (nahoru a dolů, jako když kýváš „ano“). Z nich se pomocí `sin` a `cos` spočítá **směr pohledu** a z něj view matice (`glm::lookAt`).

V Unity to dělá `transform.Rotate` a `transform.forward` za tebe. Tady to spočítáš sám, a proto tomu budeš rozumět.

**Otázky:**
- Proč se pitch omezuje na −89° až 89°? Co se rozbije při přesně 90°?
- Pohyb myši (`xrel`) už je „kolik za tenhle snímek“. Má se násobit `dt`? Proč ne?
- Proč úhly v `glm` počítáme v **radiánech**? (Znáš z `glm::rotate` u trojúhelníku.)

📖 [Camera – learnopengl.com](https://learnopengl.com/Getting-started/Camera)

### 3. Pohyb ve směru pohledu a délka vektoru

Když držíš W, hráč jde **tam, kam se dívá**, ne „na sever“. Potřebuješ dva vektory: **dopředu** (ze yaw, bez pitch, aby se nelétalo) a **doprava** (`glm::cross` dopředu a nahoru). WASD je pak jen součet těchto vektorů.

**Háček:** W + D najednou dá vektor délky √2 ≈ 1,41, takže diagonálně běžíš o 41 % rychleji. Řešení je **normalizace** (vektor zkrátíš na délku 1). V Unity je to `Vector3.normalized`.

**Otázky:**
- Proč nesmíš normalizovat nulový vektor (nic nedržíš)? Co by vyšlo?
- Proč je rychlost v „metrech za sekundu“ a násobí se `dt`? (Stejně jako `Time.deltaTime` v Unity.)

📖 [Camera – learnopengl.com](https://learnopengl.com/Getting-started/Camera), část o pohybu

### 4. Přesun (move) a `std::vector`

Třída `Mesh` (#33) vlastní OpenGL objekty stejně jako `Shader`. Kopírování zakážeme, přesun povolíme. Tento týden je čas **pochopit, co přesun doopravdy dělá**:

- **Kopie** = vyrobíš druhou krabici se stejným obsahem.
- **Přesun** = přestěhuješ obsah do nové krabice a ze staré zbyde prázdná (číslo 0, kterou destruktor nesmaže).

`std::vector<Mesh>` při růstu stěhuje své prvky do větší paměti. Když je move konstruktor `noexcept`, vektor je přesune. Když není, pokusí se je kopírovat, a to u `Mesh` nejde.

V C# tohle neřešíš: objekty jsou reference a paměť uklízí garbage collector. V C++ objekt **je** svá data a vlastník je vždycky jen jeden.

**Otázky:**
- Co přesně dělá `std::move`? (Spoiler: sám nic nepřesouvá.)
- Proč po přesunu musí mít starý objekt v sobě 0?
- Proč `std::vector` potřebuje `noexcept` move konstruktor?

📖 [learncpp – Move constructors and move assignment](https://www.learncpp.com/cpp-tutorial/move-constructors-and-move-assignment/), [learncpp – std::move](https://www.learncpp.com/cpp-tutorial/stdmove/), [learncpp – std::vector](https://www.learncpp.com/cpp-tutorial/introduction-to-stdvector-and-list-constructors/)

### 5. Kolize s mřížkou

Shora je naše bludiště **2D mřížka**, takže kolize je jednoduchá: „je na políčku, kam chci jít, zeď?“. Hráč ale není bod, je to kruh s poloměrem, jinak by strčil hlavu do zdi.

Trik na **klouzání po zdi**: pohyb řešíš **po osách zvlášť**. Nejdřív zkusíš posun v ose x. Když narazí, x zrušíš. Pak totéž v ose z. Když jdeš šikmo do zdi, jedna osa se zastaví a druhá jede dál. V Unity tohle dělá `CharacterController.Move`.

**Otázky:**
- Proč by bez dělení na osy hráč u zdi úplně zamrzl?
- Co se stane, když je `dt` obrovské a hráč za jeden snímek „přeskočí“ celou zeď? Pomůže omezení `dt` na 0,1 s?

📖 [Collision detection – learnopengl.com](https://learnopengl.com/In-Practice/2D-Game/Collisions/Collision-detection)

---

> ⚠️ **learnopengl.com pořád používá GLFW, my SDL3.** U kamery to znamená: místo GLFW callbacku pro myš čteme `xrel`/`yrel` z [SDL_MouseMotionEvent](https://wiki.libsdl.org/SDL3/SDL_MouseMotionEvent) a místo `glfwGetKey` používáme [SDL_GetKeyboardState](https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState). Matematika je stejná.

---

## 📅 Na konci týdne

- Projdeme spolu **Definition of done** a každý si **projde bludiště** u sebe.
- Každý ukáže **jeden zápisek** a vysvětlí ho tomu druhému (Jonda třeba matice, Vítek kolize).
- Když je M1 hotový, uděláme screenshot do README.
- Co nestihneme, přesuneme do týdne 3. Napíšeme `docs/TYDEN-3.md`, cíl bude začátek **M2 PS2 look**.
