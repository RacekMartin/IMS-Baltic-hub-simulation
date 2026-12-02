#include "simlib.h"
#include <cstdio>
#include <vector>

using namespace std;

/**
 * @brief Rozhodnutia a predpoklady
 * - 1TEU = 1kontajner = 1pohyb pri vykladke
 * - vsetky casy su v hodinach [t]
 * - pocet zeriavov potrebny pre vykladku je nase zjednodusenie
 * - v nasom modely sa nespracuva kazdy kontajner pri vykladke samostatne
 *   ale lod naraz donesie XYZ kontajnerov, ktore su nasledne spracovavane hromadne
 * - handling kritickeho stavu je taktiez nase zjednodusenie, nemame overene
 *   realne spravanie pri jednotlivych percentach zaplnenia odkladovej plochy
 */

// ************************************* Konstanty ************************************* //

// PRISTAV
constexpr unsigned long KAPACITA_KOTVISTE = 6;
constexpr unsigned long KAPACITA_JERABU = 21;
constexpr unsigned long KAPACITA_PLOCHY_TEU = 48800; // cela plocha = import, export a prazdne kontajnery

constexpr double INTERVAL_OCEAN_H = 33.06;
constexpr double INTERVAL_FEEDER_H = 17.59;
constexpr unsigned long TEU_OCEAN = 4256; // 8232
constexpr unsigned long TEU_FEEDER = 350; // 311

constexpr double VYKLADKA_OCEAN_MIN = 34.3;
constexpr double VYKLADKA_OCEAN_MAX = 39.3;
constexpr double VYKLADKA_FEEDER_MIN = 5.6;
constexpr double VYKLADKA_FEEDER_MAX = 6.5;

// constexpr double VYKLADKA_OCEAN_MIN = 66.4;
// constexpr double VYKLADKA_OCEAN_MAX = 75.9;
// constexpr double VYKLADKA_FEEDER_MIN = 8.9;
// constexpr double VYKLADKA_FEEDER_MAX = 10.1;


constexpr unsigned long JERABU_OCEAN = 4;
constexpr unsigned long JERABU_FEEDER = 2;

constexpr double KRITICKY_PRAH_PLOCHY = 0.80 * KAPACITA_PLOCHY_TEU;

// CLO
double P_ZLUTA = 0.095;
double P_CERVENA = 0.045;

constexpr double P_SKEN = 0.70;
constexpr double P_FYZ_KONTROLA = 0.30;

double KOEF_CELNI_DOBY = 1.0;

// ODVOZ
constexpr double P_VLAK = 0.35;

constexpr unsigned long VLAK_KAPACITA = 75;
constexpr unsigned long KAMION_KAPACITA = 1;

constexpr double CAKANIE_ZAKAZNIK_H = 92.00;
constexpr double KOEF_RESHUFFLING = 1.25;   // spomalenie odvozu v kritickom stave (+25 %), zdroj zatial nemame

// SIMULACIE
constexpr double ZAHRIVACI_DOBA_H = 720.0;  // 30 dni
constexpr double MERENA_DOBA_H = 8760.0;    // 1 rok 
constexpr int POCET_REPLIKACI = 5;         // Spriemeruje rozne hodnoty seedu

// ************************************* Fronty, zdroje a statistiky ************************************* //

// FRONTY A LINKY
Queue FrontaKotviste("Fronta lodi na rejde");
Queue FrontaVlak("Kontajnery cakaju na vlak");
Queue FrontaBlokovanaPlocha("Lode cekajici na uvolneni plochy pod 80 %");

Store Kotviste("Kotviste", KAPACITA_KOTVISTE, &FrontaKotviste);
Store Jerab("Jerab", KAPACITA_JERABU);
Store Plocha("Plocha", KAPACITA_PLOCHY_TEU);

// STATISTIKA
Histogram DobaLezania("Doba lezania [h]", 0, 24, 30);
Stat DobaObratuFeeder("Doba obratu lodi [h]");
Stat DobaObratuOcean("Doba obratu oceanske lodi [h]");
Stat DobaCelniKontroly("Doba celni kontroly [h]");
// Ako dlho v priemere bola blokovana vykladka 1 lode kvoli kritickemu stavu
Stat DobaBlokovaniPlochou("Doba blokovani lodi plochou [h]");

// Kedze tieto zdroje pozierame hromadne, tak TStat je vhodnejsi nez Stat
TStat StatObsazenostPlochy("Obsazenost plochy [TEU]");
TStat StatObsazenostKotviste("Obsazenost kotviste");
TStat StatObsazenostJerabu("Obsazenost jerabu");
// Ako sa system nachadzal v kritickom stave
TStat StavNad80Pct("Podil casu zaplneni >= 80 %");

