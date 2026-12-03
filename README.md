# Prístavný terminál a nadväznosť na vnútrozemie (T6)

**Simulačná štúdia: pripravenosť európskeho terminálu na sprísnenie colných podmienok (Baltic Hub, Gdansk)**

Autori: Aleš Recman (xracmaa00), Martin Raček (xracekm00)

Dátum: 2. 12. 2026

## 1 Úvod

Kontajnerový terminál mení dávkový príchod tisícov kontajnerov z jednej lode na plynulý odvoz po jednotlivých kusoch. Medzičlánkom je skladová plocha a rozhodujúcou veličinou je doba, počas ktorej kontajner na ploche leží (angl. dwell time). Ak sa táto doba predĺži, plocha sa zapĺňa a terminál sa môže dostať do stavu, keď musí obmedziť vykládku lodí.

Jedným z dôvodov predĺženia doby ležania je colné konanie. Základnou otázkou štúdie je pripravenosť európskeho terminálu na sprísnenie colných podmienok. Skúmame ju na importnej časti terminálu Baltic Hub v Gdansku. Ide o veľký terminál na vonkajšej hranici EÚ, cez ktorý vstupuje do Únie import zo zámoria, a jeho prevádzkové údaje sú verejne dostupné. Sledujeme, ako terminál zvládne vyšší podiel kontrolovaných kontajnerov a dlhšie kontroly. Odpoveď hľadáme v týchto čiastkových otázkach:

1. Ako sa so sprísnením kontrol predĺži priemerná doba ležania importného kontajnera a ako vzrastie priemerná obsadenosť plochy?
2. Akú časť roka strávi terminál v kritickom stave, teda pri obsadenosti plochy aspoň 80 %?
3. Ako dlho musia lode kvôli plnej ploche čakať na vykládku?

Z výsledkov ďalej určujeme, do akej úrovne sprísnenia terminál pracuje bez výrazného obmedzenia. Modelujeme iba import, export a prázdne kontajnery uvažujeme ako konštantnú záťaž plochy (kapitola 3.1).

Výsledky ukazujú, že terminál zvládne sprísnenie do úrovne stredných reštrikcií bez výrazného obmedzenia vykládky lodí. Čas v kritickom stave a zdržanie lodí rastú nelineárne a pri najprísnejších scenároch prudko.

### 1.1 Zdroje faktov

Údaje pochádzajú z týchto skupín zdrojov:

- **Prevádzkovateľ a vlastník terminálu:** oficiálne stránky Baltic Hub (špecifikácia terminálu, týždenný prehľad doby ležania, správa o udržateľnosti za rok 2022, správy o nových linkách) a profil terminálu od vlastníka PSA International [2] až [7]
- **Odborný portál o prístave:** štatistiky prekládky terminálu za rok 2025 [1]
- **Odborné práce:** simulačná štúdia skladovej plochy kontajnerového terminálu [8], diplomová práca z TU Delft o výkone terminálu pri vysokom zaplnení plochy (2023) [9] a článok o colných kontrolách v EÚ (2025) [10]
- **Medzinárodné inštitúcie:** Svetová banka, Logistics Performance Index 2023 [11], a štúdia Európskej komisie o kombinovanej doprave [12]
- **Colné konanie v Gdansku:** údaje o colnom úrade na termináli [13], prehľad colných pruhov od špeditéra [14] a rozhovor s colníkom v Rádiu Gdańsk z roku 2018 [15]

Postupy sa v jednotlivých prístavoch líšia, preto sme projekt konzultovali s Richardom Ballabášom, konateľom firmy TITRANS Tibor Ballabáš, s.r.o. Jeho skúsenosti z dopravy nám pomohli pochopiť fungovanie terminálu ako celku a navrhnúť Petriho sieť.

## 2 Fakty

### 2.1 Terminál Baltic Hub

- Baltic Hub je kontajnerový terminál v prístave Gdansk v Poľsku. V roku 2025 preložil 2 767 287 TEU, čo je o 23,4 % viac ako v roku 2024 [1].
- Tretie hlbokomorské nábrežie T3 bolo otvorené v júni 2025 a zvýšilo ročnú kapacitu terminálu o 1,5 mil. TEU na 4,5 mil. TEU [1].
- Číselné údaje sme sa snažili čerpať z obdobia po otvorení T3. Nie vždy sa to podarilo, preto pri údajoch uvádzame rok, ku ktorému sa vzťahujú.

