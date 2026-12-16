#ifndef LAB_ELECTRIC_SCOOTER_H_
#define LAB_ELECTRIC_SCOOTER_H_

#include <iosfwd>

#include "transport.h"

/**
 * @brief Класс электросамоката.
 *
 * Расход энергии: d * q / 100 * (1 - k / 100).
 */
class ElectricScooter : public Transport {
public:
	/**
	 * @brief Конструктор электросамоката.
	 * @param name Название объекта.
	 * @param d Расстояние маршрута, км (> 0).
	 * @param q Расход на 100 км, кВт·ч (> 0).
	 * @param k Экономия энергии, % (0..100).
	 */
	ElectricScooter(const std::string& name, double d, double q, double k);

	void Print(std::ostream& os) const override;
	double Value() const override;

private:
	double d_;  ///< Расстояние маршрута, км.
	double q_;  ///< Расход на 100 км, кВт·ч.
	double k_;  ///< Экономия энергии, %.
};

#endif