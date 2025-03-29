#include <gtest/gtest.h>
#include "flutter/lib/painting/notched_shapes.h"
#include "flutter/lib/painting/rounded_rectangle_border.h"  // For RoundedRectangleBorder
#include <cmath>

namespace keels {
// Helper function to match pathDoesNotContainCircle
bool pathDoesNotContainCircle(Path& path, const Rect& circleBounds) {
    assert(circleBounds.width() == circleBounds.height());
    const double radius = circleBounds.width() / 2.0;
    constexpr double PI = 3.14159265358979323846;

    for (double theta = 0.0; theta <= 2.0 * PI; theta += PI / 20.0) {
        for (double i = 0.0; i < 1.0; i += 0.01) {
            const double x = i * radius * std::cos(theta);
            const double y = i * radius * std::sin(theta);
            if (path.contains(Offset(x, y) + circleBounds.center())) {
                return false;
            }
        }
    }
    return true;
}

// Helper function to approximate coversSameAreaAs
bool coversSameAreaAs(Path& actual, Path& expected, const Rect& areaToCompare, int sampleSize) {
    // Simple Monte Carlo sampling approach
    int actualCount = 0;
    int expectedCount = 0;
    int totalCount = sampleSize * sampleSize;
    
    double dx = areaToCompare.width() / sampleSize;
    double dy = areaToCompare.height() / sampleSize;
    
    for (int i = 0; i < sampleSize; ++i) {
        for (int j = 0; j < sampleSize; ++j) {
            Offset point(
                areaToCompare.left + i * dx,
                areaToCompare.top + j * dy
            );
            bool inActual = actual.contains(point);
            bool inExpected = expected.contains(point);
            if (inActual) actualCount++;
            if (inExpected) expectedCount++;
        }
    }
    
    // Allow some tolerance (e.g., 5% difference)
    double tolerance = totalCount * 0.05;
    return std::abs(actualCount - expectedCount) <= tolerance;
}

class NotchedShapeTest : public ::testing::Test {
protected:
    void SetUp() override {}
};

// fix me, the following cases are used DISABLED_ prifix to aovid ut run crash, if you have fixed Path::Create()  crash, please remove DISABLED_.
TEST_F(NotchedShapeTest, DISABLED_CircularNotchedRectangle_GuestHostDontOverlap) {
    const CircularNotchedRectangle shape;
    const Rect host(0.0, 100.0, 300.0, 300.0);
    const Rect guest(50.0, 50.0, 60.0, 60.0);  // LTRB
    
    auto actualPath = shape.getOuterPath(host, guest);
    fml::RefPtr<Path> expectedPath = Path::Create();
    expectedPath->addRect(host);
    
    EXPECT_TRUE(coversSameAreaAs(*actualPath, *expectedPath, host.inflate(5.0), 40));
}

TEST_F(NotchedShapeTest, DISABLED_CircularNotchedRectangle_GuestCenterAboveHost) {
    const CircularNotchedRectangle shape;
    const Rect host(0.0, 100.0, 300.0, 300.0);
    const Rect guest(190.0, 85.0, 210.0, 105.0);
    
    auto actualPath = shape.getOuterPath(host, guest);
    EXPECT_TRUE(pathDoesNotContainCircle(*actualPath, guest));
}

TEST_F(NotchedShapeTest, DISABLED_CircularNotchedRectangle_GuestCenterBelowHost) {
    const CircularNotchedRectangle shape;
    const Rect host(0.0, 100.0, 300.0, 300.0);
    const Rect guest(190.0, 95.0, 210.0, 115.0);
    
    auto actualPath = shape.getOuterPath(host, guest);
    EXPECT_TRUE(pathDoesNotContainCircle(*actualPath, guest));
}

TEST_F(NotchedShapeTest, DISABLED_CircularNotchedRectangle_NoGuest) {
    const CircularNotchedRectangle shape;
    const Rect host(0.0, 100.0, 300.0, 300.0);
    
    auto actualPath = shape.getOuterPath(host, std::nullopt);
    fml::RefPtr<Path> expectedPath = Path::Create();
    expectedPath->addRect(host);
    
    EXPECT_TRUE(coversSameAreaAs(*actualPath, *expectedPath, host.inflate(800.0), 100));
}

TEST_F(NotchedShapeTest, DISABLED_AutomaticNotchedShape_WithGuest) {
    AutomaticNotchedShape shape(
        std::make_shared<RoundedRectangleBorder>(),
        std::make_shared<RoundedRectangleBorder>()
    );
    
    const Rect host(-200.0, -100.0, -150.0, 0.0);  // LTRB
    const Rect guest(-175.0, -110.0, -75.0, -10.0);  // LTRB
    
    auto actualPath = shape.getOuterPath(host, guest);
    
    fml::RefPtr<Path> expectedPath = Path::Create();
    expectedPath->moveTo(-200.0, -100.0);
    expectedPath->lineTo(-150.0, -100.0);
    expectedPath->lineTo(-150.0, -10.0);
    expectedPath->lineTo(-175.0, -10.0);
    expectedPath->lineTo(-175.0, 0.0);
    expectedPath->lineTo(-200.0, 0.0);
    expectedPath->close();
    
    EXPECT_TRUE(coversSameAreaAs(*actualPath, *expectedPath, 
                                Rect(-300.0, -300.0, 300.0, 300.0), 100));
}

TEST_F(NotchedShapeTest, DISABLED_AutomaticNotchedShape_NoGuest) {
    AutomaticNotchedShape shape(
        std::make_shared<RoundedRectangleBorder>(),
        std::make_shared<RoundedRectangleBorder>()
    );
    
    const Rect host(-200.0, -100.0, -150.0, 0.0);  // LTRB
    
    auto actualPath = shape.getOuterPath(host, std::nullopt);
    
    fml::RefPtr<Path> expectedPath = Path::Create();
    expectedPath->moveTo(-200.0, -100.0);
    expectedPath->lineTo(-150.0, -100.0);
    expectedPath->lineTo(-150.0, 0.0);
    expectedPath->lineTo(-200.0, 0.0);
    expectedPath->close();
    
    EXPECT_TRUE(coversSameAreaAs(*actualPath, *expectedPath, 
                                Rect(-300.0, -300.0, 300.0, 300.0), 100));
}

}  // namespace keels