// Flag ci chceme statistiky alebo nie
bool statistiky_aktivni = false;

// ************************************* Pomocne funkce  ************************************* //

// Zobudi blokovane lode, ak plocha klesla pod 80 %. Vola ju kontajner po uvolneni plochy.
inline void ZkontrolujOdblokovaniLodi() {
    while (Plocha.Used() < KRITICKY_PRAH_PLOCHY && !FrontaBlokovanaPlocha.Empty()) {
        Process* lod = static_cast<Process*>(FrontaBlokovanaPlocha.GetFirst()); // vyberie prvu z fronty
        if (lod != nullptr) {
            lod->Activate(); // naplanuje ju na aktualny cas (Lod sa este raz sama skontroluje)
        }
    }
}

// Zapise aktualny stav do TStat. Treba volat po KAZDEJ zmene stavu (po Enter/Leave),
// inak TStat nevie, ako dlho hodnota platila.
inline void AktualizujStatistikyZdroju() {
    if (!statistiky_aktivni) return;
    StatObsazenostPlochy(Plocha.Used());
    StatObsazenostKotviste(Kotviste.Used());
    StatObsazenostJerabu(Jerab.Used());
    StavNad80Pct(Plocha.Used() >= KRITICKY_PRAH_PLOCHY ? 1.0 : 0.0);
}

// Udalost v case ZAHRIVACI_DOBA_H: vynuluje statistiky a zapne zber (koniec zahrievania)
class ResetPoZahrati : public Event {
    void Behavior() override {
        // StatN sa nuluje s aktualnou dlzkou fronty (inak by sa predpokladalo, ze je prazdna)
        FrontaKotviste.StatN.Clear(FrontaKotviste.Length());
        FrontaKotviste.StatDT.Clear();
        FrontaVlak.StatN.Clear(FrontaVlak.Length());
        FrontaVlak.StatDT.Clear();
        FrontaBlokovanaPlocha.StatN.Clear(FrontaBlokovanaPlocha.Length());
        FrontaBlokovanaPlocha.StatDT.Clear();

        DobaLezania.Clear();
        DobaObratuFeeder.Clear();
        DobaObratuOcean.Clear();
        DobaBlokovaniPlochou.Clear();
        DobaCelniKontroly.Clear();

        StatObsazenostPlochy.Clear();
        StatObsazenostKotviste.Clear();
        StatObsazenostJerabu.Clear();
        StavNad80Pct.Clear();

        statistiky_aktivni = true;
        AktualizujStatistikyZdroju(); // zapise vychodiskovy stav po zahrievani
    }
};

// Denny zaznam stavu plochy do CSV (len pre vybrane scenare, 1. replikacia)
FILE* f_ts = nullptr;
const char* aktualni_scenar_ts = "";

class SledovacCasoveRady : public Event {
    void Behavior() override {
        if (f_ts != nullptr && Time >= ZAHRIVACI_DOBA_H) {
            double zaplneni_pct = 100.0 * Plocha.Used() / KAPACITA_PLOCHY_TEU;
            int nad_80 = (Plocha.Used() >= KRITICKY_PRAH_PLOCHY) ? 1 : 0;
            fprintf(f_ts, "%s;%.1f;%.2f;%lu;%d;%lu\n",
                         aktualni_scenar_ts,
                         Time - ZAHRIVACI_DOBA_H,
                         zaplneni_pct,
                         static_cast<unsigned long>(Plocha.Used()),
                         nad_80,
                         static_cast<unsigned long>(FrontaKotviste.Length() + FrontaBlokovanaPlocha.Length()));
        }
        Activate(Time + 24.0); // dalsi zaznam o den
    }
};

// ************************************* Procesy  ************************************* //

