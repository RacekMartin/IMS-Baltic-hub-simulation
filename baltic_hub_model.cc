#include "simlib.h"

constexpr unsigned long KAPACITA_KOTVISTE = 6;
constexpr unsigned long KAPACITA_JERABU = 21;
constexpr unsigned long KAPACITA_PLOCHY_TEU = 55000;

constexpr double INTERVAL_OCEAN_H = 33.06;
constexpr double INTERVAL_FEEDER_H = 17.59;

constexpr double VYKLADKA_OCEAN_MIN = 30.0;         // 4 200 TEU / (4 jeřáby * 35 pohybů/h)
constexpr double VYKLADKA_OCEAN_MAX = 42.0;         // 4 200 TEU / (4 jeřáby * 25 pohybů/h)
constexpr double VYKLADKA_FEEDER_MIN = 7.2;         // 550 TEU / (2 jeřáby * 38 pohybů/h)
constexpr double VYKLADKA_FEEDER_MAX = 11.0;

constexpr unsigned long JERABU_OCEAN = 4;
constexpr unsigned long JERABU_FEEDER = 2;

constexpr unsigned long TEU_OCEAN = 4200;
constexpr unsigned long TEU_FEEDER = 550;

constexpr unsigned long TEU_KONTEJNER = 1;

constexpr double P_ZELENA = 0.86, P_ZLUTA = 0.095, P_CERVENA = 0.045;
constexpr double P_SKEN = 0.70, P_FYZ_KONTROLA = 0.30;

constexpr double CAKANIE_ZAKAZNIK_H = 119.0;
constexpr double P_KAMION = 0.65, P_VLAK = 0.35;

constexpr unsigned long VLAK_KAPACITA = 75, KAMION_KAPACITA = 1;

Store Kotviste("Kotviste", KAPACITA_KOTVISTE);
Store Jerab("Jerab", KAPACITA_JERABU);
Store VolnaPlocha("VolnaPlocha", KAPACITA_PLOCHY_TEU);

// Tak ako to mame teraz vlak odvezie kontajnery az ked ich bude 52
Queue VlakFronta("Kontajnery cakaju na vlak");
// Zobrazuje kolko kontajnerol lezalo v odkladovej plocha v jednotlive dni pocas 30 dni
Histogram DobaLezania("Doba lezania [h]", 0, 24, 30);

class Kontejner : public Process {
  void Behavior() override {
    double zaciatok = Time;
    double linka = Random();
    
    if (linka < P_CERVENA){
        double typ_kontroly = Random();
        
        if (typ_kontroly < P_SKEN){
            Wait(Uniform(8, 36));
        }
        else{
            Wait(Uniform(24, 72));
        }
    }
    else if (linka < P_CERVENA + P_ZLUTA){
        Wait(Uniform(2, 24));
    }
    else{
        Wait(Uniform(1, 3));
    }
    
    Wait(Exponential(CAKANIE_ZAKAZNIK_H));
    
    double typ_prepravy = Random();
    if (typ_prepravy < P_VLAK){
        // Prirad kontajner do fronty alebo vlak odnesie vsetky kontajnery cakajuce vo fronte
        if (VlakFronta.Length() + 1 < VLAK_KAPACITA){
            VlakFronta.Insert(this);
            Passivate();
        }
        else{
            for (unsigned long i = 0; i < VLAK_KAPACITA - 1; i++){
                Process *p = (Process *)VlakFronta.GetFirst();
                p->Activate();
            }
            Leave(VolnaPlocha, VLAK_KAPACITA);
        }
    } else{
        Leave(VolnaPlocha, KAMION_KAPACITA);
    }
    // Dwell time
    DobaLezania(Time - zaciatok);
  }
};

class Lod : public Process {
    const char* nazev_typu;
    unsigned long pocet_jerabu;
    unsigned long pocet_teu;
    double vykladka_min;
    double vykladka_max;

public:
    Lod(const char* typ, unsigned long jeraby, unsigned long teu_pocet, double vykladka_min, double vykladka_max)
        : nazev_typu(typ),
          pocet_jerabu(jeraby),
          pocet_teu(teu_pocet),
          vykladka_min(vykladka_min),
          vykladka_max(vykladka_max) {}

    void Behavior() override {
        Enter(Kotviste, 1);
        Enter(VolnaPlocha, pocet_teu);
        Enter(Jerab, pocet_jerabu);

        Wait(Uniform(vykladka_min, vykladka_max));

        Leave(Jerab, pocet_jerabu);
        Leave(Kotviste, 1);

        for (unsigned long i = 0; i < pocet_teu; ++i) {
            (new Kontejner)->Activate();
        }
    }
};

class GeneratorLodi : public Event {
    const char* nazev_typu;
    double stredni_interval_h;
    unsigned long pocet_jerabu;
    unsigned long pocet_teu;
    double vykladka_min;
    double vykladka_max;

public:
    GeneratorLodi(const char* typ,
                 double interval_h,
                 unsigned long jeraby,
                 unsigned long teu_pocet,
                 double vykladka_min,
                 double vykladka_max)
        : nazev_typu(typ),
          stredni_interval_h(interval_h),
          pocet_jerabu(jeraby),
          pocet_teu(teu_pocet),
          vykladka_min(vykladka_min), 
          vykladka_max(vykladka_max){}

    void Behavior() override {
        (new Lod(nazev_typu, pocet_jerabu, pocet_teu, vykladka_min, vykladka_max))->Activate();
        Activate(Time + Exponential(stredni_interval_h));
    }
};

int main() {
    Print("Simulacia pristavu\n");
    SetCalendar("cq"); 
    Init(0, 10000);

    (new GeneratorLodi("Oceanska", INTERVAL_OCEAN_H, JERABU_OCEAN, TEU_OCEAN, VYKLADKA_OCEAN_MIN, VYKLADKA_OCEAN_MAX))
        ->Activate(Time + Exponential(INTERVAL_OCEAN_H));

    (new GeneratorLodi("Feeder", INTERVAL_FEEDER_H, JERABU_FEEDER, TEU_FEEDER, VYKLADKA_FEEDER_MIN, VYKLADKA_FEEDER_MAX))
        ->Activate(Time + Exponential(INTERVAL_FEEDER_H));

    Run();

    Kotviste.Output();
    Jerab.Output();
    VolnaPlocha.Output();
    DobaLezania.Output();
    return 0;
}
