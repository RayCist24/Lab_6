#ifndef LAB_TRANSPORT_H_
#define LAB_TRANSPORT_H_

#include <iosfwd>
#include <string>

/**
 * @brief Абстрактный базовый класс, представляющий транспортное средство.
 *
 * Хранит общее для всех видов транспорта поле — название объекта.
 * Содержит чисто виртуальные методы Print() и Value(), которые должны
 * быть переопределены в производных классах.
 */
class Transport {
public:
	/**
	 * @brief Конструктор базового класса.
	 * @param name Непустое название транспортного средства.
	 */
	explicit Transport(const std::string& name);

	/**
	 * @brief Виртуальный деструктор.
	 */
	virtual ~Transport() = default;

	/**
	 * @brief Возвращает название транспортного средства.
	 * @return Название объекта.
	 */
	const std::string& GetName() const;

	/**
	 * @brief Выводит информацию о транспортном средстве в поток.
	 * @param os Поток вывода.
	 */
	virtual void Print(std::ostream& os) const = 0;

	/**
	 * @brief Вычисляет расход энергии на маршрут.
	 * @return Расход энергии, кВт·ч.
	 */
	virtual double Value() const = 0;

protected:
	/**
	 * @brief Выводит общее поле name в поток.
	 *
	 * Невиртуальный вспомогательный метод для использования в производных
	 * классах при реализации Print().
	 * @param os Поток вывода.
	 */
	void PrintName(std::ostream& os) const;

private:
	std::string name_;  ///< Название транспортного средства.
};

#endif