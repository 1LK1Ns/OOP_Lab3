#include "include/trapezoid.h"
#include "include/rhomb.h"
#include "include/pentagon.h"
#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>

std::unique_ptr<Figure> create_figure(int type) {
    switch (type) {
        case 1:
            return std::make_unique<Trapezoid>();
        case 2:
            return std::make_unique<Rhomb>();
        case 3:
            return std::make_unique<Pentagon>();
        default:
            throw std::invalid_argument("Неизвестный тип фигуры");
    }
}

void input_figure(std::unique_ptr<Figure>& fig) {
    std::cout << "Выберите фигуру:\n";
    std::cout << "1. Трапеция\n";
    std::cout << "2. Ромб\n";
    std::cout << "3. 5-угольник\n";
    std::cout << "Введите число: ";
    int choice;
    std::cin >> choice;

    fig = create_figure(choice);
    std::cin >> *fig;
}

void print_figure_info(const Figure& fig) {
    std::cout << fig << std::endl;
    auto center = fig.get_center();
    std::cout << "Геометрический центр: (" << center.first << ", " << center.second << ")" << std::endl;
    std::cout << "Площадь: " << static_cast<double>(fig) << std::endl;
    std::cout << "--------------------------" << std::endl;
}

double get_total_area(const std::vector<std::unique_ptr<Figure>>& figures) {
    double total = 0.0;
    for (const auto& fig : figures) {
        if (fig) {
            total += static_cast<double>(*fig);
        }
    }
    return total;
}

void remove_figure(std::vector<std::unique_ptr<Figure>>& figures, int index) {
    if (index < 0 || index >= static_cast<int>(figures.size())) {
        throw std::out_of_range("Индекс за границей");
    }
    figures.erase(figures.begin() + index);
    std::cout << "Фигура по индексу " << index << " была удалена." << std::endl;
}

int main() {
    std::vector<std::unique_ptr<Figure>> figures;

    char choice;
    do {
        std::cout << "\n=== Меню ===\n";
        std::cout << "1. Добавить новую фигуру\n";
        std::cout << "2. Вывести информацию о фигурах\n";
        std::cout << "3. Посчитать общую площадь\n";
        std::cout << "4. Удалить фигуру по индексу\n";
        std::cout << "5. Выход\n";
        std::cout << "Введите число: ";
        std::cin >> choice;

        switch (choice) {
            case '1': {
                std::unique_ptr<Figure> newFig;
                try {
                    input_figure(newFig);
                    figures.push_back(std::move(newFig));
                    std::cout << "Фигура добавлена" << std::endl;
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка: " << e.what() << std::endl;
                }
                break;
            }
            case '2': {
                if (figures.empty()) {
                    std::cout << "Нет фигур для вывода." << std::endl;
                } else {
                    std::cout << "\n=== Все фигуры ===\n";
                    for (size_t i = 0; i < figures.size(); ++i) {
                        std::cout << "Фигура #" << i + 1 << ": ";
                        print_figure_info(*figures[i]);
                    }
                }
                break;
            }
            case '3': {
                double totalArea = get_total_area(figures);
                std::cout << "Общая площадь всех фигур: " << totalArea << std::endl;
                break;
            }
            case '4': {
                if (figures.empty()) {
                    std::cout << "Нет фигур для удаления." << std::endl;
                } else {
                    int index;
                    std::cout << "Введите индекс фигуры для удаления (0-начало): ";
                    std::cin >> index;
                    try {
                        remove_figure(figures, index);
                    } catch (const std::exception& e) {
                        std::cerr << "Ошибка: " << e.what() << std::endl;
                    }
                }
                break;
            }
            case '5':
                std::cout << "Завершение программы." << std::endl;
                break;
            default:
                std::cout << "Неправильный выбор." << std::endl;
        }
    } while (choice != '5');

    return 0;
}