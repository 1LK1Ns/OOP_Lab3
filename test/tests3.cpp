#include <gtest/gtest.h>
#include "../include/trapezoid.h"
#include "../include/rhomb.h"
#include "../include/pentagon.h"
#include <sstream>
#include <memory>
#include <cmath>

bool double_equal(double a, double b, double epsilon = 1e-6) {
    return std::fabs(a - b) < epsilon;
}

class TrapezoidTest : public ::testing::Test {
protected:
    void SetUp() override {
        vertices[0] = {0.0, 0.0};
        vertices[1] = {4.0, 0.0};
        vertices[2] = {3.0, 3.0};
        vertices[3] = {1.0, 3.0};
        trapezoid = std::make_shared<Trapezoid>(vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    
    std::pair<double, double> vertices[4];
    std::shared_ptr<Trapezoid> trapezoid;
};

TEST_F(TrapezoidTest, ConstructorAndGetters) {
    for (int i = 0; i < 4; ++i) {
        auto vertex = trapezoid->get_vertex(i);
        EXPECT_DOUBLE_EQ(vertices[i].first, vertex.first);
        EXPECT_DOUBLE_EQ(vertices[i].second, vertex.second);
    }
}

TEST_F(TrapezoidTest, AreaCalculation) {
    double expected_area = (4.0 + 2.0) * 3.0 / 2.0;
    double actual_area = trapezoid->get_area();
    EXPECT_TRUE(double_equal(expected_area, actual_area));
}

TEST_F(TrapezoidTest, CenterCalculation) {
    auto center = trapezoid->get_center();
    double expected_x = (0.0 + 4.0 + 3.0 + 1.0) / 4.0;
    double expected_y = (0.0 + 0.0 + 3.0 + 3.0) / 4.0;
    EXPECT_TRUE(double_equal(expected_x, center.first));
    EXPECT_TRUE(double_equal(expected_y, center.second));
}

TEST_F(TrapezoidTest, StreamOutput) {
    std::stringstream ss;
    trapezoid->print_vertices(ss);
    
    std::string output = ss.str();
    EXPECT_FALSE(output.empty());
}

TEST_F(TrapezoidTest, StreamInput) {
    std::stringstream ss("0.0 0.0 4.0 0.0 3.0 3.0 1.0 3.0");
    Trapezoid trapezoid;
    trapezoid.read_vertices(ss);
    
    EXPECT_TRUE(double_equal(0.0, trapezoid.get_vertex(0).first));
    EXPECT_TRUE(double_equal(0.0, trapezoid.get_vertex(0).second));
    EXPECT_TRUE(double_equal(4.0, trapezoid.get_vertex(1).first));
    EXPECT_TRUE(double_equal(0.0, trapezoid.get_vertex(1).second));
}

TEST_F(TrapezoidTest, SetVertex) {
    Trapezoid trapezoid;
    std::pair<double, double> new_vertex{5.0, 5.0};
    trapezoid.set_vertex(0, new_vertex);
    
    auto vertex = trapezoid.get_vertex(0);
    EXPECT_DOUBLE_EQ(5.0, vertex.first);
    EXPECT_DOUBLE_EQ(5.0, vertex.second);
}

TEST_F(TrapezoidTest, DoubleConversion) {
    double area = static_cast<double>(*trapezoid);
    EXPECT_TRUE(double_equal(trapezoid->get_area(), area));
}

class RhombTest : public ::testing::Test {
protected:
    void SetUp() override {
        vertices[0] = {0.0, 4.0};
        vertices[1] = {3.0, 0.0};
        vertices[2] = {0.0, -4.0};
        vertices[3] = {-3.0, 0.0};
        rhomb = std::make_shared<Rhomb>(vertices[0], vertices[1], vertices[2], vertices[3]);
    }
    
    std::pair<double, double> vertices[4];
    std::shared_ptr<Rhomb> rhomb;
};

TEST_F(RhombTest, ConstructorAndGetters) {
    for (int i = 0; i < 4; ++i) {
        auto vertex = rhomb->get_vertex(i);
        EXPECT_DOUBLE_EQ(vertices[i].first, vertex.first);
        EXPECT_DOUBLE_EQ(vertices[i].second, vertex.second);
    }
}

TEST_F(RhombTest, AreaCalculation) {
    double expected_area = 24.0;
    double actual_area = rhomb->get_area();
    EXPECT_TRUE(double_equal(expected_area, actual_area));
}

TEST_F(RhombTest, CenterCalculation) {
    auto center = rhomb->get_center();
    EXPECT_TRUE(double_equal(0.0, center.first));
    EXPECT_TRUE(double_equal(0.0, center.second));
}

TEST_F(RhombTest, StreamInput) {
    std::stringstream ss("0.0 4.0 3.0 0.0 0.0 -4.0 -3.0 0.0");
    Rhomb rhomb;
    rhomb.read_vertices(ss);
    
    EXPECT_TRUE(double_equal(0.0, rhomb.get_vertex(0).first));
    EXPECT_TRUE(double_equal(4.0, rhomb.get_vertex(0).second));
    EXPECT_TRUE(double_equal(3.0, rhomb.get_vertex(1).first));
    EXPECT_TRUE(double_equal(0.0, rhomb.get_vertex(1).second));
}

class PentagonTest : public ::testing::Test {
protected:
    void SetUp() override {
        double angle = 2.0 * M_PI / 5.0;
        double radius = 5.0;
        
        for (int i = 0; i < 5; ++i) {
            vertices[i] = {
                radius * std::cos(i * angle),
                radius * std::sin(i * angle)
            };
        }
        pentagon = std::make_shared<Pentagon>(vertices[0], vertices[1], vertices[2], vertices[3], vertices[4]);
    }
    
    std::pair<double, double> vertices[5];
    std::shared_ptr<Pentagon> pentagon;
};

TEST_F(PentagonTest, ConstructorAndGetters) {
    for (int i = 0; i < 5; ++i) {
        auto vertex = pentagon->get_vertex(i);
        EXPECT_TRUE(double_equal(vertices[i].first, vertex.first));
        EXPECT_TRUE(double_equal(vertices[i].second, vertex.second));
    }
}

TEST_F(PentagonTest, AreaCalculation) {
    double side = std::sqrt(std::pow(vertices[1].first - vertices[0].first, 2) + 
                           std::pow(vertices[1].second - vertices[0].second, 2));
    double expected_area = (5.0 * side * side) / (4.0 * std::tan(M_PI / 5.0));
    double actual_area = pentagon->get_area();
    
    EXPECT_TRUE(double_equal(expected_area, actual_area, 0.001));
}

TEST_F(PentagonTest, CenterCalculation) {
    auto center = pentagon->get_center();
    EXPECT_TRUE(double_equal(0.0, center.first, 0.001));
    EXPECT_TRUE(double_equal(0.0, center.second, 0.001));
}

TEST_F(PentagonTest, StreamInput) {
    std::stringstream ss;
    for (int i = 0; i < 5; ++i) {
        ss << vertices[i].first << " " << vertices[i].second << " ";
    }
    
    Pentagon pentagon;
    pentagon.read_vertices(ss);
    
    EXPECT_TRUE(double_equal(vertices[0].first, pentagon.get_vertex(0).first, 0.001));
    EXPECT_TRUE(double_equal(vertices[0].second, pentagon.get_vertex(0).second, 0.001));
}

class PolymorphismTest : public ::testing::Test {
protected:
    void SetUp() override {
        trapezoid = std::make_shared<Trapezoid>(
            std::make_pair(0.0, 0.0),
            std::make_pair(4.0, 0.0),
            std::make_pair(3.0, 3.0),
            std::make_pair(1.0, 3.0)
        );
        
        rhomb = std::make_shared<Rhomb>(
            std::make_pair(0.0, 4.0),
            std::make_pair(3.0, 0.0),
            std::make_pair(0.0, -4.0),
            std::make_pair(-3.0, 0.0)
        );
    }
    
    std::shared_ptr<Figure> trapezoid;
    std::shared_ptr<Figure> rhomb;
};

TEST_F(PolymorphismTest, VirtualFunctions) {
    EXPECT_GT(trapezoid->get_area(), 0.0);
    EXPECT_GT(rhomb->get_area(), 0.0);
    
    auto trapezoid_center = trapezoid->get_center();
    auto rhomb_center = rhomb->get_center();
    
    EXPECT_FALSE(std::isnan(trapezoid_center.first));
    EXPECT_FALSE(std::isnan(trapezoid_center.second));
    EXPECT_FALSE(std::isnan(rhomb_center.first));
    EXPECT_FALSE(std::isnan(rhomb_center.second));
}

TEST_F(PolymorphismTest, OperatorOutput) {
    std::stringstream ss1, ss2;
    ss1 << *trapezoid;
    ss2 << *rhomb;
    
    EXPECT_FALSE(ss1.str().empty());
    EXPECT_FALSE(ss2.str().empty());
}

TEST_F(PolymorphismTest, DoubleConversion) {
    double trapezoid_area = static_cast<double>(*trapezoid);
    double rhomb_area = static_cast<double>(*rhomb);
    
    EXPECT_TRUE(double_equal(trapezoid->get_area(), trapezoid_area));
    EXPECT_TRUE(double_equal(rhomb->get_area(), rhomb_area));
}

TEST(BoundaryTest, ZeroArea) {
    Trapezoid zero_trapezoid({0,0}, {0,0}, {0,0}, {0,0});
    EXPECT_TRUE(double_equal(0.0, zero_trapezoid.get_area()));
    
    auto center = zero_trapezoid.get_center();
    EXPECT_TRUE(double_equal(0.0, center.first));
    EXPECT_TRUE(double_equal(0.0, center.second));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}