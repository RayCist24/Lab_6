#include <cstddef>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "electric_bus.h"
#include "electric_car.h"
#include "electric_scooter.h"
#include "input_validator.h"
#include "queue.h"
#include "record.h"
#include "task3.h"

namespace {

    /**
     * @brief Демонстрирует работу задания 1 (наследование).
     */
    void RunTask1() {
        std::cout << "\n=== Задание 1: Наследование ===\n";

        std::string car_name =
            InputValidator::ReadNonEmptyString("Введите название электромобиля: ");
        double car_d = InputValidator::ReadPositiveDouble("Введите d (км): ");
        double car_q = InputValidator::ReadPositiveDouble("Введите q (кВт·ч/100 км): ");
        ElectricCar car(car_name, car_d, car_q);

        std::string bus_name =
            InputValidator::ReadNonEmptyString("Введите название электробуса: ");
        double bus_d = InputValidator::ReadPositiveDouble("Введите d (км): ");
        double bus_q = InputValidator::ReadPositiveDouble("Введите q (кВт·ч/100 км): ");
        int bus_n = InputValidator::ReadIntInRange("Введите n (остановок, >= 0): ",
            0, 1000000);
        ElectricBus bus(bus_name, bus_d, bus_q, bus_n);

        std::string scooter_name =
            InputValidator::ReadNonEmptyString("Введите название электросамоката: ");
        double scooter_d = InputValidator::ReadPositiveDouble("Введите d (км): ");
        double scooter_q =
            InputValidator::ReadPositiveDouble("Введите q (кВт·ч/100 км): ");
        double scooter_k = InputValidator::ReadDoubleInRange(
            "Введите k (экономия, %, 0..100): ", 0.0, 100.0);
        ElectricScooter scooter(scooter_name, scooter_d, scooter_q, scooter_k);

        std::cout << "\n--- Результаты ---\n";
        std::cout << std::fixed << std::setprecision(2);

        car.Print(std::cout);
        std::cout << "Расход энергии: " << car.Value() << " кВт·ч\n\n";

        bus.Print(std::cout);
        std::cout << "Расход энергии: " << bus.Value() << " кВт·ч\n\n";

        scooter.Print(std::cout);
        std::cout << "Расход энергии: " << scooter.Value() << " кВт·ч\n";

        std::cout << "Имя электромобиля через GetName(): " << car.GetName() << "\n";
    }

    /**
     * @brief Обрабатывает коллекцию транспортных средств полиморфно.
     *
     * Выводит сведения о каждом объекте, вычисляет сумму, среднее и
     * максимальное значение. Для пустой коллекции выводит сообщение,
     * сумма равна 0, среднее и максимум не вычисляются.
     * @param collection Коллекция умных указателей на базовый класс.
     */
    void ProcessCollection(
        const std::vector<std::unique_ptr<Transport>>& collection) {
        if (collection.empty()) {
            std::cout
                << "Коллекция пуста. Сумма = 0. Среднее и максимум не вычисляются.\n";
            return;
        }

        std::cout << std::fixed << std::setprecision(2);

        double sum = 0.0;
        double max_value = collection[0]->Value();
        std::size_t max_index = 0;

        for (std::size_t i = 0; i < collection.size(); ++i) {
            const Transport& item = *collection[i];
            std::cout << "\n--- Объект #" << (i + 1) << " ---\n";
            item.Print(std::cout);        // полиморфный вызов
            double value = item.Value();  // полиморфный вызов
            std::cout << "Расход энергии: " << value << " кВт·ч\n";

            sum += value;
            if (value > max_value) {  // строго >, чтобы при равенстве остался первый
                max_value = value;
                max_index = i;
            }
        }

        double average = sum / static_cast<double>(collection.size());
        std::cout << "\n--- Итоги ---\n";
        std::cout << "Сумма значений: " << sum << " кВт·ч\n";
        std::cout << "Среднее значение: " << average << " кВт·ч\n";
        std::cout << "Максимальное значение: " << max_value << " кВт·ч (объект #"
            << (max_index + 1) << ")\n";
        std::cout << "Объект с максимумом: " << collection[max_index]->GetName()
            << "\n";
    }