### 2.2 Lode a nábrežie

- V roku 2025 terminál obslúžil 763 zastavení lodí, z toho 265 hlbokomorských [1]. Zvyšných 498 zastavení v modeli označujeme ako lode typu feeder.
- Terminál má 6 kontajnerových kotvísk, nábrežie dlhé 2 017 m a 21 nábrežných žeriavov [2].
- Kapacita lodí sa líši. Oceánska loď MSC Maura na linke Albatros má kapacitu 16 464 TEU [4], feeder lode linky ONE majú približne 1 100 TEU [5]. **Kapacita lode však nie je počet TEU vyložených pri jednom zastavení.**
- Výkon nábrežného žeriavu je 27,1 pohybu za hodinu pred zmenou kotvenia a 31,0 pohybu za hodinu po nej [8].

### 2.3 Skladová plocha

- Skladovacia kapacita plochy je 97 600 TEU [3]. Zahŕňa aj exportné a prázdne kontajnery.
- Na ploche pracuje 52 žeriavov RTG a eRTG, na železničnej strane 4 žeriavy RMG a na T3 automatizované žeriavy aRMG, ktorých presný počet sa nám nepodarilo overiť [3].
- Priemerná doba ležania importného kontajnera je 5,71 dňa (priemer za tri mesiace), exportného 7,48 dňa a prázdneho 10,39 dňa [6]. Dokument neuvádza rok, ide však o údaj priamo od prevádzkovateľa, preto ho považujeme za najdôveryhodnejší.
- Pre porovnanie: Svetová banka uvádza pre import v poľských prístavoch priemernú dobu ležania 10,3 dňa a medián 6,4 dňa. Údaje pochádzajú z roku 2022 a platia pre celé Poľsko, nie iba pre Gdansk [11].
- S rastúcim využitím plochy pribúda presunov kontajnerov, ktoré blokujú prístup k hľadanému kontajneru (reshuffling), a klesá výkon terminálu. Pri termináli so žeriavmi RTG nastáva výrazný pokles pri využití plochy okolo 85 %, pri termináli s prenášačmi (straddle carrier) okolo 80 % [9].

### 2.4 Colné konanie

- Colné kontroly sa delia do troch pruhov: zelený znamená prepustenie bez ďalšej kontroly, žltý dokladovú kontrolu a červený fyzickú kontrolu [14]. **Fyzická kontrola zahŕňa aj röntgenové skenovanie** [13].
- V EÚ sa pri dovoze v priemere vykonáva dokladová kontrola na 9,5 % a fyzická kontrola na 4,5 % dovážaného tovaru [10]. Ide o priemer členských štátov, nie o údaj pre Gdansk.
- Podľa údajov colného úradu priamo na termináli (Gdańsk OC Terminal Kontenerowy) trvá dokladové vybavenie typicky niekoľko hodín až jeden pracovný deň a fyzická kontrola vrátane röntgenu môže pridať jeden až dva dni [13].
- Colník v Gdansku v roku 2018 uviedol, že úplná fyzická kontrola obsahu kontajnera by mohla trvať dva dni [15].

### 2.5 Odvoz do vnútrozemia

- 35 % kontajnerov odchádza z terminálu po železnici a 65 % kamiónmi. Údaj pochádza zo správy za rok 2022 [7].
- V kombinovanej doprave pripadá na jednu prepravnú jednotku v priemere 1,5 TEU, pri železnici a ceste 1,4 až 1,55 TEU (referenčný rok 2011) [12].
- Železničná časť terminálu má 5,25 km koľají a maximálna dĺžka vlaku je 750 m [2].

### 2.6 Čo sa nepodarilo nájsť

Nasledujúce údaje nie sú verejne dostupné alebo sme ich nenašli. V kapitole 3 ich nahrádzame hypotézami.

- Rozdelenie doby ležania na colné konanie, čakanie na zákazníka a nakládku. Poznáme iba celkovú priemernú dobu ležania bez definície a roka
- Podiel zeleného, žltého a červeného pruhu v Gdansku. Dostupný je iba priemer EÚ
- Rozdelenie červeného pruhu na skenovanie a ručnú kontrolu
- Presné doby kontroly v jednotlivých pruhoch, dostupné sú iba všeobecné odhady
- Pravdepodobnosť prechodu zo žltého do červeného pruhu a kapacita colnej inšpekcie (skenery, tímy fyzických kontrol)
- Počet žeriavov nasadených na jednu loď a podiel kapacity lode, ktorý sa pri zastavení vyloží
- Pravidlá terminálu pri preplnení plochy a presné spomalenie práce pri vyššej obsadenosti
- Počet TEU na vlak a na kamión. Štúdia Európskej komisie uvádza iba priemer na prepravnú jednotku

