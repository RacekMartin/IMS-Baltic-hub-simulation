#include "simlib.h"

Facility Linka("Linka");


constexpr unsigned long KAPACITA_KOTVISTE   = 6;
constexpr unsigned long KAPACITA_JERABU     = 21;
constexpr unsigned long KAPACITA_PLOCHY_TEU = 97600;

constexpr double INTERVAL_OCEAN_H  = 33.06;
constexpr double INTERVAL_FEEDER_H = 17.59;

constexpr double VYKLADKA_OCEAN_H  = 44.0;
constexpr double VYKLADKA_FEEDER_H = 11.5;

constexpr unsigned long JERABU_OCEAN  = 4;
constexpr unsigned long JERABU_FEEDER = 2;

constexpr unsigned long TEU_OCEAN  = 15734;
constexpr unsigned long TEU_FEEDER = 1253;

constexpr unsigned long TEU_KONTEJNER = 1;



Store Kotviste("Kotviste", KAPACITA_KOTVISTE);
Store Jerab("Jerab", KAPACITA_JERABU);
Store VolnaPlocha("VolnaPlocha", KAPACITA_PLOCHY_TEU);

class Kontejner : public Process {
  void Behavior() override {


    Leave(VolnaPlocha, TEU_KONTEJNER);
  }
};


class Lod : public Process {
    const char* nazev_typu;
    unsigned long pocet_jerabu;
    unsigned long pocet_teu;
    double stredni_vykladka_h;

public:
    Lod(const char* typ, unsigned long jeraby, unsigned long teu_pocet, double vykladka_h)
        : nazev_typu(typ),
          pocet_jerabu(jeraby),
          pocet_teu(teu_pocet),
          stredni_vykladka_h(vykladka_h) {}

    void Behavior() override {
        Enter(Kotviste, 1);
        Enter(Jerab, pocet_jerabu);
        Enter(VolnaPlocha, pocet_teu);

        // +- 20 %
        Wait(Uniform(0.8 * stredni_vykladka_h, 1.2 * stredni_vykladka_h));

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
    double stredni_vykladka_h;

public:
    GeneratorLodi(const char* typ,
                 double interval_h,
                 unsigned long jeraby,
                 unsigned long teu_pocet,
                 double vykladka_h)
        : nazev_typu(typ),
          stredni_interval_h(interval_h),
          pocet_jerabu(jeraby),
          pocet_teu(teu_pocet),
          stredni_vykladka_h(vykladka_h) {}

    void Behavior() override {
        (new Lod(nazev_typu, pocet_jerabu, pocet_teu, stredni_vykladka_h))->Activate();
        Activate(Time + Exponential(stredni_interval_h));
    }
};

int main() {
    Init(0, 10000);

    (new GeneratorLodi("Oceanska", INTERVAL_OCEAN_H, JERABU_OCEAN, TEU_OCEAN, VYKLADKA_OCEAN_H))
        ->Activate(Time + Exponential(INTERVAL_OCEAN_H));

    (new GeneratorLodi("Feeder", INTERVAL_FEEDER_H, JERABU_FEEDER, TEU_FEEDER, VYKLADKA_FEEDER_H))
        ->Activate(Time + Exponential(INTERVAL_FEEDER_H));

    Run();

    Kotviste.Output();
    Jerab.Output();
    VolnaPlocha.Output();
    return 0;
}