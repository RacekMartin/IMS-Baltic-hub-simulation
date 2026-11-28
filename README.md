# Přístavní terminál a návaznost na vnitrozemí – simulační studie (T6)

> Poznámky pro psaní (před odevzdáním smazat):
> - Rozsah se nehodnotí. Piš stručně a tak, aby šlo vše ověřit. Odevzdává se pouze PDF.
> - U každého čísla je zdroj. Fakta (kap. 2) a hypotézy (kap. 3) jsou oddělené.
> - Závěr neobsahuje osobní poznámky ani sebehodnocení.
> - Používej jeden referenční rok (2025) a ověř, že všechna čísla patří do něj.

---

## 1 Úvod

Co sem patří: motivace, cíl, otázky studie a stručný náhled výsledku. Žádné detailní parametry.

### 1.1 Zdroje faktů
Autoři studie, hlavní zdroje (týdenní reporty Baltic Hub, Terminal Specifications, roční statistiky,
články o celním řízení v EU/PL) a případný konzultant. Tady jen přehled zdrojů, odkazy jsou v seznamu literatury.

### 1.2 Cíl studie a výzkumné otázky
- Jak zpřísnění celních kontrol (podíl žlutého a červeného pruhu, kapacita inspekce) ovlivní dobu ležení
  kontejnerů, zaplnění plochy a blokování vykládky lodí?
- Do čeho má terminál investovat jako první?
- Studie se zaměřuje na import. Export a prázdné kontejnery jsou jen konstantní zátěž plochy.

### 1.3 Proč je potřeba model
Vysvětli, proč odpověď není triviální ("metoda pivního tácku"): vliv kontroly na plochu a frontu lodí
vzniká propojením zdrojů (kotviště, jeřáby, plocha, odvoz) a nedá se odhadnout z hlavy ani lineárně.
Zmiň, proč nestačí experiment na reálném terminálu (nelze měnit celní režim).

### 1.4 K čemu jsme dospěli a jak jsme ověřovali
Jeden až dva odstavce: hlavní zjištění (doplnit po experimentech) a způsob ověření modelu
(kalibrace na dobu ležení a zaplnění plochy, Littleův zákon).

---

## 2 Fakta

Co sem patří: pouze ověřitelná data s odkazy. Žádné odhady, žádné vlastní podíly a časy.
Rok všude 2025, případně uveď rok, pokud jde o starší zdroj.

### 2.1 Terminál Baltic Hub
Poloha, rok 2025, přidání terminálu T3, roční přeložení (2 767 287 TEU), podíl na obratu přístavu.

### 2.2 Lodě a nábřeží
Počet zastavení (763, z toho 265 hlubokomořských), počet kotvišť (6), počet jeřábů STS (21),
rozsah rychlosti jeřábů (25 až 38 pohybů/h), jeřáby na jednu loď (horní hranice z literatury).

### 2.3 Skladová plocha
Kapacita plochy (64 000 TEU), průměrné zaplnění a doba ležení z týdenních reportů (rozsah 5,1 až 5,7 dne),
definice doby ležení podle Baltic Hub (pokud nenalezena, napsat to).
Přesun nábřeží – plocha (vozidla) a ukládání (RMG / aRMG na T3), jen jako popis, bez detailního modelu.

### 2.4 Celní řízení
Zelený, žlutý a červený pruh, fyzická kontrola a skenování.
Průměr EU pro import (cca 5 % dokladová, 3,2 % fyzická, vztaženo na deklarace),
dostupná data o době kontroly (WCO 2016 pro Polsko, Porty 24, ECT PrioScan, HMRC/Ipsos).
U každého čísla uveď, zda jde o Polsko, EU nebo jinou zemi.

### 2.5 Odvoz do vnitrozemí
Počet vlaků (9 362) a kamionů (732 810) v roce 2025, podíl železnice (35 %, rok 2022).
Rozdělení odvozu jen z dostupných zdrojů.

### 2.6 Co se nepodařilo najít
Seznam údajů, které nejsou veřejné (rozdělení času vyzvednutí zákazníkem, podíl červené kontroly mezi
skenem a ruční kontrolou, přechod žlutá → červená, kapacita inspekce). Odkaz na kap. 3, kde jsou nahrazeny hypotézou.

---

## 3 Koncepce

Co sem patří: model, jeho zjednodušení, hypotézy a ověření. Zde jsou odhady a kalibrace.

### 3.1 Rozsah a zjednodušení
Žeton = 1 TEU. Modelujeme jen import. Zjednodušení se zdůvodněním: vykládka bez přesunu vozidly po ploše,
export a prázdné kontejnery jako konstantní zátěž plochy, žádné stroje na ploše a žádná brána,
žádný přechod žlutá → červená (nebo volitelná pravděpodobnost q), doba zákazníka až po propuštění
(pesimistické zjednodušení: zpoždění cla se plně přičte k době ležení).