## 3 Koncepcia modelu

Ide o diskrétny model systému hromadnej obsluhy. Obslužnými zdrojmi sú kotviská, nábrežné žeriavy a skladová plocha. Fronty vznikajú na rejde (lode čakajúce na kotvisko), na kotvisku (lode čakajúce na uvoľnenie plochy alebo na žeriavy) a pri vlaku (kontajnery čakajúce na naplnenie súpravy).

### 3.1 Rozsah a zjednodušenia

Model pokrýva iba importný tok: príchod lode, vykládku, colné konanie, čakanie na zákazníka a odvoz. Základnou jednotkou je 1 TEU, pričom predpokladáme 1 TEU = 1 kontajner = 1 pohyb žeriavu. Všetky časy sú v hodinách.

- **Export a prázdne kontajnery** tvoria konštantnú záťaž plochy. Pre import vyhradzujeme 50 % kapacity plochy, teda 48 800 TEU.
- **1 TEU = 1 kontajner.** Veľkú časť kontajnerov tvoria v skutočnosti 40-stopové kontajnery (2 TEU), takže skutočný počet pohybov žeriavu je nižší ako počet TEU.
- **Loď prináša naraz N TEU.** Miesto na ploche si loď rezervuje už na začiatku vykládky a kontajnery vzniknú naraz až po jej skončení. Skutočný **podiel vyloženej kapacity lode** nepoznáme, preto N kalibrujeme (kapitola 3.4).
- **Počet žeriavov na loď** je pevný: 4 pre oceánsku loď a 2 pre feeder. Loď sa začne vykladať, až keď je voľný celý tento počet žeriavov. Ide o náš odhad, pretože reálne prideľovanie žeriavov sme nenašli. Toto zjednodušenie môže mierne skresliť dobu obratu lodí.
- **Stroje na ploche a brána** nie sú modelované, pretože sa zameriavame na colné konanie a plochu.
- **Colná kontrola je len čakanie**, ktorého dĺžka závisí od pruhu. Kapacitu skenerov ani tímov fyzickej kontroly nemodelujeme, pretože tieto údaje nie sú dostupné. **Neskúmame teda úzke miesto colnej inšpekcie, ale vplyv dĺžky colného konania na systém.**
- **Čakanie na zákazníka** predstavuje čas od skončenia colného konania po odvoz (doklady, objednanie dopravy, príjazd kamiónu alebo zaradenie do vlaku). Modelujeme ho exponenciálnym rozdelením so stredom odvodeným z doby ležania a upraveným kalibráciou.
- **Kritický stav** nastáva pri obsadenosti importnej plochy aspoň 80 %, teda 39 040 TEU. Vtedy novo zakotvená loď nezačne vykladať, drží kotvisko a čaká, kým obsadenosť neklesne pod prah. Zároveň sa čakanie kontajnera na zákazníka predĺži 1,25-krát kvôli **reshufflingu**, ktorý reprezentuje pomalší výdaj kontajnerov z preplnenej plochy.
- **Odvoz:** kamión odváža 1 TEU a odchádza ihneď. Vlak odváža 75 TEU a kontajnery čakajú na ploche, kým sa súprava nenaplní. Kapacitu vlaku sme odhadli na 50 prepravných jednotiek pri maximálnej dĺžke vlaku 750 m [2], čo pri 1,5 TEU na jednotku [12] dáva 75 TEU.
- **Príchody lodí** sú náhodné s exponenciálnymi intervalmi, ktorých stred vychádza z ročných počtov zastavení. Predpokladáme rovnomerné rozloženie počas celého roka.

### 3.2 Petriho sieť

![Petriho sieť modelu](images/petriho_siet.png)

Petriho sieť opisuje tri procesy: generátor lodí, loď a kontajner. Generátory vytvárajú oceánske a feeder lode. Loď zaberie kotvisko, overí obsadenosť plochy, rezervuje miesto na ploche a potrebný počet žeriavov, vyloží sa a uvoľní kotvisko aj žeriavy. Každý vyložený kontajner prejde jedným z colných pruhov, čaká na zákazníka a odchádza kamiónom alebo vlakom, čím uvoľní miesto na ploche.

