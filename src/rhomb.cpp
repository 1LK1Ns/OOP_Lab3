#include "../include/rhomb.h"
#include <cmath>
#include <stdexcept>

Rhomb::Rhomb() : vertices{{0,0}, {1,0}, {1.5,1}, {0.5,1}} {}

Rhomb::Rhomb(const std::pair<double, double>& v1,
             const std::pair<double, double>& v2,
             const std::pair<double, double>& v3,
             const std::pair<double, double>& v4) {
    vertices[0] = v1;
    vertices[1] = v2;
    vertices[2] = v3;
    vertices[3] = v4;
}

std::pair<double, double> Rhomb::get_vertex(int index) const {
    if (index < 0 || index >= 4) throw std::out_of_range("Неверный индекс вершины");
    return vertices[index];
}

void Rhomb::set_vertex(int index, const std::pair<double, double>& v) {
    if (index < 0 || index >= 4) throw std::out_of_range("Неверный индекс вершины");
    vertices[index] = v;
}

std::pair<double, double> Rhomb::get_center() const {
    double cx = 0, cy = 0;
    for (int i = 0; i < 4; ++i) {
        cx += vertices[i].first;
        cy += vertices[i].second;
    }
    cx /= 4.0;
    cy /= 4.0;
    return {cx, cy};
}

double Rhomb::get_area() const {
    double area = 0;
    for (int i = 0; i < 4; ++i) {
        int j = (i + 1) % 4;
        area += vertices[i].first * vertices[j].second;
        area -= vertices[j].first * vertices[i].second;
    }
    return std::abs(area) / 2.0;
}

Figure& Rhomb::operator=(const Figure& other) {
    if (this != &other) {
        const Rhomb* otherRhomb = dynamic_cast<const Rhomb*>(&other);
        if (otherRhomb) {
            for (int i = 0; i < 4; ++i) {
                vertices[i] = otherRhomb->vertices[i];
            }
        } else {
            throw std::invalid_argument("Нельзя назначить другой тип фигуры");
        }
    }
    return *this;
}

Figure& Rhomb::operator=(Figure&& other) noexcept {
    if (this != &other) {
        Rhomb* otherRhomb = dynamic_cast<Rhomb*>(&other);
        if (otherRhomb) {
            for (int i = 0; i < 4; ++i) {
                vertices[i] = std::move(otherRhomb->vertices[i]);
            }
        }
    }
    return *this;
}

bool Rhomb::operator==(const Figure& other) const {
    const Rhomb* otherRhomb = dynamic_cast<const Rhomb*>(&other);
    if (!otherRhomb) return false;
    for (int i = 0; i < 4; ++i) {
        if (vertices[i] != otherRhomb->vertices[i]) return false;
    }
    return true;
}

void Rhomb::print_vertices(std::ostream& os) const {
    os << "Ромб: ";
    for (int i = 0; i < 4; ++i) {
        os << "(" << vertices[i].first << ", " << vertices[i].second << ")";
        if (i < 3) os << ", ";
    }
}

void Rhomb::read_vertices(std::istream& is) {
    std::cout << "Введите 4 вершины ромба (x1 y1 x2 y2 x3 y3 x4 y4): ";
    for (int i = 0; i < 4; ++i) {
        is >> vertices[i].first >> vertices[i].second;
    }
}