#ifndef LAB_ELECTRIC_BUS_H_
#define LAB_ELECTRIC_BUS_H_

#include <iosfwd>

#include "transport.h"

/**
 * @brief Класс электробуса.
 *
 * Расход энергии: d * q / 100 + 0.1 * n.
 */
class ElectricBus : public Transport {
public:
	/**
	 * @brief Конструктор электробуса.
	 * @param name Название объекта.
	 * @param d Расстояние маршрута, км (> 0).
	 * @param q Расход на 100 км, кВт·ч (> 0).
	 * @param n Число остановок (>= 0).
	 */
	ElectricBus(const std::string& name, double d, double q, int n);

	void Print(std::ostream& os) const override;
	double Value() const override;

private:
	double d_;  ///< Расстояние маршрута, км.
	double q_;  ///< Расход на 100 км, кВт·ч.
	int n_;     ///< Число остановок.
};

#endif