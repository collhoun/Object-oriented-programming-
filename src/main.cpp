#include <iostream>

#include "lab04/collection.hpp"
#include "lab04/figures.hpp"

int main() {
    FigureCollection figures;

    figures.add(new Sphere(2.0));
    figures.add(new Cube(3.0));
    figures.add(new Cone(3.0, 4.0));

    for (std::size_t i = 0; i < figures.size(); ++i) {
        const DimensionFigure& figure = figures.at(i);

        std::cout << figure << '\n';
        std::cout << "Surface area: " << figure.surfaceArea() << '\n';

        if (const auto* sphere = dynamic_cast<const Sphere*>(&figure)) {
            std::cout << "Radius: " << sphere->radius() << '\n';
        } else if (const auto* cube = dynamic_cast<const Cube*>(&figure)) {
            std::cout << "Edge: " << cube->edge() << '\n';
        } else if (const auto* cone = dynamic_cast<const Cone*>(&figure)) {
            std::cout << "Slant height: " << cone->slantHeight() << '\n';
        }

        std::cout << '\n';
    }

    std::cout << "Total volume: " << figures.total_metric() << '\n';

    const Sphere sphere(1.0);
    const Cone cone(1.0, 4.0);

    std::cout << std::boolalpha;
    std::cout << "Sphere and cone have equal volumes: " << (sphere == cone) << '\n';

    std::cout << "Sphere converted to double: " << static_cast<double>(sphere) << '\n';

    return 0;
}