#include <gtest/gtest.h>

#include <QColor>
#include <QEventLoop>
#include <QGuiApplication>
#include <QImage>
#include <QLineF>
#include <QPointF>
#include <QQuickWindow>
#include <QRect>
#include <QRectF>
#include <QSize>
#include <QString>
#include <QTimer>
#include <QTransform>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "sky_item.hpp"

namespace arcaneum::renderer::test {

namespace {

//--- Helpers

using domain::ShardKind;

constexpr QSize kSize{480, 270};
constexpr QPointF kMiddle{240.0, 135.0};
constexpr double kHeight = 215.0;
constexpr QColor kBlue{0x2c, 0x62, 0xc8};
constexpr QColor kRed{0xb8, 0x30, 0x48};

Crystal crystalInTheMiddle(ShardKind kind, double light) {
    return {.middle = kMiddle, .height = kHeight, .kind = kind, .variation = 0.5, .colour = kBlue, .light = light};
}

struct Light {
    double red = 0.0;
    double green = 0.0;
    double blue = 0.0;
};

// Each crystal is glass at this place, also when it turns.
Light besideTheStar(const QImage& image, const Crystal& crystal) {
    QRectF area{0.0, 0.0, crystal.height * 0.06, crystal.height * 0.10};
    area.moveCenter(crystal.middle + QPointF{crystal.height * 0.08, 0.0});
    const auto pixels = area.toRect();

    Light light;
    for (int y = pixels.top(); y <= pixels.bottom(); ++y) {
        for (int x = pixels.left(); x <= pixels.right(); ++x) {
            const auto colour = image.pixelColor(x, y);
            light.red += colour.red();
            light.green += colour.green();
            light.blue += colour.blue();
        }
    }
    const auto count = static_cast<double>(pixels.width()) * pixels.height();
    return {.red = light.red / count, .green = light.green / count, .blue = light.blue / count};
}

// As a part of the expected light.
double largestDifference(const Light& light, const Light& expected) {
    return std::max({
        std::abs(light.red - expected.red) / expected.red,
        std::abs(light.green - expected.green) / expected.green,
        std::abs(light.blue - expected.blue) / expected.blue,
    });
}

// The largest distance, if more than one pixel is the brightest.
double fromTheBrightestPixelsTo(QPointF place, const QImage& image) {
    int brightest = 0;
    double distance = 0.0;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const auto colour = image.pixelColor(x, y);
            const auto light = colour.red() + colour.green() + colour.blue();
            const auto toPlace = QLineF{place, QPointF{x + 0.5, y + 0.5}}.length();
            if (light > brightest) {
                brightest = light;
                distance = toPlace;
            } else if (light == brightest) {
                distance = std::max(distance, toPlace);
            }
        }
    }
    return distance;
}

QColor middle(const QImage& image) {
    return image.pixelColor(image.rect().center());
}

QColor corner(const QImage& image) {
    return image.pixelColor(image.rect().topLeft());
}

bool isOnlySky(const QImage& image, int row) {
    for (int x = 0; x < image.width(); ++x) {
        if (image.pixelColor(x, row) != corner(image)) {
            return false;
        }
    }
    return true;
}

int rowsWithCrystal(const QImage& image) {
    int rows = 0;
    for (int y = 0; y < image.height(); ++y) {
        rows += isOnlySky(image, y) ? 0 : 1;
    }
    return rows;
}

int columnsWithCrystal(const QImage& image) {
    return rowsWithCrystal(image.transformed(QTransform{}.rotate(90.0)));
}

double brightness(const QColor& colour) {
    return (colour.red() + colour.green() + colour.blue()) / 3.0;
}

double brightnessOfTheGlass(const QImage& image) {
    double sum = 0.0;
    int pixels = 0;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            if (const auto colour = image.pixelColor(x, y); colour != corner(image)) {
                sum += brightness(colour);
                ++pixels;
            }
        }
    }
    return sum / pixels;
}

// Without this, a failed check in Qt opens a dialog on Windows, and the test waits for a click.
void endWithoutDialog(QtMsgType type, const QMessageLogContext& /*context*/, const QString& message) {
    std::cerr << message.toStdString() << '\n';
    if (type == QtFatalMsg) {
        std::abort();
    }
}

