#include "simlib.h"
#include <cstdio>
#include <vector>

// --- Kapacity obslužných zdrojů (Baltic Hub 2025 – importní část) ---
constexpr unsigned long KAPACITA_KOTVISTE   = 6;
constexpr unsigned long KAPACITA_JERABU     = 21;
constexpr unsigned long KAPACITA_PLOCHY_TEU = 50000;
constexpr double KRITICKY_PRAH_PLOCHY       = 0.80 * KAPACITA_PLOCHY_TEU; // 44 000 TEU (80 %)

// --- Příjezdy a parametry lodí (1 kontejner = 1 TEU) ---
constexpr double INTERVAL_OCEAN_H  = 33.06;
constexpr double INTERVAL_FEEDER_H = 17.59;

constexpr double VYKLADKA_OCEAN_MIN  = 30.0;
constexpr double VYKLADKA_OCEAN_MAX  = 42.0;
constexpr double VYKLADKA_FEEDER_MIN = 7.2;
constexpr double VYKLADKA_FEEDER_MAX = 11.0;

constexpr unsigned long JERABU_OCEAN  = 4;
constexpr unsigned long JERABU_FEEDER = 2;

constexpr unsigned long TEU_OCEAN  = 4000;
constexpr unsigned long TEU_FEEDER = 650;
// --- Celní kontrola (výchozí hodnoty, mění se v experimentech) ---
double P_ZLUTA         = 0.095;
double P_CERVENA       = 0.045;
double KOEF_CELNI_DOBY = 1.0; // násobitel zdržení ve žlutém a červeném pruhu při zpřísnění režimu
constexpr double P_SKEN         = 0.70;
constexpr double P_FYZ_KONTROLA = 0.30;

// --- Odvoz do vnitrozemí ---
constexpr double CAKANIE_ZAKAZNIK_H = 119.0;
constexpr double P_VLAK             = 0.35;
constexpr unsigned long VLAK_KAPACITA   = 75;
constexpr unsigned long KAMION_KAPACITA = 1;

// --- Simulační horizont ---
constexpr double ZAHRIVACI_DOBA_H = 720.0;   // 30 dní zahřívání
constexpr double MERENA_DOBA_H    = 8760.0;  // 1 rok = 8 760 hodin
constexpr int POCET_REPLIKACI     = 25;      

// --- Veřejné fronty a zdroje ---
Queue FrontaKotviste("Fronta lodi na rejde");
Queue VlakFronta("Kontajnery cakaju na vlak");
Queue FrontaBlokovanaPlocha("Lode cekajici na uvolneni plochy pod 80 %");

Store Kotviste("Kotviste", KAPACITA_KOTVISTE, &FrontaKotviste);
Store Jerab("Jerab", KAPACITA_JERABU);
Store VolnaPlocha("VolnaPlocha", KAPACITA_PLOCHY_TEU);

Histogram DobaLezania("Doba lezania [h]", 0, 24, 30);
Stat DobaObratuLodi("Doba obratu lodi [h]");
Stat DobaObratuOcean("Doba obratu oceanske lodi [h]");
Stat DobaBlokovaniPlochou("Doba blokovani lodi plochou [h]");
Stat DobaCelniKontroly("Doba celni kontroly [h]");

TStat StatObsazenostPlochy("Obsazenost plochy [TEU]");
TStat StatObsazenostKotviste("Obsazenost kotviste");
TStat StatObsazenostJerabu("Obsazenost jerabu");
TStat StavNad80Pct("Podil casu zaplneni >= 80 %");

inline void ZkontrolujOdblokovaniLodi() {
    while (VolnaPlocha.Used() < KRITICKY_PRAH_PLOCHY && !FrontaBlokovanaPlocha.Empty()) {
        Process* lod = static_cast<Process*>(FrontaBlokovanaPlocha.GetFirst());
        if (lod != nullptr) {
            lod->Activate();
        }
    }
}

bool statistiky_aktivni = false;

inline void AktualizujStatistikyZdroju() {
    if (!statistiky_aktivni) return;
    StatObsazenostPlochy(VolnaPlocha.Used());
    StatObsazenostKotviste(Kotviste.Used());
    StatObsazenostJerabu(Jerab.Used());
    StavNad80Pct(VolnaPlocha.Used() >= KRITICKY_PRAH_PLOCHY ? 1.0 : 0.0);
}