V Petriho sieti je reshuffling samostatný prechod Exp(24,5 h), teda 25 % z čakania na zákazníka Exp(98 h). V implementácii je to násobok 1,25 tohto čakania. Obe riešenia majú rovnakú strednú hodnotu.

### 3.3 Parametre

| Prvok | Hodnota v modeli | Odvodenie | Typ |
| --- | --- | --- | --- |
| Príchody oceánskych lodí | Exp(33,06 h) | 8 760 h / 265 zastavení [1] | výpočet zo zdroja |
| Príchody feeder lodí | Exp(17,59 h) | 8 760 h / 498 zastavení [1] | výpočet zo zdroja |
| Kotviská | 6 | [2] | zdroj |
| Nábrežné žeriavy | 21 | [2] | zdroj |
| Žeriavy na loď (k) | 4 oceán, 2 feeder | vlastný odhad | hypotéza |
| Kapacita plochy pre import | 48 800 TEU | 50 % z 97 600 TEU [3] | hypotéza |
| Prah kritického stavu | 80 %, teda 39 040 TEU | nižšia z hodnôt 80 až 85 % [9] | odvodené zo zdroja |
| Import na zastavenie (N) | 4 256 TEU oceán, 350 TEU feeder | ročný import približne polovica prekládky [1] | kalibrácia |
| Doba vykládky | U(34,3; 39,3) h oceán, U(5,6; 6,5) h feeder | N / (k x 31,0) až N / (k x 27,1) [8] | výpočet |
| Podiel pruhov v základnom scenári | zelený 86 %, žltý 9,5 %, červený 4,5 % | priemer EÚ [10], zelený je zvyšok | zdroj |
| Doba v zelenom pruhu | U(1; 3) h | spracovanie colného vyhlásenia | hypotéza |
| Doba v žltom pruhu | U(2; 24) h | niekoľko hodín až pracovný deň [13] | zdroj |
| Doba v červenom pruhu, sken | U(8; 36) h | žltý pruh a čas navyše [13], [15] | odvodené zo zdroja |
| Doba v červenom pruhu, fyzická kontrola | U(24; 72) h | jeden až dva dni navyše [13], dva dni [15] | odvodené zo zdroja |
| Delenie červeného pruhu | 70 % sken, 30 % fyzická kontrola | bez zdroja | hypotéza |
| Koeficient dĺžky kontroly | 1,0 až 2,8, iba žltý a červený pruh | scenáre experimentov | parameter experimentu |
| Čakanie na zákazníka | Exp(98 h) | prvý odhad Exp(137,04 h) = 5,71 dňa [6] | kalibrácia |
| Reshuffling | 1,25-násobok čakania na zákazníka v kritickom stave | vlastný odhad | hypotéza |
| Podiel odvozu | vlak 35 %, kamión 65 % | [7], rok 2022 | zdroj |
| Kapacita vlaku | 75 TEU | 50 jednotiek na 750 m [2], 1,5 TEU na jednotku [12] | odvodené zo zdroja |
| Kapacita kamiónu | 1 TEU | 1 TEU = 1 kontajner | zjednodušenie |
| Zahrievanie, meraná doba, replikácie | 720 h, 8 760 h, 25 behov | seed = 1000 + 10 x číslo replikácie | voľba |

### 3.4 Kalibrácia

Základný scenár má zodpovedať reálnej prevádzke terminálu. Prvé odhady zo zdrojov dávali výsledky, ktoré realite nezodpovedali, preto sme dve hodnoty upravili. Odchýlky sú spôsobené hlavne našimi hypotézami a zjednodušeniami modelovaného systému. Po kalibrácii sme hodnoty v experimentoch už nemenili.

| Hodnota | Prvý odhad | Po kalibrácii | Dôvod úpravy |
| --- | --- | --- | --- |
| Import na zastavenie, oceán | 8 232 TEU (50 % kapacity lode [4]) | 4 256 TEU | ročný import zodpovedá približne polovici prekládky |
| Import na zastavenie, feeder | 550 TEU (50 % kapacity lode [5]) | 350 TEU | rovnako ako vyššie |
| Čakanie na zákazníka | Exp(137,04 h) | Exp(98 h) | celkový čas TEU na ploche zodpovedá reálnej dobe ležania |

