#ifndef LAB_RECORD_H_
#define LAB_RECORD_H_

#include <iosfwd>
#include <string>

/**
 * @brief Класс записи с идентификатором и именем.
 *
 * Равенство и порядок определяются только по полю id; поле name
 * в сравнении не участвует.
 */
class Record {
public:
	/**
	 * @brief Конструктор записи.
	 * @param id Идентификатор записи.
	 * @param name Имя записи.
	 */
	Record(int id, const std::string& name);

	/**
	 * @brief Возвращает идентификатор.
	 * @return Идентификатор записи.
	 */
	int GetId() const;

	/**
	 * @brief Возвращает имя.
	 * @return Имя записи.
	 */
	const std::string& GetName() const;

	/**
	 * @brief Оператор равенства по id.
	 * @param other Другая запись.
	 * @return true, если id совпадают.
	 */
	bool operator==(const Record& other) const;

	/**
	 * @brief Оператор порядка по id.
	 * @param other Другая запись.
	 * @return true, если id этой записи меньше.
	 */
	bool operator<(const Record& other) const;

private:
	int id_;        ///< Идентификатор записи.
	std::string name_;  ///< Имя записи.
};

/**
 * @brief Выводит запись в поток в формате "id:name".
 * @param os Поток вывода.
 * @param record Запись для вывода.
 * @return Поток вывода.
 */
std::ostream& operator<<(std::ostream& os, const Record& record);

#endif