    /**
     * @brief Демонстрирует работу задания 2 (полиморфизм).
     */
    void RunTask2() {
        std::cout << "\n=== Задание 2: Абстрактные классы и полиморфизм ===\n";

        std::vector<std::unique_ptr<Transport>> collection;
        collection.push_back(std::make_unique<ElectricCar>("Car-A", 120.0, 15.0));
        collection.push_back(std::make_unique<ElectricCar>("Car-B", 80.0, 18.0));
        collection.push_back(std::make_unique<ElectricBus>("Bus-A", 100.0, 12.0, 5));
        collection.push_back(std::make_unique<ElectricBus>("Bus-B", 150.0, 14.0, 8));
        collection.push_back(
            std::make_unique<ElectricScooter>("Scooter-A", 10.0, 20.0, 5.0));
        collection.push_back(
            std::make_unique<ElectricScooter>("Scooter-B", 15.0, 22.0, 10.0));

        std::cout << "Коллекция содержит " << collection.size() << " объектов.\n";
        ProcessCollection(collection);

        std::cout << "\n--- Проверка пустой коллекции ---\n";
        std::vector<std::unique_ptr<Transport>> empty_collection;
        ProcessCollection(empty_collection);

        std::cout << "\n--- Очистка коллекции ---\n";
        collection.clear();
        std::cout << "После clear() размер коллекции: " << collection.size() << "\n";
    }

    /**
     * @brief Выводит элементы вектора в поток.
     * @tparam T Тип элементов.
     * @param os Поток вывода.
     * @param values Вектор для вывода.
     */
    template <typename T>
    void PrintVector(std::ostream& os, const std::vector<T>& values) {
        os << "[";
        for (std::size_t i = 0; i < values.size(); ++i) {
            if (i > 0) {
                os << ", ";
            }
            os << values[i];
        }
        os << "]";
    }

    /**
     * @brief Демонстрирует работу задания 3 (шаблон функции Minimum).
     */
    void RunTask3() {
        std::cout << "\n=== Задание 3: Шаблон функции Minimum ===\n";

        std::cout << "\n--- Тип int ---\n";
        std::vector<std::vector<int>> int_cases = {
            {},
            {42},
            {5, 3, 8, 3, 1, 9},
        };
        for (const auto& v : int_cases) {
            std::cout << "Вектор: ";
            PrintVector(std::cout, v);
            try {
                std::cout << " -> минимум: " << Minimum(v) << "\n";
            }
            catch (const std::invalid_argument& e) {
                std::cout << " -> исключение: " << e.what() << "\n";
            }
        }

        std::cout << "\n--- Тип double ---\n";
        std::vector<std::vector<double>> double_cases = {
            {},
            {3.14},
            {2.5, 2.5, 1.75, 1.75, 4.0},
        };
        for (const auto& v : double_cases) {
            std::cout << "Вектор: ";
            PrintVector(std::cout, v);
            try {
                std::cout << " -> минимум: " << Minimum(v) << "\n";
            }
            catch (const std::invalid_argument& e) {
                std::cout << " -> исключение: " << e.what() << "\n";
            }
        }

        std::cout << "\n--- Тип std::string ---\n";
        std::vector<std::vector<std::string>> string_cases = {
            {},
            {"single"},
            {"banana", "apple", "grape", "cherry"},
        };
        for (const auto& v : string_cases) {
            std::cout << "Вектор: ";
            PrintVector(std::cout, v);
            try {
                std::cout << " -> минимум: " << Minimum(v) << "\n";
            }
            catch (const std::invalid_argument& e) {
                std::cout << " -> исключение: " << e.what() << "\n";
            }
        }
    }

