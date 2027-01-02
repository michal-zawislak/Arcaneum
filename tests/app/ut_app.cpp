#include <gtest/gtest.h>

#include <QByteArray>
#include <QCoreApplication>
#include <QFile>
#include <QFocusEvent>
#include <QGuiApplication>
#include <QSignalSpy>
#include <QString>
#include <QTemporaryDir>
#include <QTest>
#include <QVariant>
#include <QWindow>
#include <array>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>

#include "app.hpp"
#include "start_model.hpp"

namespace arcaneum::test {

namespace {

//--- Helpers

using view_models::StartModel;

constexpr std::chrono::seconds kTimeLimit{30};

// Without this, a failed check in Qt opens a dialog on Windows, and the test waits for a click.
void endWithoutDialog(QtMsgType type, const QMessageLogContext& /*context*/, const QString& message) {
    std::cerr << message.toStdString() << '\n';
    if (type == QtFatalMsg) {
        std::abort();
    }
}

QByteArray bytesOf(const QString& path) {
    QFile file{path};
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray{};
}

QByteArray exampleFile() {
    return bytesOf(QStringLiteral(ARCANEUM_EXAMPLES "/arcanum-v1-name-only.json"));
}

class AppTest : public ::testing::Test {
protected:
    static void SetUpTestSuite() {
        qInstallMessageHandler(endWithoutDialog);
        static int argumentCount = 1;
        static std::array<char, 6> program{"tests"};
        static std::array<char*, 2> arguments{program.data(), nullptr};
        qtApplication = std::make_unique<QGuiApplication>(argumentCount, arguments.data());
    }

    static void TearDownTestSuite() { qtApplication.reset(); }

    void SetUp() override {
        RecordProperty("requirements", "CON-01,CON-02,CON-04");
        ASSERT_TRUE(folder_.isValid());
        ASSERT_FALSE(exampleFile().isEmpty());
        app_.emplace(folder_.path().toStdU16String());

        // The window is never on the screen, so the system does not give it the focus.
        QFocusEvent focus{QEvent::FocusIn};
        QCoreApplication::sendEvent(&window(), &focus);
    }

    void endApp() { app_.reset(); }

    [[nodiscard]] static QWindow& window() { return *QGuiApplication::topLevelWindows().constFirst(); }
    [[nodiscard]] static StartModel& model() { return *window().property("startModel").value<StartModel*>(); }

    static void typeNameAndPressEnter() {
        for (const auto letter : QStringLiteral("Drowned Coast")) {
            QTest::sendKeyEvent(QTest::Click, &window(), Qt::Key_unknown, letter, Qt::NoModifier);
        }
        QTest::keyClick(&window(), Qt::Key_Return);
    }

    [[nodiscard]] QByteArray writtenFile() const {
        return bytesOf(folder_.filePath(QStringLiteral("Drowned Coast/arcanum.json")));
    }

private:
    static inline std::unique_ptr<QGuiApplication> qtApplication;

    QTemporaryDir folder_;
    std::optional<App> app_;
};

//--- From the window to the disk

TEST_F(AppTest, EnterWritesTheArcanumAndOpensIt) {
    QSignalSpy opened{&model(), &StartModel::arcanumNameChanged};
    typeNameAndPressEnter();

    ASSERT_TRUE(opened.wait(kTimeLimit));
    EXPECT_EQ(model().arcanumName(), QStringLiteral("Drowned Coast"));
    EXPECT_EQ(writtenFile(), exampleFile());
}

//--- The end

TEST_F(AppTest, EndsAfterTheRunningWorkIsReady) {
    const QSignalSpy opened{&model(), &StartModel::arcanumNameChanged};
    typeNameAndPressEnter();
    endApp();
    QCoreApplication::processEvents();

    EXPECT_EQ(opened.count(), 1);
    EXPECT_EQ(writtenFile(), exampleFile());
    EXPECT_TRUE(QGuiApplication::topLevelWindows().isEmpty());
}

}  // namespace

}  // namespace arcaneum::test
