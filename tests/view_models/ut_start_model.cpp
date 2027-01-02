#include <gtest/gtest.h>

#include <QDir>
#include <QStandardPaths>
#include <QString>
#include <QStringView>
#include <expected>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

#include "fake_use_cases.hpp"
#include "start_model.hpp"

import arcaneum.application.ports;
import arcaneum.domain;

namespace arcaneum::view_models::test {

namespace {

//--- Helpers

using application::ArcanumCreateError;
using application::ArcanumLoadError;
using application::CreateArcanum;
using application::test::FakeCreateArcanum;
using application::test::FakeGetArcanum;
using application::test::FakeOpenArcanum;
using domain::TitleError;

constexpr QStringView kName{u"Zażółć gęślą jaźń"};
constexpr QStringView kFolder{u"Games/Żółw"};

constexpr auto kCaseName = [](const auto& info) { return std::string{info.param.caseName}; };

class StartModelTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "CON-02,FR-31"); }

    void start() { model_.createArcanum(kName.toString(), kFolder.toString()); }

    void createSuccessfully() {
        start();
        create_.answer({});
        open_.answer({});
    }

    [[nodiscard]] FakeCreateArcanum& create() { return create_; }
    [[nodiscard]] FakeOpenArcanum& open() { return open_; }
    [[nodiscard]] FakeGetArcanum& get() { return get_; }
    [[nodiscard]] StartModel& model() { return model_; }

private:
    FakeCreateArcanum create_;
    FakeOpenArcanum open_;
    FakeGetArcanum get_;
    StartModel model_{create_, open_, get_, "base"};
};

//--- Folder

TEST_F(StartModelTest, ProposesTheFolderOfCreateArcanumInTheBaseFolder) {
    EXPECT_EQ(model().proposeFolder(kName.toString()), QStringLiteral("base/proposed/Zażółć gęślą jaźń"));
}

TEST_F(StartModelTest, TheDefaultBaseFolderIsArcaneumInTheDocuments) {
    const QDir documents{QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)};

    EXPECT_EQ(QDir{StartModel::defaultBaseFolder()}, QDir{documents.filePath(QStringLiteral("Arcaneum"))});
}

//--- Create

TEST_F(StartModelTest, NoArcanumIsOpenAtFirst) {
    EXPECT_EQ(model().arcanumName(), QString{});
    EXPECT_EQ(model().errorMessage(), QString{});
    EXPECT_FALSE(model().busy());
}

TEST_F(StartModelTest, CreatesTheArcanumWithTheNameInTheFolder) {
    start();

    EXPECT_EQ(create().calls(),
              (std::vector<FakeCreateArcanum::Call>{{.name = "Zażółć gęślą jaźń", .folder = u8"Games/Żółw"}}));
}

TEST_F(StartModelTest, OpensTheSameFolderOnlyAfterTheCreation) {
    start();
    EXPECT_TRUE(open().folders().empty());
    create().answer({});

    EXPECT_EQ(open().folders(), (std::vector<std::filesystem::path>{u8"Games/Żółw"}));
}

TEST_F(StartModelTest, TakesTheNameFromGetArcanumAfterTheOpening) {
    get().setName("Żółw");
    start();
    create().answer({});
    EXPECT_EQ(model().arcanumName(), QString{});
    open().answer({});

    EXPECT_EQ(model().arcanumName(), QStringLiteral("Żółw"));
    EXPECT_EQ(model().errorMessage(), QString{});
}

//--- Busy

TEST_F(StartModelTest, IsBusyFromTheCallUntilTheArcanumIsOpen) {
    std::vector<bool> changes;
    QObject::connect(&model(), &StartModel::busyChanged, &model(), [&] { changes.push_back(model().busy()); });

    start();
    create().answer({});
    EXPECT_EQ(changes, std::vector{true});
    open().answer({});

    EXPECT_EQ(changes, (std::vector{true, false}));
}

TEST_F(StartModelTest, IgnoresACallWhileItIsBusy) {
    start();
    start();
    create().answer({});
    start();

    EXPECT_EQ(create().calls().size(), 1);
}

