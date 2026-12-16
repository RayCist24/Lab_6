#ifndef LAB_ELECTRIC_CAR_H_
#define LAB_ELECTRIC_CAR_H_

#include <iosfwd>

#include "transport.h"

/**
 * @brief Класс электромобиля.
 *
 * Расход энергии: d * q / 100.
 */
class ElectricCar : public Transport {
public:
	/**
	 * @brief Конструктор электромобиля.
	 * @param name Название объекта.
	 * @param d Расстояние маршрута, км (> 0).
	 * @param q Расход на 100 км, кВт·ч (> 0).
	 */
	ElectricCar(const std::string& name, double d, double q);

	/**
	 * @brief Выводит название, тип и параметры электромобиля.
	 * @param os Поток вывода.
	 */
	void Print(std::ostream& os) const override;

	/**
	 * @brief Вычисляет расход энергии на маршрут.
	 * @return Расход энергии, кВт·ч.
	 */
	double Value() const override;

private:
	double d_;  ///< Расстояние маршрута, км.
	double q_;  ///< Расход на 100 км, кВт·ч.
};

#endif