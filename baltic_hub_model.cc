#include "simlib.h"

Facility Linka("Linka");

class Zakaznik : public Process {
  void Behavior() {
    Seize(Linka);
    Wait(Exponential(8));
    Release(Linka);
  }
};

class Prichody : public Event {
  void Behavior() {
    (new Zakaznik)->Activate();
    Activate(Time + Exponential(10));
  }
};

int main() {
  Init(0, 1000);
  (new Prichody)->Activate();
  Run();
  Linka.Output();
}