**Import na zastavenie.** Pri prvom odhade by ročný import dosiahol 265 x 8 232 + 498 x 550 = 2 455 380 TEU, teda 89 % celej prekládky terminálu za rok 2025. To je v rozpore s predpokladom, že import tvorí približne polovicu prekládky. Hodnoty N sme preto znížili tak, aby ročný import dosiahol 265 x 4 256 + 498 x 350 = 1 302 140 TEU, čo je 47,1 % prekládky.

**Čakanie na zákazníka.** Doba ležania 5,71 dňa je celý čas kontajnera na ploche, teda vrátane colného konania a nakládky. V modeli navyše loď rezervuje miesto na ploche pre všetky svoje TEU už na začiatku vykládky. Vážený priemer času od rezervácie po vznik kontajnera je približne 32,7 h. Pri pôvodnej hodnote by tak TEU v modeli blokovalo plochu približne 175 h, teda 7,3 dňa, čo je výrazne viac ako v skutočnosti. Čakanie na zákazníka sme preto znížili na 98 h. Celkový čas TEU na ploche je potom 32,7 h + 4,3 h (clo) + 98 h + približne 1 h (vlak a reshuffling), teda približne 136 h = 5,7 dňa, čo zodpovedá reálnej dobe ležania.

### 3.5 Implementácia

Model je napísaný v C++ s knižnicou SIMLIB. Prekladá sa príkazom `make` a experimenty sa spúšťajú príkazom `make run`. Výsledky sa ukladajú do súborov `experimenty_clo.csv` a `casova_rada_plocha.csv`, grafy vytvára skript `graph_maker.py`.

- **Zdroje** sú objekty `Store`: kotviská (kapacita 6, s frontou lodí na rejde), žeriavy (21) a plocha (48 800 TEU). Proces si zaberie `n` miest pomocou `Enter` a vráti ich pomocou `Leave`. Ak miesta nie sú voľné, čaká vo fronte.
- **Loď** je proces. Zaberie kotvisko, a ak je plocha v kritickom stave, čaká vo fronte blokovaných lodí. Potom zaberie miesto na ploche pre všetky svoje TEU, zaberie potrebný počet žeriavov, počká dobu vykládky a uvoľní kotvisko aj žeriavy. Nakoniec vytvorí proces `Kontejner` pre každé TEU. Miesto na ploche ostáva obsadené, kým kontajnery neodídu.
- **Kontajner** je proces. Náhodne sa priradí do colného pruhu a počká príslušnú dobu (pri žltom a červenom pruhu vynásobenú koeficientom scenára). Potom čaká na zákazníka a odíde kamiónom alebo vlakom, čím uvoľní miesto na ploche.
- **Blokovanie lodí:** pri obsadenosti plochy aspoň 80 % sa loď vloží do fronty a uspí (`Passivate`). Pri každom uvoľnení plochy sa skontroluje, či obsadenosť klesla pod prah, a ak áno, čakajúce lode sa prebudia. Každá loď podmienku po prebudení overí znova. Počas čakania loď drží kotvisko.
- **Reshuffling:** ak je plocha v kritickom stave v okamihu, keď kontajner začína čakať na zákazníka, jeho čakanie sa predĺži 1,25-krát.
- **Vlak:** kontajnery určené pre vlak čakajú vo fronte, kým ich nie je 75. Posledný kontajner prebudí ostatné a uvoľní 75 TEU naraz. Kamión uvoľní 1 TEU ihneď.
- **Príchody lodí** vytvárajú dva generátory (oceánske a feeder lode) s exponenciálnymi intervalmi.
- **Štatistiky:** `Stat` pre trvania (doba obratu lode, doba colného konania, doba blokovania lode plochou), `Histogram` pre dobu ležania kontajnera a `TStat` pre stavy v čase (obsadenosť plochy, kotvísk a žeriavov a podiel času v kritickom stave). Čakanie na rejde sa meria štatistikou fronty kotvísk a zahŕňa iba lode, ktoré čakať museli.
- **Experimenty:** rovnaké seedy vo všetkých scenároch zabezpečujú porovnateľnosť scenárov. Po zahrievaní sa štatistiky vynulujú. Pre scenáre 1, 4 a 6 sa z prvej replikácie ukladá časový priebeh obsadenosti plochy s krokom 24 h.

### 3.6 Verifikácia a validácia

