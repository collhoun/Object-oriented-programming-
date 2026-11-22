#include "lab04/figures.hpp"

#include <gtest/gtest.h>

#include <numbers>
#include <sstream>
#include <string>
#include <utility>

#include "lab04/collection.hpp"

constexpr double eps = 1e-6;

TEST(SphereTest, ComputesVolumeAndSurfaceArea) {
    const Sphere sphere(2.0);

    EXPECT_NEAR(sphere.metric(), (32.0 / 3.0) * std::numbers::pi, eps);

    EXPECT_NEAR(sphere.surfaceArea(), 16.0 * std::numbers::pi, eps);
}

TEST(CubeTest, ComputesVolumeAndSurfaceArea) {
    const Cube cube(3.0);

    EXPECT_NEAR(cube.metric(), 27.0, eps);
    EXPECT_NEAR(cube.surfaceArea(), 54.0, eps);
}

TEST(ConeTest, ComputesVolumeAndSurfaceArea) {
    const Cone cone(3.0, 4.0);

    EXPECT_NEAR(cone.metric(), 12.0 * std::numbers::pi, eps);
    EXPECT_NEAR(cone.surfaceArea(), 24.0 * std::numbers::pi, eps);
}

TEST(SphereTest, ReturnsRadiusAndSupportsZeroSize) {
    const Sphere sphere(2.5);
    const Sphere empty;

    EXPECT_DOUBLE_EQ(sphere.radius(), 2.5);
    EXPECT_DOUBLE_EQ(empty.radius(), 0.0);
    EXPECT_DOUBLE_EQ(empty.metric(), 0.0);
    EXPECT_DOUBLE_EQ(empty.surfaceArea(), 0.0);
}

TEST(CubeTest, ReturnsEdgeAndSupportsZeroSize) {
    const Cube cube(2.5);
    const Cube empty;

    EXPECT_DOUBLE_EQ(cube.edge(), 2.5);
    EXPECT_DOUBLE_EQ(empty.edge(), 0.0);
    EXPECT_DOUBLE_EQ(empty.metric(), 0.0);
    EXPECT_DOUBLE_EQ(empty.surfaceArea(), 0.0);
}

TEST(ConeTest, ReturnsSlantHeightAndSupportsZeroSize) {
    const Cone cone(3.0, 4.0);
    const Cone empty;

    EXPECT_NEAR(cone.slantHeight(), 5.0, eps);
    EXPECT_DOUBLE_EQ(empty.slantHeight(), 0.0);
    EXPECT_DOUBLE_EQ(empty.metric(), 0.0);
    EXPECT_DOUBLE_EQ(empty.surfaceArea(), 0.0);
}

TEST(PolymorphismTest, CastsToCorrectTypes) {
    Sphere sphere(2.0);
    Cube cube(3.0);
    Cone cone(3.0, 4.0);

    DimensionFigure* sphereBase = &sphere;
    DimensionFigure* cubeBase = &cube;
    DimensionFigure* coneBase = &cone;

    auto* spherePointer = dynamic_cast<Sphere*>(sphereBase);
    auto* cubePointer = dynamic_cast<Cube*>(cubeBase);
    auto* conePointer = dynamic_cast<Cone*>(coneBase);

    ASSERT_NE(spherePointer, nullptr);
    ASSERT_NE(cubePointer, nullptr);
    ASSERT_NE(conePointer, nullptr);

    EXPECT_DOUBLE_EQ(spherePointer->radius(), 2.0);
    EXPECT_DOUBLE_EQ(cubePointer->edge(), 3.0);
    EXPECT_NEAR(conePointer->slantHeight(), 5.0, eps);
}

TEST(PolymorphismTest, WrongCastReturnsNullptr) {
    Cube cube(3.0);
    DimensionFigure* figure = &cube;

    EXPECT_EQ(dynamic_cast<Sphere*>(figure), nullptr);
    EXPECT_EQ(dynamic_cast<Cone*>(figure), nullptr);
}