class ResetPoZahrati : public Event {
    void Behavior() override {
        FrontaKotviste.StatN.Clear();
        FrontaKotviste.StatDT.Clear();
        VlakFronta.StatN.Clear();
        VlakFronta.StatDT.Clear();
        FrontaBlokovanaPlocha.StatN.Clear();
        FrontaBlokovanaPlocha.StatDT.Clear();

        DobaLezania.Clear();
        DobaObratuLodi.Clear();
        DobaObratuOcean.Clear();
        DobaBlokovaniPlochou.Clear();
        DobaCelniKontroly.Clear();

        StatObsazenostPlochy.Clear();
        StatObsazenostKotviste.Clear();
        StatObsazenostJerabu.Clear();
        StavNad80Pct.Clear();

        statistiky_aktivni = true;
        AktualizujStatistikyZdroju();
    }
};

FILE* f_ts = nullptr;
const char* aktualni_scenar_ts = "";

class SledovacCasoveRady : public Event {
    void Behavior() override {
        if (f_ts != nullptr && Time >= ZAHRIVACI_DOBA_H) {
            double zaplneni_pct = 100.0 * VolnaPlocha.Used() / KAPACITA_PLOCHY_TEU;
            int nad_80 = (VolnaPlocha.Used() >= KRITICKY_PRAH_PLOCHY) ? 1 : 0;
            std::fprintf(f_ts, "%s;%.1f;%.2f;%lu;%d;%lu\n",
                         aktualni_scenar_ts,
                         Time - ZAHRIVACI_DOBA_H,
                         zaplneni_pct,
                         VolnaPlocha.Used(),
                         nad_80,
                         FrontaKotviste.Length() + FrontaBlokovanaPlocha.Length());
        }
        Activate(Time + 24.0);
    }
};

class Kontejner : public Process {
    void Behavior() override {
        double zaciatok = Time;
        double linka = Random();

        if (linka < P_CERVENA) {
            double typ_kontroly = Random();
            if (typ_kontroly < P_SKEN) {
                Wait(Uniform(8.0, 36.0) * KOEF_CELNI_DOBY);
            } else {
                Wait(Uniform(24.0, 72.0) * KOEF_CELNI_DOBY);
            }
        } else if (linka < P_CERVENA + P_ZLUTA) {
            Wait(Uniform(2.0, 24.0) * KOEF_CELNI_DOBY);
        } else {
            Wait(Uniform(1.0, 3.0));
        }

        if (statistiky_aktivni) {
            DobaCelniKontroly(Time - zaciatok);
        }

        double koef_preplneni = (VolnaPlocha.Used() >= KRITICKY_PRAH_PLOCHY) ? 1.25 : 1.0;

        // Wait(Exponential(CAKANIE_ZAKAZNIK_H));

        Wait(Exponential(CAKANIE_ZAKAZNIK_H) * koef_preplneni);

        double typ_prepravy = Random();
        if (typ_prepravy < P_VLAK) {
            if (VlakFronta.Length() + 1 < VLAK_KAPACITA) {
                VlakFronta.Insert(this);
                Passivate();
            } else {
                for (unsigned long i = 0; i < VLAK_KAPACITA - 1; i++) {
                    Process* p = static_cast<Process*>(VlakFronta.GetFirst());
                    if (p != nullptr) {
                        p->Activate();
                    }
                }
                Leave(VolnaPlocha, VLAK_KAPACITA);
                AktualizujStatistikyZdroju();
                ZkontrolujOdblokovaniLodi();
            }
        } else {
            Leave(VolnaPlocha, KAMION_KAPACITA);
            AktualizujStatistikyZdroju();
            ZkontrolujOdblokovaniLodi();
        }

        if (statistiky_aktivni) {
            DobaLezania(Time - zaciatok);
        }
    }
};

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

        Enter(Kotviste, 1);
        AktualizujStatistikyZdroju();

        double zacatek_blokovani = Time;
        while (VolnaPlocha.Used() >= KRITICKY_PRAH_PLOCHY) {
            FrontaBlokovanaPlocha.Insert(this);
            Passivate();
        }
        if (statistiky_aktivni) {
            DobaBlokovaniPlochou(Time - zacatek_blokovani);
        }

        Enter(VolnaPlocha, pocet_teu);
        AktualizujStatistikyZdroju();

        Enter(Jerab, pocet_jerabu);
        AktualizujStatistikyZdroju();

        Wait(Uniform(vykladka_min, vykladka_max));

        Leave(Jerab, pocet_jerabu);
        Leave(Kotviste, 1);
        AktualizujStatistikyZdroju();

        if (statistiky_aktivni) {
            double celkovy_obrat = Time - prichod_lodi;
            DobaObratuLodi(celkovy_obrat);
            if (pocet_teu == TEU_OCEAN) {
                DobaObratuOcean(celkovy_obrat);
            }
        }

        for (unsigned long i = 0; i < pocet_teu; ++i) {
            (new Kontejner)->Activate();
        }
    }
};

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
        Activate(Time + Exponential(stredni_interval_h));
    }
};