int pixelsWithAStrongOtherColour(const QImage& image) {
    constexpr int kStrong = 40;
    int pixels = 0;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const auto colour = image.pixelColor(x, y);
            pixels += std::max(colour.red(), colour.green()) > colour.blue() + kStrong ? 1 : 0;
        }
    }
    return pixels;
}

int clearlyDifferentPixels(const QImage& one, const QImage& other) {
    constexpr int kClear = 24;
    int pixels = 0;
    for (int y = 0; y < one.height(); ++y) {
        for (int x = 0; x < one.width(); ++x) {
            const auto a = one.pixelColor(x, y);
            const auto b = other.pixelColor(x, y);
            const auto difference =
                std::max({std::abs(a.red() - b.red()), std::abs(a.green() - b.green()), std::abs(a.blue() - b.blue())});
            pixels += difference > kClear ? 1 : 0;
        }
    }
    return pixels;
}

class SkyItemTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        qInstallMessageHandler(endWithoutDialog);
        static int argumentCount = 1;
        static std::array<char, 6> program{"tests"};
        static std::array<char*, 2> arguments{program.data(), nullptr};
        app = std::make_unique<QGuiApplication>(argumentCount, arguments.data());
    }

    static void TearDownTestSuite() { app.reset(); }

    void SetUp() override {
        RecordProperty("requirements", "CON-01,FR-11,FR-20,QR-07,UD-99,UD-100");
        window_.setFlags(Qt::ToolTip);
        setSize(kSize);
        window_.create();
        sky_.setMotion(false);
    }

    [[nodiscard]] QQuickWindow& window() { return window_; }
    [[nodiscard]] SkyItem& sky() { return sky_; }
    [[nodiscard]] QImage picture() { return window_.grabWindow(); }

    void setSize(QSize size) {
        window_.resize(size);
        sky_.setSize(size);
    }

    // What the window does before each picture that it draws.
    void prepareNextPicture() { Q_EMIT window_.afterAnimating(); }

private:
    static inline std::unique_ptr<QGuiApplication> app;

    QQuickWindow window_;
    SkyItem sky_{window_.contentItem()};
};

//--- Picture

TEST_F(SkyItemTest, ACrystalIsInTheMiddleOfTheSky) {
    const auto image = picture();

    ASSERT_FALSE(image.isNull());
    EXPECT_NE(middle(image), corner(image));
    EXPECT_EQ(image.pixelColor(image.rect().topRight()), corner(image));
    EXPECT_EQ(image.pixelColor(image.rect().bottomLeft()), corner(image));
    EXPECT_EQ(image.pixelColor(image.rect().bottomRight()), corner(image));
}

TEST_F(SkyItemTest, TheSkyIsDark) {
    EXPECT_LT(corner(picture()).lightnessF(), 0.15F);
}

TEST_F(SkyItemTest, TheCrystalIs860PixelsHighInAHeightOf1080) {
    const auto image = picture();

    ASSERT_FALSE(image.isNull());
    EXPECT_NEAR(rowsWithCrystal(image) / static_cast<double>(image.height()), 860.0 / 1080.0, 0.02);
}

TEST_F(SkyItemTest, AnotherColourGivesAnotherColourBesideTheStar) {
    auto crystal = crystalInTheMiddle(ShardKind::Shard, 1.0);
    sky().setCrystals({crystal});
    const auto blue = besideTheStar(picture(), crystal);
    crystal.colour = kRed;
    sky().setCrystals({crystal});
    const auto red = besideTheStar(picture(), crystal);

    EXPECT_GT(blue.blue, blue.red + 40.0);
    EXPECT_GT(red.red, red.blue + 40.0);
}

TEST_F(SkyItemTest, ABlueCrystalHasNoStripesInOtherColours) {
    setSize(kSize * 3);
    for (const double time : {7.9, 47.0}) {
        sky().setTime(time);

        EXPECT_EQ(pixelsWithAStrongOtherColour(picture()), 0) << "at the time " << time;
    }
}