    /**
     * @brief Демонстрирует работу задания 4 (шаблонный класс Queue).
     */
    void RunTask4() {
        std::cout << "\n=== Задание 4: Шаблонный класс Queue ===\n";

        std::cout << "\n--- Тип int ---\n";
        Queue<int> int_queue;
        int_queue.push(10);
        int_queue.push(20);
        int_queue.push(30);
        int_queue.push(20);
        int_queue.push(40);
        std::cout << "Размер: " << int_queue.size() << "\n";
        std::cout << "Очередь: ";
        int_queue.print(std::cout);
        std::cout << "\n";
        std::cout << "front(): " << int_queue.front() << "\n";
        int_queue.pop();
        std::cout << "После pop(): ";
        int_queue.print(std::cout);
        std::cout << "\n";
        std::cout << "front(): " << int_queue.front() << "\n";
        std::cout << "empty(): " << (int_queue.empty() ? "true" : "false") << "\n";

        std::cout << "\n--- Тип std::string ---\n";
        Queue<std::string> string_queue;
        string_queue.push("alpha");
        string_queue.push("beta");
        string_queue.push("gamma");
        string_queue.push("beta");
        string_queue.push("delta");
        std::cout << "Размер: " << string_queue.size() << "\n";
        std::cout << "Очередь: ";
        string_queue.print(std::cout);
        std::cout << "\n";
        std::cout << "front(): " << string_queue.front() << "\n";
        string_queue.pop();
        std::cout << "После pop(): ";
        string_queue.print(std::cout);
        std::cout << "\n";

        std::cout << "\n--- Тип Record ---\n";
        Queue<Record> record_queue;
        record_queue.push(Record(1, "one"));
        record_queue.push(Record(2, "two"));
        record_queue.push(Record(3, "three"));
        record_queue.push(Record(2, "two-again"));
        record_queue.push(Record(4, "four"));
        std::cout << "Размер: " << record_queue.size() << "\n";
        std::cout << "Очередь: ";
        record_queue.print(std::cout);
        std::cout << "\n";
        std::cout << "front(): " << record_queue.front() << "\n";
        record_queue.pop();
        std::cout << "После pop(): ";
        record_queue.print(std::cout);
        std::cout << "\n";

        std::cout << "\n--- Проверка пустой очереди ---\n";
        Queue<int> empty_queue;
        std::cout << "empty(): " << (empty_queue.empty() ? "true" : "false") << "\n";
        try {
            std::cout << "front(): " << empty_queue.front() << "\n";
        }
        catch (const std::out_of_range& e) {
            std::cout << "front() -> исключение: " << e.what() << "\n";
        }
        try {
            empty_queue.pop();
        }
        catch (const std::out_of_range& e) {
            std::cout << "pop() -> исключение: " << e.what() << "\n";
        }
    }

    /**
     * @brief Выводит главное меню.
     */
    void PrintMenu() {
        std::cout << "\n===== Меню =====\n";
        std::cout << "1 - Задание 1 (Наследование)\n";
        std::cout << "2 - Задание 2 (Абстрактные классы и полиморфизм)\n";
        std::cout << "3 - Задание 3 (Шаблон функции Minimum)\n";
        std::cout << "4 - Задание 4 (Шаблонный класс Queue)\n";
        std::cout << "0 - Выход\n";
        std::cout << "Выберите пункт: ";
    }

}

/**
 * @brief Точка входа в программу.
 * @return Код возврата.
 */
int main() {
    std::cout << "Лабораторная работа: Язык программирования C++\n";
    while (true) {
        PrintMenu();
        int choice = InputValidator::ReadIntInRange("", 0, 4);
        if (choice == 0) {
            std::cout << "Выход.\n";
            break;
        }
        switch (choice) {
        case 1:
            RunTask1();
            break;
        case 2:
            RunTask2();
            break;
        case 3:
            RunTask3();
            break;
        case 4:
            RunTask4();
            break;
        default:
            break;
        }
    }
    return 0;
}