**Verifikácia**

- Maximálna obsadenosť plochy je vo všetkých behoch najviac 88,7 %. To zodpovedá teoretickému maximu: loď môže začať vykládku pri obsadenosti tesne pod prahom (39 039 TEU) a pridá najviac 4 256 TEU, teda (39 039 + 4 256) / 48 800 = 88,7 %. Pravidlo blokovania teda funguje a plocha sa nemôže preplniť.
- Pri ladení sme používali behy s 5 replikáciami a sledovali časový priebeh obsadenosti plochy, ktorý ukazuje očakávané skoky pri vykládke lodí a postupný pokles pri odvoze.

**Validácia**

- Príchody lodí, počty kotvísk a žeriavov a výkon žeriavov vychádzajú priamo z údajov o termináli.
- Ročný import v modeli je 1,30 mil. TEU, čo je 47,1 % prekládky terminálu za rok 2025.
- Celkový čas TEU na ploche je približne 5,7 dňa, čo zodpovedá reálnej dobe ležania 5,71 dňa [6].
- V základnom scenári je terminál v kritickom stave 1,2 % roka a loď kvôli ploche čaká v priemere 0,17 h. Terminál teda pri bežnom colnom režime pracuje bez výrazného obmedzenia vykládky, čo považujeme za realistické.
- Prah kritického stavu 80 % zodpovedá nižšej z hodnôt využitia plochy, pri ktorých podľa [9] výrazne klesá výkon terminálu (80 až 85 %).

Obmedzenia validity: model neobsahuje export, preto je vyťaženie kotvísk a žeriavov nižšie ako v skutočnosti. Závery preto platia iba pre importnú časť terminálu.

## 4 Experimenty

### 4.1 Postup experimentovania

Cieľom experimentov je zistiť, ako postupné sprísňovanie colných kontrol ovplyvní plochu a lode. Pripravili sme 6 scenárov. V každom ďalšom scenári rastie podiel kontajnerov v žltom a červenom pruhu a zároveň sa predlžuje doba kontroly v týchto pruhoch. Ostatné parametre modelu sú vo všetkých scenároch rovnaké.

| Scenár | Zelený | Žltý | Červený | Koeficient dĺžky kontroly |
| --- | --- | --- | --- | --- |
| 1 Priemer EÚ (základný) | 86 % | 9,5 % | 4,5 % | 1,0 |
| 2 Mierne sprísnenie | 78 % | 15 % | 7 % | 1,3 |
| 3 Zvýšené kontroly | 68 % | 22 % | 10 % | 1,6 |
| 4 Stredné restrikcie | 55 % | 30 % | 15 % | 2,0 |
| 5 Vysoké restrikcie | 40 % | 40 % | 20 % | 2,4 |
| 6 Kritické restrikcie | 25 % | 50 % | 25 % | 2,8 |

Scenáre 2 až 6 sú hypotetické. Nepredstavujú predpoveď skutočného vývoja, ale postupne rastúcu záťaž, na ktorej sledujeme reakciu terminálu.

Každý scenár sme spustili v 25 replikáciách po 8 760 h (po 720 h zahrievania). Všetky uvedené výsledky sú priemerom 25 replikácií. Sledujeme dobu ležania kontajnera, priemernú a maximálnu obsadenosť plochy, podiel času v kritickom stave a dobu blokovania lode plnou plochou. Doba blokovania je priemer cez všetky lode, teda aj tie, ktoré čakať nemuseli.

### 4.2 Obsadenosť plochy a kritický stav

![Obsadenosť plochy a podiel času v kritickom stave](images/storage_area_during_emergency.png)

Grafy zobrazujú priemernú a maximálnu obsadenosť importnej plochy a podiel času v kritickom stave v jednotlivých scenároch.

- **Priemerná a maximálna obsadenosť:** Priemerná obsadenosť rastie zo 41,9 % v základnom scenári na 54,0 % v scenári 6, teda o 12,1 percentuálneho bodu. Mierny pokles na 41,5 % v scenári 2 je v rozsahu náhodného kolísania. Maximálna obsadenosť je vo všetkých scenároch 87,0 až 88,7 %. Plocha teda vo všetkých scenároch počas špičiek prekračuje prah 80 %, no nikdy sa nezaplní, pretože pravidlo blokovania pozastaví vykládku lodí, kým odvoz neuvoľní miesto.
- **Čas v kritickom stave:** V scenároch 1 a 2 strávi terminál v kritickom stave 1,23 % a 1,27 % roka (108 h a 112 h), v scenároch 3 a 4 1,98 % a 2,86 % roka (174 h a 251 h). V scenári 5 podiel vzrastie na 5,37 % (470 h) a v scenári 6 na 10,05 % roka (880 h), teda približne 37 dní ročne.

