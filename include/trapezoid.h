#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "figure.h"

class Trapezoid : public Figure {
private:
    std::pair<double, double> vertices[4];

public:
    Trapezoid();
    Trapezoid(const std::pair<double, double>& v1,
              const std::pair<double, double>& v2,
              const std::pair<double, double>& v3,
              const std::pair<double, double>& v4);

    std::pair<double, double> get_vertex(int index) const;
    void set_vertex(int index, const std::pair<double, double>& v);

    std::pair<double, double> get_center() const override;
    double get_area() const override;

    Figure& operator=(const Figure& other) override;
    Figure& operator=(Figure&& other) noexcept override;
    bool operator==(const Figure& other) const override;

    void print_vertices(std::ostream& os) const override;
    void read_vertices(std::istream& is) override;
};

#endif