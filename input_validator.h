#ifndef LAB_INPUT_VALIDATOR_H_
#define LAB_INPUT_VALIDATOR_H_

#include <string>

/**
 * @brief Класс для безопасного чтения данных из стандартного потока ввода.
 *
 * Все методы обрабатывают некорректный ввод, очищают поток и запрашивают
 * значение повторно, пока пользователь не введёт корректные данные.
 */
class InputValidator {
public:
    /**
     * @brief Читает целое число из stdin с повторным запросом при ошибке.
     * @param prompt Приглашение для вывода перед чтением.
     * @return Прочитанное целое число.
     */
    static int ReadInt(const std::string& prompt);

    /**
     * @brief Читает целое число в заданном диапазоне [min, max].
     * @param prompt Приглашение для вывода.
     * @param min Нижняя граница (включительно).
     * @param max Верхняя граница (включительно).
     * @return Число в диапазоне [min, max].
     */
    static int ReadIntInRange(const std::string& prompt, int min, int max);

    /**
     * @brief Читает число с плавающей точкой с повторным запросом при ошибке.
     * @param prompt Приглашение для вывода.
     * @return Прочитанное число.
     */
    static double ReadDouble(const std::string& prompt);

    /**
     * @brief Читает положительное число с плавающей точкой (> 0).
     * @param prompt Приглашение для вывода.
     * @return Положительное число.
     */
    static double ReadPositiveDouble(const std::string& prompt);

    /**
     * @brief Читает число с плавающей точкой в диапазоне [min, max].
     * @param prompt Приглашение для вывода.
     * @param min Нижняя граница (включительно).
     * @param max Верхняя граница (включительно).
     * @return Число в диапазоне [min, max].
     */
    static double ReadDoubleInRange(const std::string& prompt, double min,
        double max);

    /**
     * @brief Читает непустую строку.
     * @param prompt Приглашение для вывода.
     * @return Введённая непустая строка.
     */
    static std::string ReadNonEmptyString(const std::string& prompt);
};

#endif