// A picture with smooth edges looks the same as a larger one that is made smaller.
TEST_F(SkyItemTest, OnlyTheDoubleResolutionGivesSmoothEdges) {
    sky().setTime(7.9);
    const auto atDouble = picture();
    sky().setResolution(1.0);
    const auto atOne = picture();
    sky().setResolution(2.0);
    setSize(kSize * 2);
    const auto larger = picture();

    ASSERT_EQ(larger.size(), atDouble.size() * 2);
    const auto smooth = larger.scaled(atDouble.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    EXPECT_LT(clearlyDifferentPixels(atDouble, smooth), clearlyDifferentPixels(atOne, smooth) / 4);
}

//--- The list of crystals

TEST_F(SkyItemTest, EachCrystalIsAtItsPlaceAndHasItsColour) {
    auto blue = crystalInTheMiddle(ShardKind::Shard, 1.0);
    blue.middle = {120.0, 80.0};
    blue.height = 140.0;
    auto red = crystalInTheMiddle(ShardKind::Clue, 0.0);
    red.middle = {360.0, 190.0};
    red.height = 140.0;
    red.colour = kRed;
    sky().setCrystals({blue, red});
    const auto image = picture();

    const auto atBlue = besideTheStar(image, blue);
    const auto atRed = besideTheStar(image, red);
    EXPECT_GT(atBlue.blue, atBlue.red + 40.0);
    EXPECT_GT(atRed.red, atRed.blue + 20.0);
    EXPECT_EQ(middle(image), corner(image));
    EXPECT_EQ(image.pixelColor(120, 190), corner(image));
    EXPECT_EQ(image.pixelColor(360, 80), corner(image));
}

TEST_F(SkyItemTest, ALaterCrystalIsInFrontOfAnEarlierOne) {
    const auto back = crystalInTheMiddle(ShardKind::Container, 1.0);
    auto front = crystalInTheMiddle(ShardKind::Container, 1.0);
    front.colour = kRed;
    sky().setCrystals({front});
    const auto onlyTheFront = picture();
    sky().setCrystals({back, front});

    EXPECT_EQ(picture(), onlyTheFront);
}

TEST_F(SkyItemTest, TheListCanBecomeLongerAndEmpty) {
    const auto crystal = crystalInTheMiddle(ShardKind::Shard, 1.0);
    sky().setCrystals({crystal});
    const auto one = picture();
    std::vector<Crystal> many(9, crystal);
    for (std::size_t i = 0; i + 1 < many.size(); ++i) {
        many[i].middle.setX(50.0 * static_cast<double>(i));
        many[i].height = 40.0;
    }
    sky().setCrystals(many);
    const auto nine = picture();
    sky().setCrystals({});
    const auto none = picture();

    EXPECT_NE(nine, one);
    EXPECT_EQ(middle(nine), middle(one));
    EXPECT_EQ(rowsWithCrystal(none), 0);
}

TEST_F(SkyItemTest, AContainerIsWiderThanAShard) {
    sky().setCrystals({crystalInTheMiddle(ShardKind::Shard, 0.0)});
    const auto shard = columnsWithCrystal(picture());
    sky().setCrystals({crystalInTheMiddle(ShardKind::Container, 0.0)});
    const auto container = columnsWithCrystal(picture());

    EXPECT_GT(container, shard * 3 / 2);
}

//--- Resolution

TEST_F(SkyItemTest, CalculatesTwoPixelsInEachDirectionAtFirst) {
    std::ignore = picture();

    EXPECT_EQ(sky().effectiveColorBufferSize(), kSize * window().effectiveDevicePixelRatio() * 2.0);
}

TEST_F(SkyItemTest, EachResolutionGivesTheSameSizeAndTheSameColours) {
    const auto crystal = crystalInTheMiddle(ShardKind::Container, 1.0);
    sky().setCrystals({crystal});
    const auto full = picture();
    const auto expected = besideTheStar(full, crystal);
    for (const double resolution : {1.0, 0.6}) {
        sky().setResolution(resolution);
        const auto image = picture();

        EXPECT_EQ(sky().effectiveColorBufferSize(), (kSize * window().effectiveDevicePixelRatio() * resolution));
        EXPECT_EQ(image.size(), full.size());
        EXPECT_LE(largestDifference(besideTheStar(image, crystal), expected), 0.1) << "at " << resolution;
    }
}

//--- Motion

TEST_F(SkyItemTest, TheCrystalTurnsWithTheTime) {
    const auto before = picture();
    sky().setTime(10.0);

    EXPECT_NE(picture(), before);
}

TEST_F(SkyItemTest, WithTheMotionOffTwoPicturesAreEqual) {
    sky().setTime(3.0);
    const auto first = picture();
    prepareNextPicture();
    const auto second = picture();

    ASSERT_FALSE(first.isNull());
    EXPECT_EQ(first, second);
}

TEST_F(SkyItemTest, TheTimeGoesOnWithEachPictureOnlyWhileTheMotionIsOn) {
    sky().setMotion(true);
    prepareNextPicture();
    const auto withMotion = sky().time();
    sky().setMotion(false);
    prepareNextPicture();

    EXPECT_GT(withMotion, 0.0);
    EXPECT_EQ(sky().time(), withMotion);
}

TEST_F(SkyItemTest, TheTimeStandsStillWhileTheItemIsNotVisible) {
    sky().setMotion(true);
    sky().setVisible(false);
    prepareNextPicture();

    EXPECT_EQ(sky().time(), 0.0);
}

TEST_F(SkyItemTest, TheCrystalDoesNotJumpAfterABreak) {
    sky().setMotion(true);
    prepareNextPicture();

    EXPECT_LE(sky().time(), 0.05);
}

TEST_F(SkyItemTest, AsksForTheNextPictureWhileTheMotionIsOn) {
    constexpr int kPictures = 5;
    int pictures = 0;
    QEventLoop loop;
    QObject::connect(&sky(), &SkyItem::timeChanged, &loop, [&] {
        if (++pictures == kPictures) {
            loop.quit();
        }
    });
    QTimer::singleShot(std::chrono::seconds{10}, &loop, &QEventLoop::quit);

    sky().setMotion(true);
    window().show();
    loop.exec();

    EXPECT_EQ(pictures, kPictures);
}

//--- The four gems

struct Gem {
    std::string name;
    ShardKind kind;
};

class GemTest : public SkyItemTest, public ::testing::WithParamInterface<Gem> {
protected:
    [[nodiscard]] QImage pictureWithLight(double light) {
        sky().setCrystals({crystalInTheMiddle(GetParam().kind, light)});
        return picture();
    }
};

TEST_P(GemTest, TheBrightestPlaceOfAFoundGemIsItsMiddle) {
    sky().setCrystals({crystalInTheMiddle(GetParam().kind, 1.0)});
    for (int i = 0; i < 8; ++i) {
        const auto time = 10.0 * i;
        sky().setTime(time);

        EXPECT_LE(fromTheBrightestPixelsTo(kMiddle, picture()), 0.03 * kHeight) << "at the time " << time;
    }
}

TEST_P(GemTest, AGemThatIsNotFoundHasNoWhiteStar) {
    const auto colour = middle(pictureWithLight(0.0));

    EXPECT_LT(std::min({colour.red(), colour.green(), colour.blue()}), 128);
}

TEST_P(GemTest, TheLightGoesFromNotFoundToFound) {
    const auto notFound = pictureWithLight(0.0);
    const auto between = pictureWithLight(0.5);
    const auto found = pictureWithLight(1.0);

    EXPECT_GT(brightnessOfTheGlass(notFound), brightness(corner(notFound)));
    EXPECT_GT(brightnessOfTheGlass(between), brightnessOfTheGlass(notFound));
    EXPECT_GT(brightnessOfTheGlass(found), brightnessOfTheGlass(between));
}

INSTANTIATE_TEST_SUITE_P(EachKind, GemTest,
                         ::testing::Values(Gem{"Shard", ShardKind::Shard}, Gem{"Clue", ShardKind::Clue},
                                           Gem{"Revelation", ShardKind::Revelation},
                                           Gem{"Container", ShardKind::Container}),
                         [](const auto& info) { return info.param.name; });

}  // namespace

}  // namespace arcaneum::renderer::test
