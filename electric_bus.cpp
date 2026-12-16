#include "electric_bus.h"

#include <ostream>
#include <string>

ElectricBus::ElectricBus(const std::string& name, double d, double q, int n)
    : Transport(name), d_(d), q_(q), n_(n) {
}

void ElectricBus::Print(std::ostream& os) const {
    os << "Тип: Электробус\n";
    PrintName(os);
    os << "Расстояние d: " << d_ << " км\n";
    os << "Расход q: " << q_ << " кВт·ч/100 км\n";
    os << "Число остановок n: " << n_ << "\n";
}

double ElectricBus::Value() const { return d_ * q_ / 100.0 + 0.1 * n_; }