#include "electric_scooter.h"

#include <ostream>
#include <string>

ElectricScooter::ElectricScooter(const std::string& name, double d, double q,
    double k)
    : Transport(name), d_(d), q_(q), k_(k) {
}

void ElectricScooter::Print(std::ostream& os) const {
    os << "Тип: Электросамокат\n";
    PrintName(os);
    os << "Расстояние d: " << d_ << " км\n";
    os << "Расход q: " << q_ << " кВт·ч/100 км\n";
    os << "Экономия k: " << k_ << " %\n";
}

double ElectricScooter::Value() const {
    return d_ * q_ / 100.0 * (1.0 - k_ / 100.0);
}