TEST_F(StartModelTest, IgnoresACallWhileAnArcanumIsOpen) {
    createSuccessfully();
    model().createArcanum(QStringLiteral("North Coast"), kFolder.toString());

    EXPECT_EQ(create().calls().size(), 1);
    EXPECT_FALSE(model().busy());
}

//--- Errors

struct CreateError {
    std::string_view caseName;
    CreateArcanum::Error error;
    std::string_view message;
};

class StartModelCreateErrorTest : public StartModelTest, public ::testing::WithParamInterface<CreateError> {};

TEST_P(StartModelCreateErrorTest, ShowsTheMessageAndOpensNothing) {
    start();
    create().answer(std::unexpected{GetParam().error});

    EXPECT_EQ(model().errorMessage().toStdString(), GetParam().message);
    EXPECT_EQ(model().arcanumName(), QString{});
    EXPECT_FALSE(model().busy());
    EXPECT_TRUE(open().folders().empty());
}

INSTANTIATE_TEST_SUITE_P(AllErrors, StartModelCreateErrorTest,
                         ::testing::Values(CreateError{"TitleEmpty", TitleError::TitleEmpty, "Type a name."},
                                           CreateError{"TitleTooLong", TitleError::TitleTooLong,
                                                       "The name is too long. The limit is 200 letters."},
                                           CreateError{"NotUtf8", TitleError::NotUtf8,
                                                       "This was not possible. Nothing changed."},
                                           CreateError{"AlreadyAnArcanum", ArcanumCreateError::AlreadyAnArcanum,
                                                       "There is already an arcanum in this folder."},
                                           CreateError{"NotWritable", ArcanumCreateError::NotWritable,
                                                       "Arcaneum cannot write in this folder. Select another one."},
                                           CreateError{"DiskFull", ArcanumCreateError::DiskFull,
                                                       "The disk is full. Free some space, or select another folder."},
                                           CreateError{"WriteFailed", ArcanumCreateError::WriteFailed,
                                                       "Arcaneum cannot write in this folder. Select another one."}),
                         kCaseName);

struct OpenError {
    std::string_view caseName;
    ArcanumLoadError error;
    QString message;
};

class StartModelOpenErrorTest : public StartModelTest, public ::testing::WithParamInterface<OpenError> {};

TEST_P(StartModelOpenErrorTest, ShowsTheMessageAndNoName) {
    start();
    create().answer({});
    open().answer(std::unexpected{GetParam().error});

    EXPECT_EQ(model().errorMessage(), GetParam().message);
    EXPECT_EQ(model().arcanumName(), QString{});
    EXPECT_FALSE(model().busy());
}

INSTANTIATE_TEST_SUITE_P(
    AllErrors, StartModelOpenErrorTest,
    ::testing::Values(
        OpenError{"FolderMissing", ArcanumLoadError::FolderMissing,
                  QStringLiteral("The arcanum is not in %1.").arg(QDir::toNativeSeparators(kFolder.toString()))},
        OpenError{"NoArcanum", ArcanumLoadError::NoArcanum,
                  QStringLiteral("The arcanum is not in %1.").arg(QDir::toNativeSeparators(kFolder.toString()))},
        OpenError{"ArcanumDamaged", ArcanumLoadError::ArcanumDamaged,
                  QStringLiteral(
                      "The file of this arcanum is damaged, so Arcaneum cannot open it. The file was not changed.")},
        OpenError{"ArcanumNewer", ArcanumLoadError::ArcanumNewer,
                  QStringLiteral("A later version of Arcaneum saved this arcanum, so this version cannot open it. "
                                 "Install the later version. The file was not changed.")},
        OpenError{"NotReadable", ArcanumLoadError::NotReadable,
                  QStringLiteral("Arcaneum cannot read in %1.").arg(QDir::toNativeSeparators(kFolder.toString()))}),
    kCaseName);

TEST_F(StartModelTest, ANewTryRemovesTheMessageAndCanSucceed) {
    model().createArcanum(QString{}, kFolder.toString());
    create().answer(std::unexpected{TitleError::TitleEmpty});
    start();
    EXPECT_EQ(model().errorMessage(), QString{});
    create().answer({});
    open().answer({});

    EXPECT_EQ(model().arcanumName(), QStringLiteral("Drowned Coast"));
}

}  // namespace

}  // namespace arcaneum::view_models::test
