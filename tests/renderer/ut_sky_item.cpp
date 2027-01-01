#include <gtest/gtest.h>

#include <QColor>
#include <QEventLoop>
#include <QGuiApplication>
#include <QImage>
#include <QQuickWindow>
#include <QSize>
#include <QString>
#include <QTimer>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <memory>

#include "sky_item.hpp"

namespace arcaneum::renderer::test {

namespace {

//--- Helpers

constexpr QSize kSize{480, 270};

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
        RecordProperty("requirements", "CON-01,QR-07");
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

TEST_F(SkyItemTest, AnotherColourGivesAnotherColourInTheMiddle) {
    sky().setCrystalColour(QColor{0x2c, 0x62, 0xc8});
    const auto blue = middle(picture());
    sky().setCrystalColour(QColor{0xb8, 0x30, 0x48});
    const auto red = middle(picture());

    EXPECT_GT(blue.blue(), blue.red());
    EXPECT_GT(red.red(), red.blue());
}

TEST_F(SkyItemTest, ABlueCrystalHasNoStripesInOtherColours) {
    setSize(kSize * 3);
    sky().setCrystalColour(QColor{0x2c, 0x62, 0xc8});
    for (const double time : {7.9, 47.0}) {
        sky().setTime(time);

        EXPECT_EQ(pixelsWithAStrongOtherColour(picture()), 0) << "at the time " << time;
    }
}

// A picture with smooth edges looks the same as a larger one that is made smaller.
TEST_F(SkyItemTest, TheEdgesAreSmooth) {
    sky().setTime(7.9);
    const auto image = picture();
    setSize(kSize * 2);
    const auto larger = picture();

    ASSERT_EQ(larger.size(), image.size() * 2);
    EXPECT_LT(
        clearlyDifferentPixels(image, larger.scaled(image.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation)),
        60);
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

}  // namespace

}  // namespace arcaneum::renderer::test
