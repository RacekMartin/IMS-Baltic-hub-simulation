#include "simlib.h"

Facility Linka("Linka");


Store Kotviste(6);
Store Jerab(21);
Store VolnaPlocha(97600);

class Kontejner : public Process {
  void Behavior() override {


    Leave(VolnaPlocha, 1);
  }
};


class OceanskaLod : public Process {
  void Behavior() override {
    Enter(Kotviste, 1);
    Enter(Jerab, 4);
    Enter(VolnaPlocha, 15734);


    Wait(Exponential(44.0));

    Leave(Jerab, 4);
    Leave(Kotviste, 1);

    for (int i = 0; i < 15734; i++) {
      (new Kontejner)->Activate();
    }
  }
};

class FeederLod : public Process {
  void Behavior() override {
    Enter(Kotviste, 1);
    Enter(Jerab, 2);
    Enter(VolnaPlocha, 1253);


    Wait(Exponential(11.5));


    Leave(Jerab, 2);
    Leave(Kotviste, 1);

    for (int i = 0; i < 1253; i++) {
      (new Kontejner)->Activate();
    }
    
  }
};

class GenOceanskaLod : public Event {
  void Behavior() override {
    (new OceanskaLod)->Activate();

    Activate(Time + Exponential (33.06));
  }
};

class GenFeederLod : public Event {
  void Behavior() override {
    (new FeederLod)->Activate();

    Activate(Time + Exponential(17.59));
  }
};

int main() {
  Init(0, 1000);
  
  (new GenOceanskaLod)->Activate(Time + Exponential(33.0));
  (new GenFeederLod)->Activate(Time + Exponential(18.0));


  Run();
  Linka.Output();
}
