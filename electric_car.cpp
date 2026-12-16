#include "electric_car.h"

#include <ostream>
#include <string>

ElectricCar::ElectricCar(const std::string& name, double d, double q)
    : Transport(name), d_(d), q_(q) {
}

void ElectricCar::Print(std::ostream& os) const {
    os << "Тип: Электромобиль\n";
    PrintName(os);
    os << "Расстояние d: " << d_ << " км\n";
    os << "Расход q: " << q_ << " кВт·ч/100 км\n";
}

double ElectricCar::Value() const { return d_ * q_ / 100.0; }