TEST(StreamTest, PrintsClassNamesAndFields) {
    const Sphere sphere(2.0);
    const Cube cube(3.0);
    const Cone cone(3.0, 4.0);

    std::ostringstream stream;
    stream << sphere << '\n' << cube << '\n' << cone;

    const std::string output = stream.str();

    EXPECT_NE(output.find("Sphere: r=2"), std::string::npos);
    EXPECT_NE(output.find("Cube: a=3"), std::string::npos);
    EXPECT_NE(output.find("Cone: r=3 h=4"), std::string::npos);
    EXPECT_NE(output.find("volume="), std::string::npos);
}

TEST(StreamTest, ReadsDimensions) {
    Sphere sphere;
    Cube cube;
    Cone cone;

    std::istringstream stream("2 3 3 4");
    stream >> sphere >> cube >> cone;

    ASSERT_FALSE(stream.fail());

    EXPECT_DOUBLE_EQ(sphere.radius(), 2.0);
    EXPECT_DOUBLE_EQ(cube.edge(), 3.0);
    EXPECT_NEAR(cone.metric(), 12.0 * std::numbers::pi, eps);
    EXPECT_NEAR(cone.slantHeight(), 5.0, eps);
}
TEST(StreamTest, InvalidInputPreservesExistingDimensions) {
    Sphere sphere(2.0);
    Cube cube(3.0);
    Cone cone(3.0, 4.0);

    std::istringstream sphereInput("-1");
    std::istringstream cubeInput("abc");
    std::istringstream coneInput("7 -2");

    sphereInput >> sphere;
    cubeInput >> cube;
    coneInput >> cone;

    EXPECT_TRUE(sphereInput.fail());
    EXPECT_TRUE(cubeInput.fail());
    EXPECT_TRUE(coneInput.fail());

    EXPECT_DOUBLE_EQ(sphere.radius(), 2.0);
    EXPECT_DOUBLE_EQ(cube.edge(), 3.0);
    EXPECT_NEAR(cone.metric(), 12.0 * std::numbers::pi, eps);
    EXPECT_NEAR(cone.slantHeight(), 5.0, eps);
    std::istringstream incompleteInput("10");
    incompleteInput >> cone;

    EXPECT_TRUE(incompleteInput.fail());
    EXPECT_NEAR(cone.slantHeight(), 5.0, eps);
}

TEST(OperatorTest, ComparesVolumesWithTolerance) {
    const Sphere sphere(1.0);
    const Cone sameVolume(1.0, 4.0);
    const Cube cube(1.0);
    const Cube almostSame(1.0 + 1e-8);
    const Cube different(2.0);

    EXPECT_TRUE(sphere == sameVolume);
    EXPECT_TRUE(cube == almostSame);
    EXPECT_FALSE(cube == different);
    EXPECT_TRUE(cube != different);
}

TEST(OperatorTest, ConvertsToDoublePolymorphically) {
    const Cube cube(3.0);
    const DimensionFigure& figure = cube;

    EXPECT_DOUBLE_EQ(static_cast<double>(figure), 27.0);
}

TEST(CollectionTest, StartsEmpty) {
    const FigureCollection figures;

    EXPECT_TRUE(figures.empty());
    EXPECT_EQ(figures.size(), 0u);
    EXPECT_EQ(figures.capacity(), 0u);
    EXPECT_DOUBLE_EQ(figures.total_metric(), 0.0);
}
TEST(CollectionTest, AddsDifferentTypesAndSumsVolumes) {
    FigureCollection figures;

    figures.add(new Sphere(1.0));
    figures.add(new Cube(2.0));
    figures.add(new Cone(1.0, 3.0));

    EXPECT_FALSE(figures.empty());
    ASSERT_EQ(figures.size(), 3u);
    EXPECT_GE(figures.capacity(), figures.size());

    EXPECT_NEAR(figures.total_metric(), 8.0 + (7.0 / 3.0) * std::numbers::pi, eps);

    const FigureCollection& constFigures = figures;

    EXPECT_NE(dynamic_cast<const Sphere*>(&constFigures.at(0)), nullptr);
    EXPECT_NE(dynamic_cast<const Cube*>(&constFigures.at(1)), nullptr);
    EXPECT_NE(dynamic_cast<const Cone*>(&constFigures.at(2)), nullptr);
    figures.add(nullptr);
    figures.add(&figures.at(0));

    EXPECT_EQ(figures.size(), 3u);
}

