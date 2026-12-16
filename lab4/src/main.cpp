#include <iostream>
#include <string>

#include "Capacitor.h"
#include "ComponentArray.h"
#include "Inductor.h"
#include "Resistor.h"

int main() {
    Component::setFrequency(50.0); 

    ComponentArray components;
    components.add(new Resistor(100.0, 5.0));
    components.add(new Capacitor(1e-4, true));
    components.add(new Inductor(0.5, false));
    components.add(new Resistor(220.0, 1.0));

    for (std::size_t i = 0; i < components.size(); ++i) {
        std::cout << components[i] << " " << components[i].metric()
                  << '\n';
    }

    std::cout << "Суммарно " << components.totalMetric() << '\n';

    auto counts = components.countByType();
    std::cout << "Resistor: " << counts.resistors
              << ", Capacitor: " << counts.capacitors
              << ", Inductor: " << counts.inductors << '\n';

    for (std::size_t i = 0; i < components.size(); ++i) {
        if (auto* r = dynamic_cast<Resistor*>(&components[i])) {
            std::cout << r->name() << " tolerance = " << r->tolerance()
                      << "%\n";
        } else if (auto* c = dynamic_cast<Capacitor*>(&components[i])) {
            std::cout << c->name()
                      << " electrolytic = " << (c->isElectrolytic() ? 1 : 0)
                      << '\n';
        } else if (auto* l = dynamic_cast<Inductor*>(&components[i])) {
            std::cout << l->name()
                      << " air_core = " << (l->isAirCore() ? 1 : 0) << '\n';
        }
    }

    return 0;
}