// Jeden kontajner (1 TEU): clo -> cakanie na zakaznika -> odvoz -> uvolnenie plochy
class Kontejner : public Process {
    void Behavior() override {
        double zaciatok = Time;
        double linka = Random(); // 0..1 urcuje farbu pruhu

        // Colna kontrola (Wait = zjednodusenie, kapacita skenerov/timov sa nemodeluje)
        if (linka < P_CERVENA) {                        // cerveny pruh
            if (Random() < P_SKEN) {
                Wait(Uniform(8.0, 36.0) * KOEF_CELNI_DOBY);   // sken
            } else {
                Wait(Uniform(24.0, 72.0) * KOEF_CELNI_DOBY);  // fyzicka kontrola
            }
        } else if (linka < P_CERVENA + P_ZLUTA) {       // zlty pruh
            Wait(Uniform(2.0, 24.0) * KOEF_CELNI_DOBY);
        } else {                                        // zeleny pruh
            Wait(Uniform(1.0, 3.0));
        }

        if (statistiky_aktivni) {
            DobaCelniKontroly(Time - zaciatok);
        }

        // Cakanie na zakaznika; v kritickom stave (plocha >= 80 %) spomalene o reshuffling
        double koef_reshuffling = (Plocha.Used() >= KRITICKY_PRAH_PLOCHY) ? KOEF_RESHUFFLING : 1.0;
        Wait(Exponential(CAKANIE_ZAKAZNIK_H) * koef_reshuffling);

        // Odvoz: vlak (35 %) alebo kamion (65 %)
        if (Random() < P_VLAK) {
            if (FrontaVlak.Length() + 1 < VLAK_KAPACITA) {
                FrontaVlak.Insert(this); // vlak este nie je plny -> cakam
                Passivate();
            } else {
                // som posledny, vlak je plny: zobudim ostatnych (VLAK_KAPACITA - 1) a uvolnim miesto za vsetkych
                for (unsigned long i = 0; i < VLAK_KAPACITA - 1; i++) {
                    Process* p = static_cast<Process*>(FrontaVlak.GetFirst());
                    if (p != nullptr) {
                        p->Activate();
                    }
                }
                Leave(Plocha, VLAK_KAPACITA);
                AktualizujStatistikyZdroju();
                ZkontrolujOdblokovaniLodi();
            }
        } else {
            Leave(Plocha, KAMION_KAPACITA);
            AktualizujStatistikyZdroju();
            ZkontrolujOdblokovaniLodi();
        }

        if (statistiky_aktivni) {
            DobaLezania(Time - zaciatok); // dwell time: vylozenie -> odvoz (clo + cakanie + zber na vlak)
        }
    }
};

// Jedna lod: kotvisko -> (blokovanie pri 80 %) -> plocha -> zeriavy -> vykladka -> vznik kontajnerov
class Lod : public Process {
    unsigned long pocet_jerabu;
    unsigned long pocet_teu;
    double vykladka_min;
    double vykladka_max;

public:
    Lod(unsigned long jeraby, unsigned long teu_pocet, double v_min, double v_max)
        : pocet_jerabu(jeraby), pocet_teu(teu_pocet), vykladka_min(v_min), vykladka_max(v_max) {}

    void Behavior() override {
        double prichod_lodi = Time;

        Enter(Kotviste, 1); // caka vo fronte, kym je volne kotvisko
        AktualizujStatistikyZdroju();

        // Blokovanie: ak je plocha >= 80 %, lod stoji na kotvisku a caka, kym plocha klesne pod 80 %
        double zacatek_blokovani = Time;
        while (Plocha.Used() >= KRITICKY_PRAH_PLOCHY) {
            FrontaBlokovanaPlocha.Insert(this);
            Passivate(); // zobudi ju ZkontrolujOdblokovaniLodi(); potom sa while overi znova
        }
        if (statistiky_aktivni) {
            DobaBlokovaniPlochou(Time - zacatek_blokovani);
        }

        Enter(Plocha, pocet_teu); // rezervacia miesta pre vsetky TEU z lode
        AktualizujStatistikyZdroju();

        Enter(Jerab, pocet_jerabu);
        AktualizujStatistikyZdroju();

        Wait(Uniform(vykladka_min, vykladka_max)); // vykladka

        Leave(Jerab, pocet_jerabu);
        Leave(Kotviste, 1);
        AktualizujStatistikyZdroju();

        if (statistiky_aktivni) {
            double celkovy_obrat = Time - prichod_lodi;
            if (pocet_teu == TEU_OCEAN) {
                DobaObratuOcean(celkovy_obrat);
            } else {
                DobaObratuFeeder(celkovy_obrat);
            }
        }

        // Po vylozeni vznikne pre kazdy TEU jeden proces Kontejner
        for (unsigned long i = 0; i < pocet_teu; ++i) {
            (new Kontejner)->Activate();
        }
    }
};

