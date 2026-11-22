#pragma once

#include <iosfwd>

class DimensionFigure {
   public:
    virtual ~DimensionFigure() = default;

    virtual double metric() const = 0;
    virtual double surfaceArea() const = 0;
    virtual void print(std::ostream&) const = 0;
    virtual void read(std::istream&) = 0;
    explicit operator double() const;
    bool operator==(const DimensionFigure& other) const;
    virtual DimensionFigure* clone() const = 0;
};

std::ostream& operator<<(std::ostream&, const DimensionFigure&);
std::istream& operator>>(std::istream&, DimensionFigure&);

class Sphere : public DimensionFigure {
   private:
    double radius_{0.0};

   public:
    Sphere() = default;
    explicit Sphere(double r);

    double metric() const override;
    double surfaceArea() const override;
    void print(std::ostream&) const override;
    void read(std::istream&) override;
    DimensionFigure* clone() const override;
    double radius() const;
};

class Cube : public DimensionFigure {
   private:
    double edge_{0.0};

   public:
    Cube() = default;
    explicit Cube(double a);

    double metric() const override;
    double surfaceArea() const override;
    void print(std::ostream&) const override;
    void read(std::istream&) override;
    DimensionFigure* clone() const override;
    double edge() const;
};

class Cone : public DimensionFigure {
   private:
    double radius_{0.0};
    double height_{0.0};

   public:
    Cone() = default;
    Cone(double radius, double height);

    double metric() const override;
    double surfaceArea() const override;
    double slantHeight() const;
    void print(std::ostream&) const override;
    void read(std::istream&) override;
    DimensionFigure* clone() const override;
};