struct ScenarCla {
    const char* nazev;
    double p_zluta;
    double p_cervena;
    double koef_celni_doby;
    bool ulozit_casovou_radu;
};

int main() {
    SetCalendar("cq");

    std::vector<ScenarCla> scenare = {
        {"01_Zakladni_EU_prumer", 0.095, 0.045, 1.0, true},
        {"02_Mirne_zprisneni",    0.150, 0.070, 1.3, false},
        {"03_Zvysene_kontroly",   0.220, 0.100, 1.6, false},
        {"04_Stredni_restrikce",  0.300, 0.150, 2.0, true},
        {"05_Vysoke_restrikce",   0.400, 0.200, 2.4, false},
        {"06_Kriticke_restrikce", 0.500, 0.250, 2.8, true}
    };

    FILE* f_csv = std::fopen("experimenty_clo.csv", "w");
    std::fprintf(f_csv,
        "scenar;p_zelena_pct;p_zluta_pct;p_cervena_pct;koef_celni_doby;"
        "prum_celni_cas_h;prum_dwell_time_h;"
        "prum_plocha_teu;prum_plocha_pct;max_plocha_pct;"
        "cas_nad_80_pct;hodin_nad_80;"
        "prum_obrat_lodi_h;prum_obrat_ocean_h;prum_blokovani_plochou_h;"
        "prum_cekani_rejda_h;max_fronta_rejda;"
        "prum_vyuziti_kotviste_pct;prum_vyuziti_jerabu_pct;max_fronta_vlak\n");

    f_ts = std::fopen("casova_rada_plocha.csv", "w");
    std::fprintf(f_ts, "scenar;cas_h;zaplneni_pct;obsazeno_teu;nad_80_flag;fronta_lodi_celkem\n");

    Print("Spoustim experimenty vlivu celnich restrikci...\n");

    for (const auto& sc : scenare) {
        P_ZLUTA         = sc.p_zluta;
        P_CERVENA       = sc.p_cervena;
        KOEF_CELNI_DOBY = sc.koef_celni_doby;
        double p_zelena = 1.0 - P_ZLUTA - P_CERVENA;

        double sum_celni_h = 0.0, sum_dwell_h = 0.0;
        double sum_plocha_teu = 0.0, sum_max_plocha_teu = 0.0;
        double sum_podil_nad_80 = 0.0;
        double sum_obrat_lodi = 0.0, sum_obrat_ocean = 0.0, sum_blokovani_plochou = 0.0;
        double sum_cekani_rejda = 0.0, sum_max_fronta_rejda = 0.0;
        double sum_kotviste = 0.0, sum_jeraby = 0.0, sum_max_vlak = 0.0;

        for (int rep = 0; rep < POCET_REPLIKACI; ++rep) {
            RandomSeed(1000 + rep * 10);
            statistiky_aktivni = false;

            Init(0, ZAHRIVACI_DOBA_H + MERENA_DOBA_H);

            // Nutné pro vyčištění obsazenosti i interních TStat z předchozí replikace:
            Kotviste.Clear();
            Jerab.Clear();
            VolnaPlocha.Clear();
            FrontaKotviste.Clear();
            VlakFronta.Clear();
            FrontaBlokovanaPlocha.Clear();

            (new GeneratorLodi(INTERVAL_OCEAN_H, JERABU_OCEAN, TEU_OCEAN, VYKLADKA_OCEAN_MIN, VYKLADKA_OCEAN_MAX))
                ->Activate(Time + Exponential(INTERVAL_OCEAN_H));
            (new GeneratorLodi(INTERVAL_FEEDER_H, JERABU_FEEDER, TEU_FEEDER, VYKLADKA_FEEDER_MIN, VYKLADKA_FEEDER_MAX))
                ->Activate(Time + Exponential(INTERVAL_FEEDER_H));

            (new ResetPoZahrati)->Activate(ZAHRIVACI_DOBA_H);

            if (rep == 0 && sc.ulozit_casovou_radu) {
                aktualni_scenar_ts = sc.nazev;
                (new SledovacCasoveRady)->Activate(ZAHRIVACI_DOBA_H);
            } else {
                aktualni_scenar_ts = "";
            }

            Run();

            // Uzavření časového intervalu TStat na konci simulace
            AktualizujStatistikyZdroju();

            sum_celni_h           += (DobaCelniKontroly.Number() > 0) ? DobaCelniKontroly.MeanValue() : 0.0;
            sum_dwell_h           += (DobaLezania.stat.Number() > 0) ? DobaLezania.stat.MeanValue() : 0.0;
            sum_plocha_teu        += StatObsazenostPlochy.MeanValue();
            sum_max_plocha_teu    += StatObsazenostPlochy.Max();
            sum_podil_nad_80      += StavNad80Pct.MeanValue();
            sum_obrat_lodi        += (DobaObratuLodi.Number() > 0) ? DobaObratuLodi.MeanValue() : 0.0;
            sum_obrat_ocean       += (DobaObratuOcean.Number() > 0) ? DobaObratuOcean.MeanValue() : 0.0;
            sum_blokovani_plochou += (DobaBlokovaniPlochou.Number() > 0) ? DobaBlokovaniPlochou.MeanValue() : 0.0;
            sum_cekani_rejda      += (FrontaKotviste.StatDT.Number() > 0) ? FrontaKotviste.StatDT.MeanValue() : 0.0;
            sum_max_fronta_rejda  += FrontaKotviste.StatN.Max();
            sum_kotviste          += StatObsazenostKotviste.MeanValue();
            sum_jeraby            += StatObsazenostJerabu.MeanValue();
            sum_max_vlak          += VlakFronta.StatN.Max();
        }

        double n = static_cast<double>(POCET_REPLIKACI);
        double prum_plocha_pct = 100.0 * (sum_plocha_teu / n) / KAPACITA_PLOCHY_TEU;
        double max_plocha_pct  = 100.0 * (sum_max_plocha_teu / n) / KAPACITA_PLOCHY_TEU;
        double cas_nad_80_pct  = 100.0 * (sum_podil_nad_80 / n);
        double hodin_nad_80    = MERENA_DOBA_H * (sum_podil_nad_80 / n);
        double kotviste_pct    = 100.0 * (sum_kotviste / n) / KAPACITA_KOTVISTE;
        double jeraby_pct      = 100.0 * (sum_jeraby / n) / KAPACITA_JERABU;

        std::fprintf(f_csv,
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
            sum_obrat_lodi / n,
            sum_obrat_ocean / n,
            sum_blokovani_plochou / n,
            sum_cekani_rejda / n,
            sum_max_fronta_rejda / n,
            kotviste_pct,
            jeraby_pct,
            sum_max_vlak / n);

        Print("Scenar: %-22s | Plocha: %5.1f %% | Nad 80 %%: %5.1f %% (%6.1f h) | Obrat: %5.1f h (Ocean: %5.1f h)\n",
              sc.nazev, prum_plocha_pct, cas_nad_80_pct, hodin_nad_80, sum_obrat_lodi / n, sum_obrat_ocean / n);
    }

    std::fclose(f_csv);
    std::fclose(f_ts);
    Print("Hotovo! Vysledky ulozeny do experimenty_clo.csv a casova_rada_plocha.csv\n");
    return 0;
}