// Generator lodi: v exponencialnych intervaloch vytvara nove lode
class GeneratorLodi : public Event {
    double stredni_interval_h;
    unsigned long pocet_jerabu;
    unsigned long pocet_teu;
    double vykladka_min;
    double vykladka_max;

public:
    GeneratorLodi(double interval_h, unsigned long jeraby, unsigned long teu_pocet, double v_min, double v_max)
        : stredni_interval_h(interval_h),
          pocet_jerabu(jeraby),
          pocet_teu(teu_pocet),
          vykladka_min(v_min),
          vykladka_max(v_max) {}

    void Behavior() override {
        (new Lod(pocet_jerabu, pocet_teu, vykladka_min, vykladka_max))->Activate();
        Activate(Time + Exponential(stredni_interval_h)); // naplanuje dalsi prichod
    }
};

// ************************************* Experimenty  ************************************* //

struct ScenarCla {
    const char* nazev;
    double p_zluta;
    double p_cervena;
    double koef_celni_doby;
    bool ulozit_casovou_radu;
};

int main() {
    SetCalendar("cq"); // kalendar vhodny pre velky pocet udalosti

    vector<ScenarCla> scenare = {
        {"01_Zakladni_EU_prumer", 0.095, 0.045, 1.0, true},
        {"02_Mirne_zprisneni",    0.150, 0.070, 1.3, false},
        {"03_Zvysene_kontroly",   0.220, 0.100, 1.6, false},
        {"04_Stredni_restrikce",  0.300, 0.150, 2.0, true},
        {"05_Vysoke_restrikce",   0.400, 0.200, 2.4, false},
        {"06_Kriticke_restrikce", 0.500, 0.250, 2.8, true}
    };

    FILE* f_csv = fopen("experimenty_clo.csv", "w");
    f_ts = fopen("casova_rada_plocha.csv", "w");
    if (f_csv == nullptr || f_ts == nullptr) {
        Print("Chyba: nepodarilo sa otvorit vystupne subory.\n");
        return 1;
    }
    fprintf(f_csv,
        "scenar;p_zelena_pct;p_zluta_pct;p_cervena_pct;koef_celni_doby;"
        "prum_celni_cas_h;prum_dwell_time_h;"
        "prum_plocha_teu;prum_plocha_pct;max_plocha_pct;"
        "cas_nad_80_pct;hodin_nad_80;"
        "prum_obrat_feeder_h;prum_obrat_ocean_h;prum_blokovani_plochou_h;"
        "prum_cekani_rejda_h;max_fronta_rejda;"
        "prum_vyuziti_kotviste_pct;prum_vyuziti_jerabu_pct;max_fronta_vlak\n");
    fprintf(f_ts, "scenar;cas_h;zaplneni_pct;obsazeno_teu;nad_80_flag;fronta_lodi_celkem\n");

    Print("Spustam experimenty vplyvu colnych restrikcii...\n");

    for (const auto& sc : scenare) {
        P_ZLUTA         = sc.p_zluta;
        P_CERVENA       = sc.p_cervena;
        KOEF_CELNI_DOBY = sc.koef_celni_doby;
        double p_zelena = 1.0 - P_ZLUTA - P_CERVENA;

        // Sumy cez replikacie (na konci sa delia poctom replikacii)
        double sum_celni_h = 0.0, sum_dwell_h = 0.0;
        double sum_plocha_teu = 0.0, sum_max_plocha_teu = 0.0;
        double sum_podil_nad_80 = 0.0;
        double sum_obrat_feeder = 0.0, sum_obrat_ocean = 0.0, sum_blokovani_plochou = 0.0;
        double sum_cekani_rejda = 0.0, sum_max_fronta_rejda = 0.0;
        double sum_kotviste = 0.0, sum_jeraby = 0.0, sum_max_vlak = 0.0;

        for (int rep = 0; rep < POCET_REPLIKACI; ++rep) {
            RandomSeed(1000 + rep * 10); // rovnake seedy pre vsetky scenare -> opakovatelnost
            statistiky_aktivni = false;

            Init(0, ZAHRIVACI_DOBA_H + MERENA_DOBA_H);

            // Vycistenie zdrojov a frontov z predchadzajucej replikacie
            Kotviste.Clear();
            Jerab.Clear();
            Plocha.Clear();
            FrontaKotviste.Clear();
            FrontaVlak.Clear();
            FrontaBlokovanaPlocha.Clear();

            // Dva generatory lodi (oceanske a feeder)
            (new GeneratorLodi(INTERVAL_OCEAN_H, JERABU_OCEAN, TEU_OCEAN, VYKLADKA_OCEAN_MIN, VYKLADKA_OCEAN_MAX))
                ->Activate(Time + Exponential(INTERVAL_OCEAN_H));
            (new GeneratorLodi(INTERVAL_FEEDER_H, JERABU_FEEDER, TEU_FEEDER, VYKLADKA_FEEDER_MIN, VYKLADKA_FEEDER_MAX))
                ->Activate(Time + Exponential(INTERVAL_FEEDER_H));

            (new ResetPoZahrati)->Activate(ZAHRIVACI_DOBA_H);

            // Casova rada len z 1. replikacie vybranych scenarov
            if (rep == 0 && sc.ulozit_casovou_radu) {
                aktualni_scenar_ts = sc.nazev;
                (new SledovacCasoveRady)->Activate(ZAHRIVACI_DOBA_H);
            } else {
                aktualni_scenar_ts = "";
            }

            Run();

            AktualizujStatistikyZdroju(); // uzavrie posledny casovy usek v TStat

            sum_celni_h           += (DobaCelniKontroly.Number() > 0) ? DobaCelniKontroly.MeanValue() : 0.0;
            sum_dwell_h           += (DobaLezania.stat.Number() > 0) ? DobaLezania.stat.MeanValue() : 0.0;
            sum_plocha_teu        += StatObsazenostPlochy.MeanValue();
            sum_max_plocha_teu    += StatObsazenostPlochy.Max();
            sum_podil_nad_80      += StavNad80Pct.MeanValue();
            sum_obrat_feeder      += (DobaObratuFeeder.Number() > 0) ? DobaObratuFeeder.MeanValue() : 0.0;
            sum_obrat_ocean       += (DobaObratuOcean.Number() > 0) ? DobaObratuOcean.MeanValue() : 0.0;
            sum_blokovani_plochou += (DobaBlokovaniPlochou.Number() > 0) ? DobaBlokovaniPlochou.MeanValue() : 0.0;
            sum_cekani_rejda      += (FrontaKotviste.StatDT.Number() > 0) ? FrontaKotviste.StatDT.MeanValue() : 0.0;
            sum_max_fronta_rejda  += FrontaKotviste.StatN.Max();
            sum_kotviste          += StatObsazenostKotviste.MeanValue();
            sum_jeraby            += StatObsazenostJerabu.MeanValue();
            sum_max_vlak          += FrontaVlak.StatN.Max();
        }

        // Priemery cez replikacie a prepocet na %
        double n = static_cast<double>(POCET_REPLIKACI);
        double prum_plocha_pct = 100.0 * (sum_plocha_teu / n) / KAPACITA_PLOCHY_TEU;
        double max_plocha_pct  = 100.0 * (sum_max_plocha_teu / n) / KAPACITA_PLOCHY_TEU;
        double cas_nad_80_pct  = 100.0 * (sum_podil_nad_80 / n);
        double hodin_nad_80    = MERENA_DOBA_H * (sum_podil_nad_80 / n);
        double kotviste_pct    = 100.0 * (sum_kotviste / n) / KAPACITA_KOTVISTE;
        double jeraby_pct      = 100.0 * (sum_jeraby / n) / KAPACITA_JERABU;

        fprintf(f_csv,
            "%s;%.1f;%.1f;%.1f;%.2f;%.2f;%.2f;%.1f;%.2f;%.2f;%.2f;%.1f;%.2f;%.2f;%.2f;%.2f;%.1f;%.2f;%.2f;%.1f\n",
            sc.nazev,
            p_zelena * 100.0,
            sc.p_zluta * 100.0,
            sc.p_cervena * 100.0,
            sc.koef_celni_doby,
            sum_celni_h / n,
            sum_dwell_h / n,
            sum_plocha_teu / n,
            prum_plocha_pct,
            max_plocha_pct,
            cas_nad_80_pct,
            hodin_nad_80,
            sum_obrat_feeder / n,
            sum_obrat_ocean / n,
            sum_blokovani_plochou / n,
            sum_cekani_rejda / n,
            sum_max_fronta_rejda / n,
            kotviste_pct,
            jeraby_pct,
            sum_max_vlak / n);

        Print("Scenar: %-22s | Plocha: %5.1f %% | Nad 80 %%: %5.1f %% (%6.1f h) | Obrat feeder: %5.1f h | Obrat ocean: %5.1f h\n",
              sc.nazev, prum_plocha_pct, cas_nad_80_pct, hodin_nad_80, sum_obrat_feeder / n, sum_obrat_ocean / n);
    }

    fclose(f_csv);
    fclose(f_ts);
    Print("Hotovo! Vysledky su v experimenty_clo.csv a casova_rada_plocha.csv\n");
    return 0;
}
