#include "lab04/figures.hpp"

#include <cmath>
#include <istream>
#include <numbers>
#include <ostream>
#include <stdexcept>

bool isValidDimension(double param) {
    return std::isfinite(param) && param >= 0.0;
}

void validateDimension(double param) {
    if (!isValidDimension(param)) {
        throw std::invalid_argument("Radius must be finite and non-negative");
    }
}

Sphere::Sphere(double r) : radius_{r} {
    validateDimension(r);
}

double Sphere::metric() const {
    return (4.0 / 3.0) * std::numbers::pi * radius_ * radius_ * radius_;
}

double Sphere::surfaceArea() const {
    return 4.0 * std::numbers::pi * radius_ * radius_;
}

double Sphere::radius() const {
    return radius_;
}

void Sphere::print(std::ostream& stream) const {
    stream << "Sphere: r=" << radius_ << " volume=" << metric();
}

void Sphere::read(std::istream& stream) {
    double r{};
    if (!(stream >> r)) {
        return;
    }

    if (!isValidDimension(r)) {
        stream.setstate(std::ios::failbit);  // помечает ввод как неудачный
        return;
    }

    radius_ = r;
}

Cube::Cube(double a) : edge_(a) {
    validateDimension(a);
}
double Cube::metric() const {
    return edge_ * edge_ * edge_;
}

double Cube::surfaceArea() const {
    return 6 * edge_ * edge_;
}

double Cube::edge() const {
    return edge_;
}

void Cube::print(std::ostream& stream) const {
    stream << "Cube: a=" << edge_ << " volume=" << metric();
}

void Cube::read(
    std::istream& stream) {  // подумать стоит ли это вынести в реализацию базового класса
    double a{};
    if (!(stream >> a)) {
        return;
    }

    if (!isValidDimension(a)) {
        stream.setstate(std::ios::failbit);
        return;
    }

    edge_ = a;
}

Cone::Cone(double radius, double height) : radius_(radius), height_(height) {
    validateDimension(radius);
    validateDimension(height);
}

double Cone::metric() const {
    return (1.0 / 3.0) * std::numbers::pi * radius_ * radius_ * height_;
}

double Cone::slantHeight() const {
    return std::hypot(radius_, height_);
}

double Cone::surfaceArea() const {
    return std::numbers::pi * radius_ * (radius_ + slantHeight());
}

void Cone::print(std::ostream& stream) const {
    stream << "Cone: r=" << radius_ << " h=" << height_ << " volume=" << metric();
}

void Cone::read(std::istream& stream) {
    double r{}, h{};

    if (!(stream >> r >> h)) {
        return;
    }

    if (!isValidDimension(r) || !isValidDimension(h)) {
        stream.setstate(std::ios::failbit);
        return;
    }

    radius_ = r;
    height_ = h;
}

std::ostream& operator<<(std::ostream& stream, const DimensionFigure& figure) {
    figure.print(stream);
    return stream;
}

std::istream& operator>>(std::istream& stream, DimensionFigure& figure) {
    figure.read(stream);
    return stream;
}

DimensionFigure::operator double() const {
    return metric();
}

bool DimensionFigure::operator==(const DimensionFigure& other) const {
    constexpr double eps = 1e-6;
    return std::abs(metric() - other.metric()) < eps;
}
DimensionFigure* Sphere::clone() const {
    return new Sphere(*this);
}

DimensionFigure* Cube::clone() const {
    return new Cube(*this);
}

DimensionFigure* Cone::clone() const {
    return new Cone(*this);
}