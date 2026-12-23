# Zdroje

Ověřená dokumentace rozdělená podle témat. Každý odkaz byl při psaní (18. 12. 2026, doplňky k týdnu 2 23. 12. 2026) otevřen a zkontrolován, že existuje a obsahuje to, co je u něj napsané. Přednost mají **primární zdroje**, tedy oficiální dokumentace knihoven a nástrojů. Tutoriály jsou doplněk.

Když najdeš dobrý zdroj, přidej ho sem přes PR. Napiš k němu jednou větou, k čemu je dobrý.

---

## 🌱 Kde začít (úplní začátečníci)

Ze všech odkazů níže jsou tyhle nejdůležitější. Kdybys měl přečíst jen pět věcí, přečti tyhle:

1. [learncpp.com](https://www.learncpp.com/): nejlepší bezplatný kurz C++ od úplných základů. Když v C++ něčemu nerozumíš, hledej nejdřív tady.
2. [Game Loop – Game Programming Patterns](https://gameprogrammingpatterns.com/game-loop.html): čtivé vysvětlení, jak funguje každá hra uvnitř.
3. [learnopengl.com – Hello Triangle](https://learnopengl.com/Getting-started/Hello-Triangle): první kreslení na grafické kartě (a předtím [Creating a window](https://learnopengl.com/Getting-started/Creating-a-window)).
4. [Pro Git v češtině](https://git-scm.com/book/cs/v2): oficiální kniha o gitu přeložená do češtiny. Stačí kapitoly 1–3.
5. [Learn Git Branching](https://learngitbranching.js.org/): interaktivní hra, ve které si vyzkoušíš větve a merge naživo.

---

## SDL3: okno, vstup, čas

Hlavní zdroj je oficiální wiki [wiki.libsdl.org/SDL3](https://wiki.libsdl.org/SDL3/FrontPage). Pozor, **na internetu je hodně návodů pro SDL2**, které se od SDL3 v mnoha funkcích liší.

### Inicializace, okno, OpenGL kontext

- [SDL_Init](https://wiki.libsdl.org/SDL3/SDL_Init): inicializace subsystémů SDL (pro nás `SDL_INIT_VIDEO`). V SDL3 vrací `bool`, ne `int`.
- [SDL_Quit](https://wiki.libsdl.org/SDL3/SDL_Quit): úklid všech subsystémů na konci programu.
- [SDL_GetError](https://wiki.libsdl.org/SDL3/SDL_GetError): text poslední chyby SDL. Vypisuj ho vždy, když nějaká SDL funkce selže.
- [SDL_CreateWindow](https://wiki.libsdl.org/SDL3/SDL_CreateWindow): vytvoření okna. Pro OpenGL je nutný flag `SDL_WINDOW_OPENGL`.
- [SDL_GL_SetAttribute](https://wiki.libsdl.org/SDL3/SDL_GL_SetAttribute): nastavení požadavků na OpenGL kontext. Volá se **před** vytvořením okna.
- [SDL_GLAttr](https://wiki.libsdl.org/SDL3/SDL_GLAttr): seznam atributů pro `SDL_GL_SetAttribute` (verze 3.3 = `SDL_GL_CONTEXT_MAJOR_VERSION` / `MINOR_VERSION`, core = `SDL_GL_CONTEXT_PROFILE_MASK`).
- [SDL_GL_CreateContext](https://wiki.libsdl.org/SDL3/SDL_GL_CreateContext): vytvoření OpenGL kontextu pro okno.
- [SDL_GL_DestroyContext](https://wiki.libsdl.org/SDL3/SDL_GL_DestroyContext): zrušení kontextu (v SDL2 se funkce jmenovala `SDL_GL_DeleteContext`).
- [SDL_GL_GetProcAddress](https://wiki.libsdl.org/SDL3/SDL_GL_GetProcAddress): vrací adresy OpenGL funkcí. Předává se do `gladLoadGL`.
- [SDL_GL_SwapWindow](https://wiki.libsdl.org/SDL3/SDL_GL_SwapWindow): prohození front/back bufferu na konci každého snímku.
- [SDL_GL_SetSwapInterval](https://wiki.libsdl.org/SDL3/SDL_GL_SetSwapInterval): zapnutí/vypnutí vsync. Hodí se pro test, jestli delta time funguje i při stovkách FPS.
- [SDL_SetWindowTitle](https://wiki.libsdl.org/SDL3/SDL_SetWindowTitle): změna titulku okna, sem vypisujeme FPS.

### Události a vstup

- [SDL_PollEvent](https://wiki.libsdl.org/SDL3/SDL_PollEvent): vybírání událostí z fronty. Volá se ve `while` cyklu každý snímek.
- [SDL_KeyboardEvent](https://wiki.libsdl.org/SDL3/SDL_KeyboardEvent): struktura události klávesnice (`key`, `scancode`, `repeat`…), z ní se pozná ESC.
- [SDL_GetKeyboardState](https://wiki.libsdl.org/SDL3/SDL_GetKeyboardState): aktuální stav všech kláves. Pro WASD pohyb je lepší než jednotlivé události.
- [SDL_MouseMotionEvent](https://wiki.libsdl.org/SDL3/SDL_MouseMotionEvent): pohyb myši, `xrel` / `yrel` jsou relativní posuny pro FPS kameru.
- [SDL_GetRelativeMouseState](https://wiki.libsdl.org/SDL3/SDL_GetRelativeMouseState): druhá cesta k pohybu myši, vrací součet posunů od posledního volání.
- [SDL_Scancode](https://wiki.libsdl.org/SDL3/SDL_Scancode): seznam všech kláves (`SDL_SCANCODE_W`, `SDL_SCANCODE_LSHIFT`…) pro `SDL_GetKeyboardState`.
- [SDL_SetWindowRelativeMouseMode](https://wiki.libsdl.org/SDL3/SDL_SetWindowRelativeMouseMode): zachycení a skrytí kurzoru, myš pak hlásí jen relativní pohyb.

### Čas

- [SDL_GetTicksNS](https://wiki.libsdl.org/SDL3/SDL_GetTicksNS): počet nanosekund od inicializace SDL. Nejjednodušší cesta k delta time.
- [SDL_GetPerformanceCounter](https://wiki.libsdl.org/SDL3/SDL_GetPerformanceCounter): hodnota nejpřesnějšího dostupného časovače (v „tickách“).
- [SDL_GetPerformanceFrequency](https://wiki.libsdl.org/SDL3/SDL_GetPerformanceFrequency): kolik ticků `SDL_GetPerformanceCounter` je jedna sekunda. Bez ní nejde tick převést na čas.

### Build a přechod ze SDL2

- [README-cmake](https://wiki.libsdl.org/SDL3/README-cmake): jak SDL3 použít z CMake (`find_package(SDL3 REQUIRED CONFIG …)` a target `SDL3::SDL3`).
- [README-migration](https://wiki.libsdl.org/SDL3/README-migration): co se změnilo oproti SDL2. Hodí se, když najdeš starý návod pro SDL2.
- [Lazy Foo' – SDL3 tutoriály](https://lazyfoo.net/tutorials/SDL3/): známé tutoriály SDL, už přepsané pro SDL3. Doplněk k wiki.

---

## OpenGL

### learnopengl.com

> ⚠️ **learnopengl.com používá pro okno a vstup knihovnu GLFW, my používáme SDL3.** Kapitoly o vytvoření okna proto čti jen pro pochopení a místo `glfw*` funkcí použij SDL3 funkce výše. Všechno ostatní (shadery, buffery, textury, kamera, světla) platí beze změny.

- [Creating a window](https://learnopengl.com/Getting-started/Creating-a-window): co je OpenGL kontext a proč potřebujeme glad. Část o GLFW přeskoč.
- [Hello Window](https://learnopengl.com/Getting-started/Hello-Window): první render loop, `glViewport` a `glClear` (okno přes GLFW, u nás SDL).
- [Hello Triangle](https://learnopengl.com/Getting-started/Hello-Triangle): grafická pipeline, VBO, VAO, vertex a fragment shader. **Klíčová kapitola týdne 1.**
- [Shaders](https://learnopengl.com/Getting-started/Shaders): GLSL, uniformy, barvy na vrcholech a třída shaderu, která čte zdroják ze souboru.
- [Transformations](https://learnopengl.com/Getting-started/Transformations): matice a rotace přes glm. Takhle roztočíme trojúhelník.
- [Coordinate Systems](https://learnopengl.com/Getting-started/Coordinate-Systems): matice model, view a projection, `glm::perspective` a první 3D kostka. **Klíčová kapitola týdne 2.**
- [Camera](https://learnopengl.com/Getting-started/Camera): FPS kamera ovládaná myší a WASD, yaw a pitch, omezení pitch na 89° a rychlost krát `deltaTime` (milník M1).
- [Debugging](https://learnopengl.com/In-Practice/Debugging): `glGetError` a debug output, když se nic nevykreslí a nevíš proč.
- [Depth testing](https://learnopengl.com/Advanced-OpenGL/Depth-testing): z-buffer, aby se vzdálené zdi nekreslily přes bližší (M1).
- [Mesh](https://learnopengl.com/Model-Loading/Mesh): třída `Mesh`, která drží VAO, VBO a EBO pohromadě. Vzor pro naši RAII třídu.
- [Collision detection](https://learnopengl.com/In-Practice/2D-Game/Collisions/Collision-detection): kolize AABB s AABB a kruhu s AABB. Shora je naše bludiště 2D, takže matematika sedí.

### Oficiální reference (Khronos)

- [OpenGL 4 Reference Pages](https://registry.khronos.org/OpenGL-Refpages/gl4/): oficiální popis každé OpenGL funkce. U každé je uvedeno, od jaké verze existuje.
- [glGenVertexArrays](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGenVertexArrays.xhtml) / [glBindVertexArray](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBindVertexArray.xhtml): vytvoření a aktivace VAO.
- [glDeleteVertexArrays](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDeleteVertexArrays.xhtml): smazání VAO. Nula a nepoužitá jména se tiše ignorují.
- [glDrawElements](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDrawElements.xhtml): kreslení s indexy (EBO), takže sdílené vrcholy stačí uložit jednou.
- [glEnable](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glEnable.xhtml): zapínání funkcí OpenGL, pro nás hlavně `GL_DEPTH_TEST`.
- [glPolygonMode](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glPolygonMode.xhtml): `GL_LINE` kreslí jen hrany trojúhelníků (wireframe), `GL_FILL` zase plné.
- [glBufferData](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glBufferData.xhtml): nahrání dat vrcholů do VBO.
- [glVertexAttribPointer](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glVertexAttribPointer.xhtml): popis formátu vrcholů (`size`, `stride`, `offset`), který si zapamatuje VAO.
- [glCompileShader](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glCompileShader.xhtml): kompilace shaderu.
- [glGetShaderiv](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGetShader.xhtml): dotaz na `GL_COMPILE_STATUS` a délku logu, tedy jestli kompilace prošla.
- [glGetShaderInfoLog](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glGetShaderInfoLog.xhtml): text chybové hlášky kompilátoru shaderu.
- [glDeleteProgram](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glDeleteProgram.xhtml): uvolnění shader programu, tedy to, co volá destruktor třídy `Shader`.
- [glUniform](https://registry.khronos.org/OpenGL-Refpages/gl4/html/glUniform.xhtml): posílání hodnot do shaderu, např. `glUniformMatrix4fv` pro rotační matici.
- [docs.gl](https://docs.gl/): komunitní, přehlednější verze stejných referencí s přepínáním verzí OpenGL.

---

## glad

- [gen.glad.sh](https://gen.glad.sh/): webový generátor glad2. Nastav **gl 3.3, profil Core**, jazyk C/C++.
- [Dav1dde/glad](https://github.com/Dav1dde/glad): repozitář glad, README popisuje generátor a jeho volby.
- [glad wiki – C](https://github.com/Dav1dde/glad/wiki/C): jak vygenerovaný kód použít, včetně příkladu `gladLoadGL((GLADloadfunc) SDL_GL_GetProcAddress)`.

---

## Další knihovny

- [g-truc/glm](https://github.com/g-truc/glm): matematická knihovna (vektory, matice) se stejnými názvy jako v GLSL.
- [glm manual](https://github.com/g-truc/glm/blob/master/manual.md): podrobný manuál glm (moduly, `glm::rotate`, `glm::perspective`, konfigurační makra).
- [nothings/stb](https://github.com/nothings/stb): sbírka single-header knihoven, z ní použijeme `stb_image.h`.
- [stb_image.h](https://github.com/nothings/stb/blob/master/stb_image.h): dokumentace je přímo v komentáři na začátku souboru (`stbi_load`, `stbi_image_free`, makro `STB_IMAGE_IMPLEMENTATION`).
- [miniaudio – dokumentace](https://miniaud.io/docs/): oficiální dokumentace zvukové knihovny (později, M3).
- [mackron/miniaudio](https://github.com/mackron/miniaudio): repozitář miniaudio.
- [jkuhlmann/cgltf](https://github.com/jkuhlmann/cgltf): single-header načítání glTF modelů (až po M3).
- [ocornut/imgui](https://github.com/ocornut/imgui): Dear ImGui pro debug UI (až po M3).

---

## C++

### Pro začátečníky (learncpp.com)

- [learncpp.com](https://www.learncpp.com/): celý kurz C++ od nuly, kapitolu po kapitole, s příklady a kvízy.
- [Introduction to the compiler, linker, and libraries](https://www.learncpp.com/cpp-tutorial/introduction-to-the-compiler-linker-and-libraries/): co se děje, když „buildíš“, a co dělá překladač a co linker.
- [Header files](https://www.learncpp.com/cpp-tutorial/header-files/): proč máme `.h` a `.cpp` a co do kterého patří.
- [Header guards](https://www.learncpp.com/cpp-tutorial/header-guards/): proč hlavička začíná `#pragma once`.
- [Introduction to smart pointers and move semantics](https://www.learncpp.com/cpp-tutorial/introduction-to-smart-pointers-move-semantics/): srozumitelný úvod do přesunu a chytrých ukazatelů.
- [Move constructors and move assignment](https://www.learncpp.com/cpp-tutorial/move-constructors-and-move-assignment/): jak napsat move konstruktor a move přiřazení, krok za krokem.
- [std::move](https://www.learncpp.com/cpp-tutorial/stdmove/): kdy a proč psát `std::move`.
- [Introduction to std::vector and list constructors](https://www.learncpp.com/cpp-tutorial/introduction-to-stdvector-and-list-constructors/): `std::vector`, pole, které umí růst. Do něj skládáme vrcholy a políčka mapy.

### Reference (cppreference.com)

Cppreference je **přesná, ale stručná** reference, něco jako slovník. Na učení od nuly je lepší learncpp, na ověření detailu cppreference.

- [RAII](https://en.cppreference.com/w/cpp/language/raii): princip „prostředek patří objektu, destruktor ho uvolní“. Základ třídy `Shader`.
- [Rule of three/five/zero](https://en.cppreference.com/w/cpp/language/rule_of_three): kdy třída potřebuje vlastní copy/move konstruktory a přiřazení.
- [Move constructors](https://en.cppreference.com/w/cpp/language/move_constructor): jak funguje move konstruktor a proč má být `noexcept`.
- [Move assignment operator](https://en.cppreference.com/w/cpp/language/move_assignment): move přiřazení, včetně správného uvolnění starého prostředku.
- [std::move](https://en.cppreference.com/w/cpp/utility/move): co `std::move` doopravdy dělá (nic nepřesouvá, jen přetypuje na rvalue).
- [std::exchange](https://en.cppreference.com/w/cpp/utility/exchange): šikovný pomocník pro move konstruktory („vezmi hodnotu a nahraď ji nulou“).
- [std::unique_ptr](https://en.cppreference.com/w/cpp/memory/unique_ptr): chytrý ukazatel s výhradním vlastnictvím. Hodí se pro SDL objekty s vlastním deleterem.
- [std::vector](https://en.cppreference.com/w/cpp/container/vector): reference ke `std::vector` (`push_back`, `size`, `data` pro `glBufferData`).
- [std::sin](https://en.cppreference.com/w/cpp/numeric/math/sin): sinus v radiánech, např. pro houpání kamery.
- [std::fmod](https://en.cppreference.com/w/cpp/numeric/math/fmod): zbytek po dělení pro desetinná čísla. Výsledek má znaménko prvního čísla.
- [std::basic_ifstream](https://en.cppreference.com/w/cpp/io/basic_ifstream): čtení souborů, např. zdrojáků shaderů.
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines): doporučení od autorů C++. Pro nás hlavně pravidla **C.20** (rule of zero: „když nemusíš definovat speciální funkce, nedefinuj je“) a **C.21** (rule of five: „když definuješ nebo smažeš jednu, definuj nebo smaž všechny“).

---

## Programování her

- [Game Loop – Game Programming Patterns](https://gameprogrammingpatterns.com/game-loop.html): proč hra potřebuje smyčku a různé způsoby, jak řídit její čas. **Povinné čtení k týdnu 1.**
- [Update Method – Game Programming Patterns](https://gameprogrammingpatterns.com/update-method.html): jak každý herní objekt dostane svůj `update(dt)`.
- [State – Game Programming Patterns](https://gameprogrammingpatterns.com/state.html): stavové automaty, podle nich naprogramujeme učitele (nepřátele).
- [Fix Your Timestep! – Glenn Fiedler](https://gafferongames.com/post/fix_your_timestep/): variabilní vs. pevný časový krok a akumulátor. Klasický článek o delta time.

### PS2 look (milník M2)

- [Framebuffers – learnopengl.com](https://learnopengl.com/Advanced-OpenGL/Framebuffers): render do vlastního framebufferu (320×240) a jeho roztažení na obrazovku.
- [Textures – learnopengl.com](https://learnopengl.com/Getting-started/Textures): načtení textur přes stb_image a rozdíl `GL_NEAREST` vs. `GL_LINEAR`.
- [Light casters – learnopengl.com](https://learnopengl.com/Lighting/Light-casters): typy světel včetně spotlightu, tedy baterky.
- [Ordered dithering – Wikipedia](https://en.wikipedia.org/wiki/Ordered_dithering): jak funguje dithering pomocí Bayerovy matice.

---

## CMake

- [CMake Tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/index.html): oficiální tutoriál krok za krokem. Ideální, pokud CMake ještě neznáš.
- [find_package](https://cmake.org/cmake/help/latest/command/find_package.html): hledání nainstalovaných knihoven (SDL3, glm), včetně rozdílu Module vs. Config mode.
- [cmake-presets(7)](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html): formát `CMakePresets.json` (`configurePresets`, `buildPresets`), tedy build jedním příkazem.
- [cmake(1)](https://cmake.org/cmake/help/latest/manual/cmake.1.html): příkazová řádka, hlavně `cmake --preset` a `cmake --build --preset`.
- [target_compile_options](https://cmake.org/cmake/help/latest/command/target_compile_options.html): přidání přepínačů kompilátoru (`-Wall -Wextra`, `-fsanitize=address`) k jednomu targetu.
- [target_link_options](https://cmake.org/cmake/help/latest/command/target_link_options.html): přepínače linkeru. ASan musí být i tady, nejen při kompilaci.
- [target_link_libraries](https://cmake.org/cmake/help/latest/command/target_link_libraries.html): připojení knihoven (`SDL3::SDL3`, `glm::glm`, glad) k targetu.
- [add_library](https://cmake.org/cmake/help/latest/command/add_library.html): vytvoření knihovny, např. z `external/glad/src/gl.c`.
- [target_include_directories](https://cmake.org/cmake/help/latest/command/target_include_directories.html): cesty k hlavičkám (`external/glad/include`).
- [cmake-generator-expressions(7)](https://cmake.org/cmake/help/latest/manual/cmake-generator-expressions.7.html): výrazy typu `$<CONFIG:Debug>` pro volby jen pro debug build.
- [CMAKE_EXPORT_COMPILE_COMMANDS](https://cmake.org/cmake/help/latest/variable/CMAKE_EXPORT_COMPILE_COMMANDS.html): generuje `compile_commands.json`, aby editor (clangd) rozuměl projektu.

---

## Editor

- [Visual Studio Code on Linux](https://code.visualstudio.com/docs/setup/linux): oficiální návod na instalaci VS Code, sekce „RHEL, Fedora, and CentOS-based distributions“.
- [clangd (rozšíření pro VS Code)](https://marketplace.visualstudio.com/items?itemName=llvm-vs-code-extensions.vscode-clangd): napovídání a hlídání chyb v C++ přímo v editoru.
- [clangd – Getting started](https://clangd.llvm.org/installation): jak clangd najde `compile_commands.json` (hledá v nadřazených složkách a ve složce `build/`).
- [clangd – Configuration](https://clangd.llvm.org/config.html): konfigurační soubor `.clangd`, např. kde je `compile_commands.json` (`CompilationDatabase`).
- [CMake Tools (rozšíření pro VS Code)](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cmake-tools): build, spuštění a debug z VS Code, umí CMake presety.
- [Get started with CMake Tools on Linux](https://code.visualstudio.com/docs/cpp/cmake-linux): oficiální návod, jak ve VS Code sestavit a ladit CMake projekt.
- [CLion](https://www.jetbrains.com/clion/): alternativní IDE pro C/C++ od JetBrains, zdarma pro nekomerční použití.

---

## Kompilátor a ladění

- [AddressSanitizer – Clang](https://clang.llvm.org/docs/AddressSanitizer.html): co ASan odhalí (use-after-free, přetečení bufferu, double free…) a jak ho zapnout.
- [GCC – Instrumentation Options](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html): popis `-fsanitize=address` a dalších sanitizerů v GCC.
- [google/sanitizers wiki – AddressSanitizer](https://github.com/google/sanitizers/wiki/AddressSanitizer): wiki autorů ASan s ukázkami chybových výpisů a jak je číst.
- [google/sanitizers wiki – LeakSanitizer](https://github.com/google/sanitizers/wiki/AddressSanitizerLeakSanitizer): hlídání úniků paměti a soubor s výjimkami (`leak:<vzor>`, `LSAN_OPTIONS=suppressions=…`), viz issue #18.
- [Debugging with GDB](https://sourceware.org/gdb/current/onlinedocs/gdb.html/): oficiální manuál debuggeru gdb (breakpointy, krokování, výpis proměnných).
- [GCC – Warning Options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html): co přesně zapínají `-Wall` a `-Wextra`.
- [ClangFormat](https://clang.llvm.org/docs/ClangFormat.html): nástroj na automatické formátování kódu.
- [Clang-Format Style Options](https://clang.llvm.org/docs/ClangFormatStyleOptions.html): všechny volby souboru `.clang-format` (`BasedOnStyle`, `IndentWidth`…).

---

## Git a GitHub

### Git

- [Pro Git v češtině](https://git-scm.com/book/cs/v2): kompletní kniha o gitu v češtině. Kapitola 2 = základy, kapitola 3 = větve.
- [Learn Git Branching](https://learngitbranching.js.org/): interaktivní výuka větvení, merge a rebase v prohlížeči.
- [How to Write a Git Commit Message](https://cbea.ms/git-commit/): jak psát dobré zprávy commitů (proč krátký nadpis, proč popis „proč“).
- [gitignore (git-scm)](https://git-scm.com/docs/gitignore): oficiální popis syntaxe `.gitignore`.
- [github/gitignore](https://github.com/github/gitignore): sbírka šablon `.gitignore`, pro nás [C++](https://github.com/github/gitignore/blob/main/C%2B%2B.gitignore) a [CMake](https://github.com/github/gitignore/blob/main/CMake.gitignore).

### GitHub: postup práce

- [GitHub flow](https://docs.github.com/en/get-started/using-github/github-flow): postup branch → commit → PR → review → merge, podle kterého pracujeme.
- [GitHub CLI manual](https://cli.github.com/manual/): dokumentace příkazu `gh` (přihlášení přes `gh auth login` …).
- [gh auth setup-git](https://cli.github.com/manual/gh_auth_setup-git): nastaví git, aby používal přihlášení z `gh`.
- [gh pr create](https://cli.github.com/manual/gh_pr_create): otevření pull requestu z terminálu (`--reviewer`, `--draft`).
- [gh pr checkout](https://cli.github.com/manual/gh_pr_checkout): stažení cizího PR k sobě, abys ho mohl vyzkoušet při review.
- [About pull request reviews](https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/reviewing-changes-in-pull-requests/about-pull-request-reviews): jak funguje review (komentáře, Approve, Request changes).
- [Reviewing proposed changes in a pull request](https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/reviewing-changes-in-pull-requests/reviewing-proposed-changes-in-a-pull-request): jak na GitHubu komentovat řádky a schválit PR.
- [Resolving a merge conflict using the command line](https://docs.github.com/en/pull-requests/collaborating-with-pull-requests/addressing-merge-conflicts/resolving-a-merge-conflict-using-the-command-line): co dělat, když git hlásí konflikt.

### GitHub Actions (CI)

- [Quickstart for GitHub Actions](https://docs.github.com/en/actions/get-started/quickstart): první workflow za pár minut.
- [Workflow syntax for GitHub Actions](https://docs.github.com/en/actions/reference/workflows-and-actions/workflow-syntax): kompletní reference YAML (`on`, `jobs`, `steps`, `jobs.<job_id>.container`).
- [Running jobs in a container](https://docs.github.com/en/actions/how-tos/write-workflows/choose-where-workflows-run/run-jobs-in-a-container): jak pustit job uvnitř Docker kontejneru (`container: image: …`).
- [Events that trigger workflows](https://docs.github.com/en/actions/reference/workflows-and-actions/events-that-trigger-workflows): události jako `pull_request` a `push`.
- [actions/checkout](https://github.com/actions/checkout): akce pro stažení repozitáře v CI.
- [fedora na Docker Hubu](https://hub.docker.com/_/fedora): oficiální image Fedory (`fedora:44`, `fedora:latest`…) pro CI kontejner.

### Issues, milníky, projekty

- [Linking a pull request to an issue](https://docs.github.com/en/issues/tracking-your-work-with-issues/using-issues/linking-a-pull-request-to-an-issue): `Closes #123` v popisu PR zavře issue po mergi.
- [Creating issue dependencies](https://docs.github.com/en/issues/tracking-your-work-with-issues/using-issues/creating-issue-dependencies): vazby „blocked by“ mezi issues.
- [About milestones](https://docs.github.com/en/issues/using-labels-and-milestones-to-track-work/about-milestones): milníky a sledování jejich postupu.
- [About Projects](https://docs.github.com/en/issues/planning-and-tracking-with-projects/learning-about-projects/about-projects): GitHub Projects, naše tabule s úkoly.

---

## Fedora

- [SDL3-devel na packages.fedoraproject.org](https://packages.fedoraproject.org/pkgs/SDL3/SDL3-devel/): informace o balíčku SDL3-devel pro jednotlivé verze Fedory.
- [DNF – Fedora Quick Docs](https://docs.fedoraproject.org/en-US/quick-docs/dnf/): základy správce balíčků `dnf`.

---

## Kreslení map a grafiky

- [GIMP – Pencil](https://docs.gimp.org/3.0/en/gimp-tool-pencil.html): tužka v GIMPu kreslí ostré pixely bez vyhlazování. Pro mapy z PNG nutnost, štětec by vytvořil barvy, které mapa nezná.

---

## Release (milník M5)

- [butler – itch.io](https://itch.io/docs/butler/): oficiální nástroj na nahrávání buildů na itch.io z příkazové řádky.
