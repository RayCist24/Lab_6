#include "input_validator.h"

#include <iostream>
#include <limits>
#include <string>

namespace {

    /**
     * @brief Очищает поток ввода после ошибки чтения.
     */
    void ClearInput() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

}

int InputValidator::ReadInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            ClearInput();
            return value;
        }
        std::cout << "Ошибка: введите целое число.\n";
        ClearInput();
    }
}

int InputValidator::ReadIntInRange(const std::string& prompt, int min,
    int max) {
    while (true) {
        int value = ReadInt(prompt);
        if (value >= min && value <= max) {
            return value;
        }
        std::cout << "Ошибка: число должно быть в диапазоне [" << min << ", "
            << max << "].\n";
    }
}

double InputValidator::ReadDouble(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            ClearInput();
            return value;
        }
        std::cout << "Ошибка: введите число.\n";
        ClearInput();
    }
}

double InputValidator::ReadPositiveDouble(const std::string& prompt) {
    while (true) {
        double value = ReadDouble(prompt);
        if (value > 0.0) {
            return value;
        }
        std::cout << "Ошибка: число должно быть положительным (> 0).\n";
    }
}

double InputValidator::ReadDoubleInRange(const std::string& prompt, double min,
    double max) {
    while (true) {
        double value = ReadDouble(prompt);
        if (value >= min && value <= max) {
            return value;
        }
        std::cout << "Ошибка: число должно быть в диапазоне [" << min << ", "
            << max << "].\n";
    }
}

std::string InputValidator::ReadNonEmptyString(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value;
        std::getline(std::cin, value);
        if (!value.empty() && value.back() == '\r') {
            value.pop_back();
        }
        if (!value.empty()) {
            return value;
        }
        std::cout << "Ошибка: строка не должна быть пустой.\n";
    }
}