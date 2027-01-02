#include <gtest/gtest.h>

#include <QFocusEvent>
#include <QGuiApplication>
#include <QPointF>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRectF>
#include <QSize>
#include <QString>
#include <QStringList>
#include <QStringView>
#include <QTest>
#include <QVariant>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <expected>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

#include "fake_use_cases.hpp"
#include "sky_item.hpp"
#include "start_model.hpp"

import arcaneum.application.ports;
import arcaneum.domain;

namespace arcaneum::window::test {

namespace {

//--- Helpers

using application::ArcanumCreateError;
using application::test::FakeCreateArcanum;
using application::test::FakeGetArcanum;
using application::test::FakeOpenArcanum;
using domain::TitleError;

constexpr QStringView kButton{u"Create arcanum"};

// Without this, a failed check in Qt opens a dialog on Windows, and the test waits for a click.
void endWithoutDialog(QtMsgType type, const QMessageLogContext& /*context*/, const QString& message) {
    std::cerr << message.toStdString() << '\n';
    if (type == QtFatalMsg) {
        std::abort();
    }
}

QString textOf(const QQuickItem& item) {
    return item.property("text").toString();
}

QRectF placeOf(const QQuickItem& item) {
    return item.mapRectToScene(item.boundingRect());
}

class MainWindowTest : public ::testing::Test {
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
        RecordProperty("requirements", "CON-02,FR-31");
        engine_.setInitialProperties({
            {QStringLiteral("startModel"), QVariant::fromValue(&model_)},
            {QStringLiteral("visible"), false},
        });
        engine_.loadFromModule("Arcaneum.Window", "MainWindow");
        ASSERT_EQ(engine_.rootObjects().size(), 1);

        // The window is never on the screen, so the system gives it neither its size nor the focus.
        window().contentItem()->setSize(window().size());
        QFocusEvent focus{QEvent::FocusIn};
        QCoreApplication::sendEvent(&window(), &focus);
    }

    [[nodiscard]] FakeCreateArcanum& create() { return create_; }
    [[nodiscard]] FakeOpenArcanum& open() { return open_; }
    [[nodiscard]] FakeGetArcanum& get() { return get_; }
    [[nodiscard]] QQuickWindow& window() { return dynamic_cast<QQuickWindow&>(*engine_.rootObjects().constFirst()); }

    [[nodiscard]] std::vector<QQuickItem*> visibleItems() {
        std::vector<QQuickItem*> items{window().contentItem()};
        for (std::size_t i = 0; i < items.size(); ++i) {
            for (auto* child : items[i]->childItems()) {
                if (child->isVisible()) {
                    items.push_back(child);
                }
            }
        }
        return items;
    }

    [[nodiscard]] QStringList visibleTexts() {
        QStringList texts;
        for (const auto* item : visibleItems()) {
            if (const auto text = textOf(*item); !text.isEmpty()) {
                texts.push_back(text);
            }
        }
        return texts;
    }

    [[nodiscard]] QQuickItem& itemWithText(QStringView text) {
        for (auto* item : visibleItems()) {
            if (textOf(*item) == text) {
                return *item;
            }
        }
        throw std::logic_error{"No visible item has the text " + text.toString().toStdString()};
    }

    [[nodiscard]] QQuickItem& sky() {
        for (auto* item : visibleItems()) {
            if (qobject_cast<renderer::SkyItem*>(item) != nullptr) {
                return *item;
            }
        }
        throw std::logic_error{"No sky is visible"};
    }

    void type(const QString& text) {
        for (const auto letter : text) {
            QTest::sendKeyEvent(QTest::Click, &window(), Qt::Key_unknown, letter, Qt::NoModifier);
        }
    }

    void pressEnter() { QTest::keyClick(&window(), Qt::Key_Return); }

    void click(const QQuickItem& item) {
        QTest::mouseClick(&window(), Qt::LeftButton, Qt::NoModifier, placeOf(item).center().toPoint());
    }

private:
    static inline std::unique_ptr<QGuiApplication> app;

    FakeCreateArcanum create_;
    FakeOpenArcanum open_;
    FakeGetArcanum get_;
    view_models::StartModel model_{create_, open_, get_, "base"};
    QQmlApplicationEngine engine_;
};

using Calls = std::vector<FakeCreateArcanum::Call>;

//--- At the start

TEST_F(MainWindowTest, ShowsTheSkyAndTheButton) {
    EXPECT_EQ(window().size(), QSize(1280, 800));
    EXPECT_GT(sky().height(), 600.0);
    EXPECT_TRUE(visibleTexts().contains(kButton));
}

//--- Create an arcanum

TEST_F(MainWindowTest, EnterInTheFieldCreatesTheArcanumOneTimeInTheProposedFolder) {
    type(QStringLiteral("Żółw"));
    pressEnter();
    pressEnter();

    EXPECT_EQ(create().calls(), (Calls{{.name = "Żółw", .folder = u8"base/proposed/Żółw"}}));
}

TEST_F(MainWindowTest, TheButtonCreatesTheArcanum) {
    type(QStringLiteral("Drowned Coast"));
    click(itemWithText(kButton));

    EXPECT_EQ(create().calls(), (Calls{{.name = "Drowned Coast", .folder = "base/proposed/Drowned Coast"}}));
}

TEST_F(MainWindowTest, ShowsTheNameFromGetArcanumBelowTheCrystal) {
    get().setName("Drowned Coast");
    type(QStringLiteral("  Drowned   Coast "));
    pressEnter();
    create().answer({});
    open().answer({});

    const auto& name = itemWithText(u"Drowned Coast");
    EXPECT_GE(placeOf(name).top(), placeOf(sky()).bottom());
    EXPECT_LE(placeOf(name).bottom(), window().height());
}

TEST_F(MainWindowTest, WithAnOpenArcanumOnlyItsNameIsThere) {
    type(QStringLiteral("Drowned Coast"));
    pressEnter();
    create().answer({});
    open().answer({});

    EXPECT_EQ(visibleTexts(), QStringList{QStringLiteral("Drowned Coast")});
}

TEST_F(MainWindowTest, ShowsANameWithMarkupAsItIs) {
    get().setName("<b>Coast</b>");
    type(QStringLiteral("x"));
    pressEnter();
    create().answer({});
    open().answer({});

    EXPECT_EQ(itemWithText(u"<b>Coast</b>").property("textFormat").toInt(), Qt::PlainText);
}

//--- Errors

TEST_F(MainWindowTest, ShowsAnErrorAndKeepsTheNameInTheField) {
    type(QStringLiteral("Drowned Coast"));
    pressEnter();
    create().answer(std::unexpected{ArcanumCreateError::AlreadyAnArcanum});

    const auto texts = visibleTexts();
    EXPECT_TRUE(texts.contains(QStringLiteral("There is already an arcanum in this folder.")));
    EXPECT_TRUE(texts.contains(QStringLiteral("Drowned Coast")));
}

TEST_F(MainWindowTest, AfterAnErrorTheGameMasterCanTypeAtOnce) {
    pressEnter();
    create().answer(std::unexpected{TitleError::TitleEmpty});
    type(QStringLiteral("North Coast"));
    pressEnter();

    ASSERT_EQ(create().calls().size(), 2);
    EXPECT_EQ(create().calls().back().name, "North Coast");
    EXPECT_FALSE(visibleTexts().contains(QStringLiteral("Type a name.")));
}

}  // namespace

}  // namespace arcaneum::window::test
