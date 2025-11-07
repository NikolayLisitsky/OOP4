// src/main.cpp
#include <iostream>
#include <memory>
#include <limits>
#include "include/rectangle.h"
#include "include/romb.h"
#include "include/trapecia.h"
#include "include/array.h"

void printFigure(size_t index, const Figure<int>& fig) {
    auto center = fig.centroid();
    size_t count;
    auto verts = fig.getVertices(count);

    std::cout << "Figure #" << index << ":\n";
    std::cout << "  Centroid: (" << center.x << ", " << center.y << ")\n";
    std::cout << "  Vertices: ";
    for (size_t i = 0; i < count; ++i) {
        std::cout << "(" << verts[i]->x << "," << verts[i]->y << ") ";
    }
    std::cout << "\n  Area: " << static_cast<double>(fig) << "\n\n";
}

void printAllFigures(const Array<std::shared_ptr<Figure<int>>>& figures) {
    if (figures.size() == 0) {
        std::cout << "No figures in the array.\n\n";
        return;
    }

    std::cout << "\n=== All Figures ===\n";
    for (size_t i = 0; i < figures.size(); ++i) {
        printFigure(i, *figures[i]);
    }
}

double computeTotalArea(const Array<std::shared_ptr<Figure<int>>>& figures) {
    double total = 0.0;
    for (size_t i = 0; i < figures.size(); ++i) {
        total += static_cast<double>(*figures[i]);
    }
    return total;
}

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    Array<std::shared_ptr<Figure<int>>> figures;
    bool running = true;

    std::cout << "============================================\n";
    std::cout << "  Лабораторная работа №4: Геометрические фигуры\n";
    std::cout << "  Вариант 27: Прямоугольник, Трапеция, Ромб\n";
    std::cout << "============================================\n\n";

    while (running) {
        std::cout << "Выберите действие:\n";
        std::cout << "1. Добавить фигуру\n";
        std::cout << "2. Показать все фигуры\n";
        std::cout << "3. Удалить фигуру по индексу\n";
        std::cout << "4. Показать общую площадь\n";
        std::cout << "5. Пример: массив Rectangle<int>\n";
        std::cout << "0. Выход\n";
        std::cout << "Ваш выбор: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cout << "\n❌ Некорректный ввод! Пожалуйста, введите число.\n\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: {
                std::cout << "\nВыберите тип фигуры:\n";
                std::cout << "1. Прямоугольник (width, height)\n";
                std::cout << "2. Трапеция (top_base, bottom_base, height)\n";
                std::cout << "3. Ромб (diagonal1, diagonal2)\n";
                std::cout << "Ваш выбор: ";

                int figType;
                if (!(std::cin >> figType)) {
                    std::cout << "❌ Некорректный ввод!\n\n";
                    clearInputBuffer();
                    break;
                }

                if (figType == 1) {
                    int w, h;
                    std::cout << "Введите ширину и высоту: ";
                    if (std::cin >> w >> h) {
                        figures.push_back(std::make_shared<Rectangle<int>>(w, h));
                        std::cout << "✅ Прямоугольник добавлен.\n\n";
                    } else {
                        std::cout << "❌ Ошибка ввода параметров!\n\n";
                        clearInputBuffer();
                    }
                } else if (figType == 2) {
                    int top, bot, h;
                    std::cout << "Введите верхнее основание, нижнее основание и высоту: ";
                    if (std::cin >> top >> bot >> h) {
                        figures.push_back(std::make_shared<Trapecia<int>>(top, bot, h));
                        std::cout << "✅ Трапеция добавлена.\n\n";
                    } else {
                        std::cout << "❌ Ошибка ввода параметров!\n\n";
                        clearInputBuffer();
                    }
                } else if (figType == 3) {
                    int d1, d2;
                    std::cout << "Введите длины диагоналей: ";
                    if (std::cin >> d1 >> d2) {
                        figures.push_back(std::make_shared<Romb<int>>(d1, d2));
                        std::cout << "✅ Ромб добавлен.\n\n";
                    } else {
                        std::cout << "❌ Ошибка ввода параметров!\n\n";
                        clearInputBuffer();
                    }
                } else {
                    std::cout << "❌ Неизвестный тип фигуры.\n\n";
                }
                break;
            }

            case 2:
                printAllFigures(figures);
                break;

            case 3: {
                if (figures.size() == 0) {
                    std::cout << "\n❌ Нет фигур для удаления.\n\n";
                    break;
                }
                printAllFigures(figures);
                std::cout << "Введите индекс фигуры для удаления (0–" << figures.size() - 1 << "): ";
                size_t idx;
                if (std::cin >> idx && idx < figures.size()) {
                    figures.remove(idx);
                    std::cout << "✅ Фигура #" << idx << " удалена.\n\n";
                } else {
                    std::cout << "❌ Неверный индекс!\n\n";
                    clearInputBuffer();
                }
                break;
            }

            case 4: {
                double total = computeTotalArea(figures);
                std::cout << "\nОбщая площадь всех фигур: " << total << "\n\n";
                break;
            }

            case 5: {
                std::cout << "\n=== Пример: Array<Rectangle<int>> ===\n";
                Array<Rectangle<int>> rects;
                rects.push_back(Rectangle<int>(4, 6));
                rects.push_back(Rectangle<int>(10, 2));
                for (size_t i = 0; i < rects.size(); ++i) {
                    printFigure(i, rects[i]);
                }
                break;
            }

            case 0:
                std::cout << "\nДо свидания! 👋\n";
                running = false;
                break;

            default:
                std::cout << "\n❌ Неверный выбор. Попробуйте снова.\n\n";
        }
    }

    return 0;
}