### 3.2 Petriho síť
Tři obrázky (části 1 až 3). K nim popis: lodě a plocha (T1 až T8), celní řízení (T9 až T19),
odvoz (T20 až T25).
Popiš tok žetonu a zpětnou vazbu přes místo Volná plocha, která modeluje blokování vykládky.

### 3.3 Parametry
Jedna tabulka: prvek, hodnota, odvození, stav (zdroj / výpočet / hypotéza / kalibrace).
U každé hypotézy napiš, jak jsme na ni přišli.
- Frekvence lodí z ročních počtů, kotviště, jeřáby.
- k (jeřáby na loď), N (import na zastavení, kontrola: součet = cca 50 % přeložení).
- Doby vykládky z N, k a rychlosti jeřábu.
- Podíly pruhů a doby kontrol (hypotézy vždy označit).
- Kapacita kontroly (ms, mr) a rozdělení červeného pruhu.
- Doba vyzvednutí (T20) a odvoz (podíl kamion/vlak, interval vlaku, dávka B).
- Kapacita plochy pro import K a její odvození.

### 3.4 Kalibrace
Nastavení K a T20 tak, aby základní běh odpovídal reportům Baltic Hub
(doba ležení 5,4 dne, zaplnění plochy). Kalibrace není ověření: uveď, na čem se kalibruje a na čem ověřuje.

### 3.5 Implementace
Stručně: SIMLIB/C++, mapování na Store (vstup a výstup n žetonů), Process pro loď a kontejner,
generování kontejnerů postupně po vykládce, odvoz vlakem jako min(fronta, B).
Co sem nepatří: výpis kódu.

### 3.6 Verifikace a validita
- Verifikace: Littleův zákon na plochu (počet = příchod × doba), obsazení kotvišť a jeřábů v základním běhu,
  kontrola, že fronta na vlak v základním běhu neroste v čase.
- Validita: srovnání základního běhu s reporty (doba ležení, zaplnění plochy), argumentace, proč model
  odpovídá reálnému systému a kde se neshoduje.

---

## 4 Experimenty

Co sem patří: pro každý experiment protokol – cíl, změněný parametr, počet běhů a délka,
výsledky (tabulka nebo graf), dílčí závěr. Změň vždy jen jeden parametr.

### 4.1 Postup a metriky
Metriky: doba ležení, zaplnění plochy, fronta lodí na rejdě / doba blokování vykládky.
Počet replikací, délka běhu, zahřívací fáze, interval spolehlivosti.

### 4.2 Základní běh
Výsledky se základními parametry a srovnání s reporty (viz 3.4 a 3.6).

### 4.3 Experiment 1 – Jeřáby
Počet jeřábů (označení místa Jeřáby) a k.

### 4.4 Experiment 2 – Dvě oceánské lodě naráz
T1 vydá dvě lodě současně (shluk příjezdů).

### 4.5 Experiment 3 – Doba vyzvednutí
Střední hodnota T20, ověření přes Littleův zákon.

### 4.6 Experiment 4 – Odvoz
Pravděpodobnosti T21 / T22 (kamion × vlak) a dávka B.

### 4.7 Experiment 5 – Shlukování příjezdů
Rozvrh plus zpoždění místo Poissonova procesu v T1 a T5.

### 4.8 Experiment 6 – Celní kontrola (hlavní otázka studie)
Změna podílů pruhů (T9 až T11), rozdělení červeného pruhu (T14 / T15), kapacity ms a mr,
případně pravděpodobnost q (žlutá → červená).
Vyhodnoť dobu ležení, zaplnění plochy a blokování vykládky.

### 4.9 Shrnutí experimentů
Tabulka: experiment, změna, vliv na metriky. Bez interpretace, ta patří do závěru.

---

## 5 Závěr

Co sem patří: odpovědi na otázky z 1.2, přehledně a věcně. Bez osobních poznámek a bez hodnocení vlastní práce.

### 5.1 Hlavní zjištění
Vliv zpřísnění kontrol na dobu ležení, plochu a blokování lodí s čísly z kap. 4.

### 5.2 Doporučení k investicím
Která investice má největší efekt a podle čeho (odkaz na konkrétní experimenty).

### 5.3 Omezení studie
Hlavní zjednodušení a hypotézy, které mohou výsledek ovlivnit (např. pesimistické sčítání doby zákazníka,
nepřítomnost přechodu žlutá → červená, hypotézy bez zdroje).

### 5.4 Co by se dalo zjistit dál
Další otázky, které studie otevřela (přechod žlutá → červená, export a prázdné kontejnery,
stroje na ploše a brána, rozdělení doby vyzvednutí z reálných dat).

---

## Literatura
Všechny zdroje z 1.1 a z tabulky v 3.3, každý s odkazem a datem přístupu.
