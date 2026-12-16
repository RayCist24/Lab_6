#ifndef LAB_QUEUE_H_
#define LAB_QUEUE_H_

#include <cstddef>
#include <ostream>
#include <stdexcept>
#include <vector>

/**
 * @brief Шаблонный класс очереди (FIFO).
 *
 * Элементы хранятся в std::vector. Первый добавленный элемент
 * извлекается первым.
 * @tparam T Тип элементов очереди.
 */
template <typename T>
class Queue {
public:
    /**
     * @brief Конструктор по умолчанию (пустая очередь).
     */
    Queue() = default;

    /**
     * @brief Возвращает количество элементов.
     * @return Размер очереди.
     */
    std::size_t size() const { return data_.size(); }

    /**
     * @brief Проверяет, пуста ли очередь.
     * @return true, если очередь пуста.
     */
    bool empty() const { return data_.empty(); }

    /**
     * @brief Добавляет элемент в конец очереди.
     * @param value Добавляемый элемент.
     */
    void push(const T& value) { data_.push_back(value); }

    /**
     * @brief Удаляет первый элемент очереди.
     * @throws std::out_of_range Если очередь пуста.
     */
    void pop() {
        if (data_.empty()) {
            throw std::out_of_range("Queue::pop: очередь пуста");
        }
        data_.erase(data_.begin());
    }

    /**
     * @brief Возвращает первый элемент очереди без удаления.
     * @return Ссылка на первый элемент.
     * @throws std::out_of_range Если очередь пуста.
     */
    const T& front() const {
        if (data_.empty()) {
            throw std::out_of_range("Queue::front: очередь пуста");
        }
        return data_.front();
    }

    /**
     * @brief Выводит элементы очереди в порядке хранения.
     * @param os Поток вывода.
     */
    void print(std::ostream& os) const {
        os << "[";
        for (std::size_t i = 0; i < data_.size(); ++i) {
            if (i > 0) {
                os << ", ";
            }
            os << data_[i];
        }
        os << "]";
    }

private:
    std::vector<T> data_;  ///< Хранилище элементов очереди.
};

#endif