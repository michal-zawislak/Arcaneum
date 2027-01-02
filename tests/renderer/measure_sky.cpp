#include <QColor>
#include <QEventLoop>
#include <QGuiApplication>
#include <QQuickWindow>
#include <QSize>
#include <QString>
#include <QSurfaceFormat>
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <print>
#include <ranges>
#include <string_view>
#include <vector>

#include "sky_item.hpp"

namespace arcaneum::renderer {

namespace {

using Seconds = std::chrono::duration<double>;
using Milliseconds = std::chrono::duration<double, std::milli>;

constexpr QSize kWindow{1920, 1080};
constexpr QColor kBlue{0x2c, 0x62, 0xc8};

struct Picture {
    std::string_view name;
    std::vector<Crystal> crystals;
};

struct Speed {
    double picturesPerSecond;
    Milliseconds longestPicture;
};

std::vector<Crystal> fiftyCrystals() {
    using enum domain::ShardKind;
    constexpr std::array kKinds{Shard, Clue, Revelation, Container};
    constexpr int kColumns = 10;
    constexpr int kRows = 5;
    constexpr double kCellWidth = kWindow.width() / static_cast<double>(kColumns);
    constexpr double kCellHeight = kWindow.height() / static_cast<double>(kRows);
    constexpr double kGoldenRatio = 0.618;

    std::vector<Crystal> crystals;
    for (const auto [row, column] :
         std::views::cartesian_product(std::views::iota(0, kRows), std::views::iota(0, kColumns))) {
        const auto number = crystals.size();
        const bool found = number / kKinds.size() % 2 == 1;
        crystals.push_back({
            .middle = {(column + 0.5) * kCellWidth, (row + 0.5) * kCellHeight},
            .height = 200.0,
            .kind = kKinds.at(number % kKinds.size()),
            .variation = std::fmod(static_cast<double>(number) * kGoldenRatio, 1.0),
            .colour = kBlue,
            .light = found ? 1.0 : 0.0,
        });
    }
    return crystals;
}

Crystal containerAsWideAsTheWindow() {
    constexpr double kHeightForEachWidth = 272.0 / 198.0;
    return {
        .middle = {kWindow.width() / 2.0, kWindow.height() / 2.0},
        .height = kWindow.width() * kHeightForEachWidth,
        .kind = domain::ShardKind::Container,
        .variation = 0.5,
        .colour = kBlue,
        .light = 1.0,
    };
}

Speed measure(const QQuickWindow& window, Seconds duration) {
    using Clock = std::chrono::steady_clock;

    // At first, the graphics device prepares the new picture and leaves its power saving mode.
    const auto ready = Clock::now() + std::min(duration, Seconds{1.0});

    std::vector<Clock::time_point> starts;
    QEventLoop loop;
    QObject::connect(&window, &QQuickWindow::afterAnimating, &loop, [&] {
        const auto now = Clock::now();
        if (now >= ready) {
            starts.push_back(now);
        }
        if (starts.size() > 1 && now - starts.front() >= duration) {
            loop.quit();
        }
    });
    loop.exec();

    const auto times =
        starts | std::views::pairwise_transform([](const auto& start, const auto& next) { return next - start; });
    return {
        .picturesPerSecond = static_cast<double>(times.size()) / Seconds{starts.back() - starts.front()}.count(),
        .longestPicture = std::ranges::max(times),
    };
}

void measureAll(Seconds duration) {
    QQuickWindow window;
    window.setFlags(Qt::FramelessWindowHint);
    window.setGeometry({{0, 0}, kWindow});
    SkyItem sky{window.contentItem()};
    sky.setSize(kWindow);
    window.show();

    const std::array pictures{
        Picture{.name = "50 crystals", .crystals = fiftyCrystals()},
        Picture{.name = "One container as wide as the window", .crystals = {containerAsWideAsTheWindow()}},
    };
    for (const auto& [name, crystals] : pictures) {
        sky.setCrystals(crystals);
        for (const double resolution : {2.0, 1.0, 0.6}) {
            sky.setResolution(resolution);
            const auto speed = measure(window, duration);
            std::println("{} at the resolution {}: {:.0f} pictures per second ({:.2f} ms), the longest one {:.1f} ms",
                         name, resolution, speed.picturesPerSecond, 1000.0 / speed.picturesPerSecond,
                         speed.longestPicture.count());
        }
    }
}

// The renderer reports the graphics device. Without a console, Qt would show this only in a debugger.
void print(QtMsgType /*type*/, const QMessageLogContext& /*context*/, const QString& message) {
    std::println("{}", message.toStdString());
}

// Otherwise, Qt waits for the screen, and for 5 ms before each picture.
void doNotWaitBetweenPictures() {
    auto format = QSurfaceFormat::defaultFormat();
    format.setSwapInterval(0);
    QSurfaceFormat::setDefaultFormat(format);
    qputenv("QT_QPA_UPDATE_IDLE_TIME", "0");
}

// Otherwise, the window is larger on a screen with scaling.
void countInPixelsOfTheScreen() {
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
}

}  // namespace

}  // namespace arcaneum::renderer

int main(int argc, char* argv[]) try {
    qInstallMessageHandler(arcaneum::renderer::print);
    arcaneum::renderer::doNotWaitBetweenPictures();
    arcaneum::renderer::countInPixelsOfTheScreen();
    const QGuiApplication app{argc, argv};

    bool isNumber = false;
    const auto seconds = QGuiApplication::arguments().value(1, QStringLiteral("30")).toDouble(&isNumber);
    if (!isNumber) {
        std::println(stderr, "The argument is the number of seconds for each measurement.");
        return EXIT_FAILURE;
    }
    arcaneum::renderer::measureAll(arcaneum::renderer::Seconds{seconds});
    return EXIT_SUCCESS;
} catch (const std::exception& error) {
    std::fputs(error.what(), stderr);
    return EXIT_FAILURE;
}