TEST(CollectionTest, RemovesElementAndPreservesOrder) {
    FigureCollection figures;

    figures.add(new Cube(1.0));
    figures.add(new Cube(2.0));
    figures.add(new Cube(3.0));

    figures.remove(1);

    ASSERT_EQ(figures.size(), 2u);
    EXPECT_DOUBLE_EQ(figures.at(0).metric(), 1.0);
    EXPECT_DOUBLE_EQ(figures.at(1).metric(), 27.0);
    EXPECT_DOUBLE_EQ(figures.total_metric(), 28.0);

    figures.remove(100);
    EXPECT_EQ(figures.size(), 2u);
}

TEST(CollectionTest, ClearsAndCanBeReused) {
    FigureCollection figures;

    figures.add(new Sphere(1.0));
    figures.add(new Cone(3.0, 4.0));

    const std::size_t previousCapacity = figures.capacity();

    figures.clear();

    EXPECT_TRUE(figures.empty());
    EXPECT_EQ(figures.size(), 0u);
    EXPECT_EQ(figures.capacity(), previousCapacity);
    EXPECT_DOUBLE_EQ(figures.total_metric(), 0.0);

    figures.add(new Cube(2.0));

    ASSERT_EQ(figures.size(), 1u);
    EXPECT_DOUBLE_EQ(figures.total_metric(), 8.0);
}

TEST(CollectionTest, CopyConstructorCreatesIndependentObjects) {
    FigureCollection original;

    original.add(new Sphere(2.0));
    original.add(new Cube(3.0));
    original.add(new Cone(3.0, 4.0));

    FigureCollection copy(original);

    ASSERT_EQ(copy.size(), original.size());

    for (std::size_t i = 0; i < original.size(); ++i) {
        EXPECT_NE(&copy.at(i), &original.at(i));
        EXPECT_NEAR(copy.at(i).metric(), original.at(i).metric(), eps);
    }

    EXPECT_NE(dynamic_cast<Sphere*>(&copy.at(0)), nullptr);
    EXPECT_NE(dynamic_cast<Cube*>(&copy.at(1)), nullptr);
    EXPECT_NE(dynamic_cast<Cone*>(&copy.at(2)), nullptr);

    std::istringstream input("5");
    input >> copy.at(0);

    ASSERT_FALSE(input.fail());
    EXPECT_NEAR(original.at(0).metric(), (32.0 / 3.0) * std::numbers::pi, eps);

    original.clear();

    EXPECT_EQ(copy.size(), 3u);
    EXPECT_NEAR(copy.at(0).metric(), (500.0 / 3.0) * std::numbers::pi, eps);
}

TEST(CollectionTest, CopyAssignmentCreatesIndependentObjects) {
    FigureCollection original;
    original.add(new Cube(2.0));

    FigureCollection copy;
    copy.add(new Sphere(3.0));
    copy.add(new Cone(3.0, 4.0));

    copy = original;

    ASSERT_EQ(copy.size(), 1u);
    EXPECT_NE(&copy.at(0), &original.at(0));

    original.clear();

    EXPECT_DOUBLE_EQ(copy.at(0).metric(), 8.0);
    const FigureCollection& sameCollection = copy;
    copy = sameCollection;

    ASSERT_EQ(copy.size(), 1u);
    EXPECT_DOUBLE_EQ(copy.total_metric(), 8.0);
}

TEST(CollectionTest, MoveOperationsTransferOwnership) {
    FigureCollection source;
    source.add(new Cube(2.0));

    const DimensionFigure* originalAddress = &source.at(0);

    FigureCollection moved(std::move(source));

    EXPECT_TRUE(source.empty());
    ASSERT_EQ(moved.size(), 1u);
    EXPECT_EQ(&moved.at(0), originalAddress);

    FigureCollection destination;
    destination.add(new Sphere(3.0));

    destination = std::move(moved);

    EXPECT_TRUE(moved.empty());
    ASSERT_EQ(destination.size(), 1u);
    EXPECT_EQ(&destination.at(0), originalAddress);
    EXPECT_DOUBLE_EQ(destination.total_metric(), 8.0);

    source.add(new Cube(3.0));
    EXPECT_DOUBLE_EQ(source.total_metric(), 27.0);
}