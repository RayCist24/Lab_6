#ifndef LAB_TASK3_H_
#define LAB_TASK3_H_

#include <cstddef>
#include <stdexcept>
#include <vector>

/**
 * @brief Находит минимальный элемент в векторе.
 *
 * Элементы сравниваются оператором < (для std::string — лексикографически).
 * Исходный вектор не изменяется.
 *
 * @tparam T Тип элементов вектора.
 * @param values Входной вектор (не должен быть пустым).
 * @return Минимальный элемент вектора.
 * @throws std::invalid_argument Если вектор пуст.
 */
template <typename T>
T Minimum(const std::vector<T>& values) {
    if (values.empty()) {
        throw std::invalid_argument("Minimum: вектор не должен быть пустым");
    }
    T min_value = values[0];
    for (std::size_t i = 1; i < values.size(); ++i) {
        if (values[i] < min_value) {
            min_value = values[i];
        }
    }
    return min_value;
}

#endif