Hoci priemerné zaplnenie skladovej plochy rastie vplyvom colných kontrol len mierne, zo 41,9 % na 54,0 %, čas strávený v kritickom režime nad 80 % kapacity stúpne viac než osemnásobne, zo 108 h (1,23 % roka) na 880 h (10,05 % roka). Do úrovne stredných reštrikcií zostáva terminál odolný, kritické preťaženie neprekročí 2,86 % roka (251 h) a maximálne zaplnenie je vo všetkých režimoch obmedzené na približne 87–88,7 % pozastavením vykládky. Pri vysokých a kritických reštrikciách však dlhšie zdržanie zásielok bráni uvoľneniu plochy medzi príchodmi lodí a prístav sa počas viac než desatiny roka potýka s preťažením skladu.

### 4.3 Doba ležania a blokovanie lodí

![Doba ležania a blokovanie lodí plnou plochou](images/teu_customs_conseq.png)

Grafy zobrazujú priemernú dobu ležania kontajnera a priemernú dobu, počas ktorej loď na kotvisku čaká na uvoľnenie plochy.

- **Doba ležania:** Priemerná doba ležania rastie zo 103,3 h (približne 4,3 dňa) v základnom scenári na 141,4 h (približne 5,9 dňa) v scenári 6, teda o 38,1 h (36,9 %). Pri miernom sprísnení je nárast malý, v scenári 2 iba 2,5 h.
- **Blokovanie lodí:** V scenároch 1 a 2 je priemerné zdržanie lode kvôli plnej ploche zanedbateľné (0,17 h a 0,16 h) a do scenára 4 neprekročí 0,50 h. V scenári 5 dosiahne 0,98 h a v scenári 6 2,38 h, teda 14-krát viac ako v základnom scenári. Pri 763 zastaveniach ročne to predstavuje približne 1 800 h zdržania lodí ročne.

Sprísňovanie colných kontrol plynulo predlžuje priemernú dobu zotrvania kontajnerov na ploche z východiskových 103,3 h pri priemere EÚ až na 141,4 h pri kritických restrikciách (+37 %). Terminál Baltic Hub dokáže tento nárast bez výrazného narušenia prevádzky absorbovať až po úroveň stredných restrikcií, keď priemerné blokovanie vykládky lodí plnou plochou neprekročí 0,50 h oproti základným 0,17 h. Za touto hranicou sa však kapacitná rezerva vyčerpá a zdržanie lodí pri móle prudko vzrastie na 0,98 h pri vysokých a 2,38 h pri kritických restrikciách (štrnásťnásobok východiskového stavu), čo ukazuje, že na extrémne colné opatrenia už prístav pripravený nie je.

## 5 Záver

Štúdia skúmala pripravenosť európskeho kontajnerového terminálu na sprísnenie colných podmienok na modeli importnej časti terminálu Baltic Hub. Porovnali sme šesť scenárov od priemeru EÚ po kritické reštrikcie.

1. Priemerná doba ležania importného kontajnera sa predĺži zo 103,3 h na 141,4 h (o 37 %), takmer výlučne kvôli dlhšiemu colnému konaniu. Priemerná obsadenosť plochy vzrastie z 41,9 % na 54,0 %.
2. Čas v kritickom stave (obsadenosť nad 80 %) vzrastie viac než osemnásobne, zo 108 h (1,23 % roka) na 880 h (10,05 % roka, približne 37 dní).
3. Priemerné blokovanie vykládky lode plnou plochou vzrastie zo 0,17 h na 2,38 h, teda 14-násobne, čo pri 763 zastaveniach predstavuje približne 1 800 h zdržania lodí ročne.

Na mierne sprísnenie, zvýšené kontroly a stredné reštrikcie (scenáre 2 až 4) je terminál pripravený. Čas v kritickom stave neprekročí 2,86 % roka a priemerné blokovanie lode zostáva najviac 0,5 h. Pozastavenie vykládky pri plnej ploche vo všetkých scenároch udrží maximálnu obsadenosť pod 89 %, takže plocha sa nikdy nezaplní úplne.

