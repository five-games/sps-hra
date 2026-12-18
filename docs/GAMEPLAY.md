# Herní design (gameplay)

> 📝 **Stav: návrh (Jonáš).** Ještě to probereme s Vítkem. Co není rozhodnuté, je v kapitole [8. Otevřené otázky](#8-otevřené-otázky). Až se na něčem domluvíme, přepíšeme to sem, aby tenhle dokument vždycky popisoval **aktuální** verzi hry.

---

## 1. Hra v kostce

Je pozdě v noci. Student stojí v parku před **naší školou** a zjistí, že si ve třídě zapomněl **ISIC**. Vydá se pro něj do zamčené, temné školy. Najde baterku a zbraň. Pak se chodbou rozlehne **pískání** a učitel **Jirka Vyhořelý** ho omráčí. Probudí se na druhém konci školy v temné tělocvičně. Teď se musí dostat **až do nejvyššího patra do své třídy**, najít ISIC, sehnat klíče od východu a **utéct**. Cestou řeší hádanky, sbírá klíče a vyhýbá se učitelům, z nichž každý umí hráči ublížit jinak.

| | |
|---|---|
| **Žánr** | Hororová FPS (z pohledu první osoby), spíš o přežití a schovávání než o střílení |
| **Místo** | Naše skutečná škola v noci + park před ní. Víc pater, šatny, kabinety, tělocvična, třídy. |
| **Cíl** | Dojít do své třídy v nejvyšším patře pro **ISIC**, najít **klíče k východu** a utéct ze školy. |
| **Nepřátelé** | **Učitelé.** Hlavní je **Jirka Vyhořelý** (píská). Další učitelé mají **každý jinou schopnost**, jak hráči ublížit. |
| **Hráč má** | **Baterku**, **zbraň** s malým počtem nábojů, **zdraví**, **peníze** (na automaty) a klíče. |
| **Inspirace** | Pískající učitel jako v *Baldi's Basics*. Atmosféra *Vietcong* (katakomby), UI *Hobo: Tough Life*. Viz [kapitola 6](#6-artstyle). |

---

## 2. Průchod hrou krok za krokem

### Prolog: cesta pro vybavení (bez nebezpečí)

Prolog hráče naučí ovládání a dá mu baterku a zbraň. Ještě ho tu nic neohrožuje.

| # | Kde | Co se stane | Co to potřebuje naprogramovat |
|---|---|---|---|
| 1 | **Park před školou**, pozdě v noci | Hráč se objeví (spawn) a zjistí, že zapomněl ISIC. | Venkovní mapa, start hráče, úvodní text |
| 2 | **Hlavní dveře → chodba** | Hráč vejde hlavními dveřmi do školy a jde do šatny. | Dveře, přechod mezi mapami (venek → škola) |
| 3 | **Šatna** | Prohledává **skříňky**. V jedné najde **baterku**. | Interakce (klávesa „použít“), skříňky, inventář, baterka |
| 4 | **Kabinet učitele Sedého** | Vyjde ze šaten a v kabinetu najde **zbraň**. | Sbírání předmětů, zbraň a náboje |
| 5 | **Chodba** | Ozve se **pískání**. Učitel **Jirka Vyhořelý** hráče **omráčí**: obrazovka zčerná. | **Skriptovaná událost** (spouštěč v místě / po sebrání zbraně), zvuk, zatmívačka |

### Hlavní část: cesta nahoru

| # | Kde | Co se stane | Co to potřebuje naprogramovat |
|---|---|---|---|
| 6 | **Temná tělocvična** na druhé straně školy | Hráč se probudí, má **baterku a zbraň**. Odtud začíná skutečná hra. | Přesun hráče do jiné mapy se zachováním inventáře |
| 7–8 | **Chodby, schodiště, místnosti, patro po patru** | Hráč postupuje nahoru. **Řeší hádanky**, **sbírá klíče** a odemyká dveře. **Učitelé** ho hledají, každý s jinou schopností. | Víc pater, klíče a zamčené dveře, hádanky, nepřátelé (stavový automat + schopnosti), zdraví, smrt |
| 9 | **Chodby** | Na chodbách stojí **automaty**. Za **peníze** hráče **vyléčí**. | Peníze, automat (interakce → odečíst peníze → přidat zdraví) |
| 10 | **Jeho třída v nejvyšším patře** | Najde **ISIC** a pak **klíče od východu**. Musí se dostat k východu. | Cílové předměty, podmínka „mám ISIC + klíče“ |
| konec | **Východ** | Hráč se dostane ven, **hra končí** (výhra). | Konec hry, závěrečná obrazovka |

---

## 3. Postavy

### Hráč

Student naší školy. Žádné speciální schopnosti. Spoléhá na baterku, opatrnost a pár nábojů.

### Jirka Vyhořelý (hlavní nepřítel)

- Učitel, který po škole **píská**. Pískání je hlavní zvukové varování, že je někde blízko (inspirace *Baldi's Basics*). Hráč ho má **slyšet dřív, než ho uvidí**.
- V prologu hráče **omráčí**. Jde o skriptovanou událost, kterou nejde odvrátit.
- V hlavní části hráče hledá. Chování řídí **stavový automat** (viz níže).

### Další učitelé

Každý učitel má **jinou schopnost, jak hráči ublížit**. Konkrétní učitele a schopnosti ještě vymyslíme. Jen pro inspiraci, **nic z toho není rozhodnuté**:

- učitel, který **slyší i obyčejnou chůzi** (hráč se musí plížit),
- učitel, který **vybíjí baterku** nebo **zhasíná světla**, když je blízko,
- učitel, který je **rychlý, ale ve tmě nevidí** (pomůže zhasnout baterku),
- učitel, který **zamyká dveře** a mění cestu.

### Učitel Sedý

V prologu se objevuje jeho **kabinet**, kde hráč najde zbraň. Jestli bude ve hře i jako postava, je otevřená otázka.

### Jak budou učitelé fungovat (technicky)

Všichni učitelé budou mít **stejný základ**, stavový automat:

```
          slyší zvuk                 vidí hráče
 BLOUDÍ ───────────────▶ SLYŠÍ ─────────────────▶ PRONÁSLEDUJE
   ▲  (náhodné body      (jde k místu               │   │
   │   na mapě)            zvuku)                   │   │ je blízko
   │                         │                      │   ▼
   │      nic nenašel        │     ztratil hráče    │  ÚTOČÍ
   └─────────────────────────┴──────────────────────┘   │
                                                        │ hráč utekl
                                                        └──▶ PRONÁSLEDUJE
```

- **Bloudí**: chodí mezi body na mapě. Jirka přitom **píská**.
- **Slyší**: hráč vydal zvuk (běh, výstřel, bouchnutí skříňkou), učitel jde na místo, odkud zvuk přišel.
- **Pronásleduje**: vidí hráče a jde za ním. Když ho delší dobu nevidí, vrátí se k bloudění.
- **Útočí**: je u hráče a ublíží mu, a to **podle své schopnosti**.

Různí učitelé se budou lišit **parametry** (rychlost, jak daleko slyší a vidí, kolik ubírají) a **schopností**. Díky tomu bude nový učitel hlavně **obsah** (nastavení + model + zvuky), a ne pokaždé nový systém. Viz [kapitola 7](#7-rozsah-a-milníky).

📖 [State – Game Programming Patterns](https://gameprogrammingpatterns.com/state.html)

---

## 4. Mechaniky (herní systémy)

| Systém | Popis | Poznámka |
|---|---|---|
| **Pohyb** | FPS kamera, WASD + myš, chůze / běh | Běh dělá hluk, ten učitelé slyší. |
| **Interakce** | Klávesa „použít“ (např. `E`) na věc před hráčem: otevřít skříňku nebo dveře, sebrat předmět, použít automat | Jeden obecný systém pro všechno, na co jde kliknout. |
| **Inventář** | Baterka, zbraň, náboje, klíče, peníze, ISIC | Zobrazený v UI (viz kapitola 6). |
| **Baterka** | Spotlight z pozice kamery, zapnout / vypnout | Hlavní zdroj světla. Vybíjí se? → otevřená otázka. |
| **Zbraň** | Málo nábojů, střelba dělá hluk | Co dělá s učiteli? → otevřená otázka. |
| **Zdraví** | Učitelé ubírají zdraví, na nule hráč umírá | Co po smrti? → otevřená otázka. |
| **Peníze a automaty** | Automaty na chodbách vyléčí za peníze | Kde hráč bere peníze? → otevřená otázka. |
| **Klíče a dveře** | Zamčené dveře se otevřou správným klíčem | Hlavní způsob, jak řídit cestu hráče školou. |
| **Hádanky** | Cestou je potřeba vyřešit hádanky | Jaké? → otevřená otázka. |
| **Patra** | Škola má víc pater, hráč jde po schodech | Každé patro = jedna mapa (PNG). Schody = přechod na jinou mapu. |
| **Skriptované události** | Na určitém místě nebo po určité akci se něco stane (pískání, omráčení, přesun do tělocvičny) | Spouštěče („trigger“) na políčkách mapy. |
| **Učitelé (nepřátelé)** | Stavový automat + schopnost | Viz kapitola 3. |
| **Konec hry** | Výhra = útěk s ISICem. Prohra = smrt. | Závěrečná obrazovka, menu. |

---

## 5. Mapa

- **Podle skutečné školy.** Půdorysy pater překreslíme podle reality (chodby, šatny, kabinety, tělocvična, třídy). Navíc **park před školou**.
- **Každé patro = jeden PNG obrázek**, kde **1 pixel = 1 políčko** (viz [PLAN.md](PLAN.md), kapitola 2, „Level jako obrázek“). Park je taky jedna „mapa“.
- Barva pixelu říká jen, **co** na políčku je (zeď, dveře, skříňka, automat…). **Konkrétní** vlastnosti, třeba který klíč otevírá které dveře, co je ve které skříňce nebo kde je hádanka, se budou muset zapsat zvlášť, například do malého textového souboru ke každé mapě. Navrhneme v milníku M3.

---

## 6. Artstyle

### Inspirace

- **Vietcong, úrovně v katakombách / tunelech**: tma, úzké a stísněné prostory, málo světla, hrubé textury, nízký počet polygonů. Hráč vidí jen kousek před sebou.
- **Hobo: Tough Life**: odtud chceme hlavně **styl UI**.

> ⚠️ Jsou to jen **inspirace**, ne zdroj materiálu. Z těchto her **nebereme žádné textury, modely, zvuky ani grafiku UI**. Všechno si uděláme sami. Hru chceme vydat na itch.io (M5) a cizí assety bychom použít nesměli.

### Jak toho dosáhneme technicky

To je přesně „PS2 look“ z [PLAN.md](PLAN.md) (milník M2):

| Cíl | Technika |
|---|---|
| Hrubý, starý obraz (éra kolem roku 2003) | Render do malého framebufferu (320×240) + `GL_NEAREST` |
| Tma a stísněnost jako v katakombách | Mlha do černa, málo světel, **baterka jako hlavní světlo** (spotlight) |
| Omezené barvy, „zrnitost“ | Dithering, omezená paleta |
| Skutečná škola | Textury můžeme udělat z **vlastních fotek školy**, zmenšených a s omezenou paletou |
| Low-poly | Jednoduché tvary: zdi z mřížky, učitelé zatím jako jednoduché modely nebo „billboardy“ (2D obrázek otočený vždy k hráči) |

### UI (inspirace Hobo: Tough Life)

Co má UI ukazovat (návrh):
- **zdraví**,
- **náboje**,
- **peníze**,
- stav **baterky** (pokud se bude vybíjet),
- **inventář** (klíče, ISIC…),
- nápověda k interakci („E – otevřít skříňku“).

Jak přesně UI vypadá, navrhneme obrázkem (mockup) před milníkem M3.

---

## 7. Rozsah a milníky

Hra je teď **větší** než původní plán: víc pater, víc učitelů, hádanky, peníze, prolog. Abychom ji dokončili, držíme se pravidla z [PLAN.md](PLAN.md): **do M3 postavit každý systém jednou, potom už jen přidávat obsah.**

| Milník | Co z gameplaye |
|---|---|
| **M1 Bludiště** | Jedno patro z PNG, chození, kolize. |
| **M2 PS2 look** | Tma, mlha, baterka, artstyle. |
| **M3 Vertical slice** | **Celý příběh ve zkrácené verzi, každý systém aspoň jednou:** park → šatna (baterka) → kabinet (zbraň) → pískání a omráčení → tělocvična → **1 patro nahoru** s **Jirkou**, **1 klíčem**, **1 hádankou** a **1 automatem** → třída (ISIC) → klíče → útěk. Plus UI, zdraví, smrt, menu. |
| **M4 Obsah** | Celá škola (všechna patra podle reality), **další učitelé** se schopnostmi, další hádanky a klíče, zvuky, lekačky, ladění obtížnosti. |
| **M5 Release** | Windows build, itch.io. |

> ⚠️ **Varování k rozsahu:** I zkrácená verze v M3 obsahuje hodně systémů (interakce, inventář, klíče, hádanka, peníze, patra, skriptované události, AI, UI). Pro dva začátečníky je **1–2 měsíce na M3 ambiciózní**. Když nebudeme stíhat, škrtáme **obsah** (méně pater, méně učitelů), ne kvalitu. Hádanky a automaty jsou první kandidáti na zjednodušení.

---

## 8. Otevřené otázky

K probrání s Vítkem. Když něco rozhodneme, přepíšeme to výš a odsud to smažeme.

- [ ] **Délka hry**: původně 10–15 minut. S víc patry to bude víc. Kolik chceme?
- [ ] **Zbraň**: co udělá učiteli? Omráčí ho na pár sekund, zažene ho, nebo nic (jen hluk)? Kde se berou náboje?
- [ ] **Peníze**: kde je hráč najde (skříňky, zem, za hádanky)? Kolik stojí léčení?
- [ ] **Smrt**: začíná hráč od začátku, od začátku patra, nebo od posledního automatu (checkpoint)?
- [ ] **Baterka**: vybíjí se? Dají se najít baterie?
- [ ] **Hádanky**: jaké konkrétně? (kód k zámku, správné pořadí vypínačů, rovnice na tabuli…)
- [ ] **Učitelé**: kolik jich bude a jaké mají schopnosti? Bude učitel Sedý i postava?
- [ ] **Patra**: kolik pater má škola a které místnosti v nich budou hratelné?
- [ ] **Postavy podle skutečných učitelů**: hru chceme veřejně vydat (M5). Necháme jména a podobu, nebo je pozměníme? Zeptáme se jich?
