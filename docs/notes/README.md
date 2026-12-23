# Zápisky

Tahle složka je pro **vlastní zápisky** každého z nás: co jsem se naučil, čemu jsem nerozuměl a jak jsem na to přišel, na co si dát příště pozor.

Nejsou to oficiální dokumentace projektu, takže nemusí být uhlazené. Hlavně ať jsou **vlastními slovy**. Když to umíš vysvětlit, tak tomu rozumíš.

## Pojmenování

```
jmeno-tema.md
```

Například:

- `jonda-delta-time.md`
- `jonda-raii-shader.md`
- `vitek-cmake-presety.md`
- `vitek-asan.md`

Všechny zápisky jsou přímo v `docs/notes/`, bez podsložek. Díky jménu na začátku je hned vidět, čí zápisek to je.

Nápady na hru, které ještě nejsou v [GAMEPLAY.md](../GAMEPLAY.md), si můžeš psát do `jmeno-napady.md`. Až se na nich domluvíme, přesunou se do GAMEPLAY.md.

## Co tu už je

| Zápisek | O čem |
|---|---|
| [jonda-okno.md](jonda-okno.md) | `engine::Window`: SDL3, OpenGL kontext, glad, pořadí kroků (#4) |
| [jonda-shadery.md](jonda-shadery.md) | Jak používat třídu `engine::Shader` (#7) |
| [jonda-vbo-vao.md](jonda-vbo-vao.md) | VBO, VAO, stride, offset, barvy vrcholů (#8) |
| [jonda-napady.md](jonda-napady.md) | Nápady na hru k probrání |

## Co do zápisku dát

- **O co jde**, jednou dvěma větami.
- **Jak to funguje**, klidně s malým příkladem nebo nákresem.
- **Na čem jsem se zasekl** a jak jsem to vyřešil (chybová hláška, která mě zdržela hodinu, sem patří).
- **Odkazy**, ze kterých jsem čerpal.

Zápisky se přidávají normálně přes PR, stačí rychlé review. Čtení zápisků toho druhého je dobrý způsob, jak se naučit i to, co jsi sám nedělal.