Pri vysokých reštrikciách (scenár 5) sa kapacitná rezerva plochy začína vyčerpávať. Čas v kritickom stave sa takmer zdvojnásobí na 5,37 % roka a blokovanie lode stúpne na takmer hodinu. Na kritické reštrikcie (scenár 6) terminál pripravený nie je.  
Terminál strávi v kritickom stave desatinu roka a lode čakajú na vykládku 14-krát dlhšie ako v základnom stave. Takéto opatrenia by terminál bez navýšenia kapacity plochy alebo zrýchlenia odvozu nezvládol.
Závery platia pre importnú časť terminálu a pri zjednodušeniach z kapitoly 3.1. Model by bolo možné rozšíriť o:

- obmedzenú kapacitu colnej inšpekcie, pri ktorej by kontrolované kontajnery čakali vo fronte na kontrolu,
- export a nakládku lodí, ktoré s importom zdieľajú skladovú plochu aj manipulačnú techniku,
- explicitné modelovanie reshufflingu a kapacity odvozu (kamióny, železnica) namiesto zjednodušeného predĺženia čakania na zákazníka.

## Literatúra

[1] Marine Poland: Baltic Hub: 23% increase in throughput recorded in 2025. https://www.marinepoland.com/baltic-hub-23-increase-in-throughput-recorded-in-2025-2292

[2] PSA International: Baltic Hub, profil terminálu. 2026. https://www.globalpsa.com/wp-content/uploads/2026/04/BALTIC-HUB.pdf

[3] Baltic Hub: Terminal Specifications. https://baltichub.com/en/terminal-specifications

[4] Baltic Hub: Albatros, new ocean service at Baltic Hub. https://baltichub.com/en/news/albatros-new-ocean-service-at-baltic-hub

[5] Baltic Hub: New ONE service in Gdańsk. 9. 9. 2025. https://baltichub.com/en/news/new-one-service-in-gdansk

[6] Baltic Hub: Týždenný prehľad, týždeň 08 (doba ležania kontajnerov). https://baltichub.com/storage/uploads/28a110bc52376a87315903050b0a5371/week08-1.pdf

[7] Baltic Hub: Annual Sustainability Report 2022. https://baltichub.com/storage/uploads/fb3ed336b3b27217fef7fb7921ba4f9a/BH-2022-EN-final.pdf

[8] Simulation-based approach to a more efficient handling strategy for a container terminal storage yard. Most Wiedzy. https://mostwiedzy.pl/pl/publication/download/1/simulation-based-approach-to-a-more-efficient-handling-strategy-for-a-container-terminal-storage-yar_98781.pdf

[9] WIERSMA, S.: Limiting the Performance Loss of an RTG Container Terminal with a Highly Utilized Storage Yard. Diplomová práca, TU Delft, 2023. https://repository.tudelft.nl/file/File_1a60914d-c008-4893-ad06-4ffdba3d58ef?preview=1

[10] HRABČÁK, L., JURAŠEK, M.: Customs Control in the E-Commerce Era. Zborník konferencie Law, Legality, Justice and Jurisprudence, 2025, s. 327-342. https://www.pravst.unist.hr/Portals/0/adam/ContentBlocks/6iQddcCofkib6ZVk9lB9sg/Body/014.-Ladislav-Hrabcak-Martin-Jurasek-327-342.pdf

[11] Svetová banka: Logistics Performance Index 2023, Import delays. https://lpi.worldbank.org/import-delays

[12] Európska komisia: Freight logistics, Lot 2: Combined transport. 2015. https://transport.ec.europa.eu/system/files/2016-09/2015-01-freight-logistics-lot2-combined-transport.pdf

[13] celna24.pl: Gdańsk OC Terminal Kontenerowy (PL322080). https://celna24.pl/en/customs-offices/PL322080

[14] NTL Forwarding: EU customs clearance time, Germany and Poland. https://ntl-forwarding.com/en/blog/eu-customs-clearance-time-germany-poland

[15] Radio Gdańsk: Prześwietlą kontenery i poinformują, czy jest w nich kontrabanda. 15. 1. 2018. https://radiogdansk.pl/wiadomosci/2018/01/15/przeswietla-kontenery-i-poinformuja-czy-jest-w-nich-kontrabanda-nowoczesne-skanery-w-gdanskim-i-gdynskim-porcie/
