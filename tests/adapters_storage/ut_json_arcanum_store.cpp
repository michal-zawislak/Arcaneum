#include <gtest/gtest.h>

#include "arcanum_store_contract.hpp"
#include "temporary_folder.hpp"

import std;
import arcaneum.adapters.storage;
import arcaneum.application.ports;
import arcaneum.domain;

namespace arcaneum::adapters::test {

namespace {

using application::ArcanumCreateError;
using application::ArcanumLoadError;
using arcaneum::test::bytesOf;
using arcaneum::test::entriesIn;
using arcaneum::test::TemporaryFolder;
using arcaneum::test::writeBytes;

//--- Helpers

std::filesystem::path exampleFile() {
    return u8"" ARCANEUM_EXAMPLES "/arcanum-v1-name-only.json";
}

domain::Arcanum arcanumNamed(std::string_view name) {
    return domain::Arcanum{domain::Title::from(name).value()};
}

// icacls denies to add files and folders, because the read-only attribute of a folder does not do this.
void forbidNewEntriesIn(const std::filesystem::path& folder) {
#ifdef _WIN32
    const auto command = std::format(R"(icacls "{}" /deny *S-1-1-0:(WD,AD) > nul)", folder.string());
    ASSERT_EQ(std::system(command.c_str()), 0);
#else
    std::filesystem::permissions(folder, std::filesystem::perms::owner_write, std::filesystem::perm_options::remove);
#endif
}

class JsonArcanumStoreSetup {
public:
    [[nodiscard]] application::ArcanumStore& store() { return store_; }
    [[nodiscard]] std::filesystem::path emptyFolder() const { return folder_.path(); }

private:
    TemporaryFolder folder_;
    JsonArcanumStore store_;
};

class JsonArcanumStoreTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-26,FR-31,FR-33,QR-02,QR-03"); }

    [[nodiscard]] JsonArcanumStore& store() { return store_; }
    [[nodiscard]] const std::filesystem::path& folder() const { return folder_.path(); }
    [[nodiscard]] std::filesystem::path file() const { return folder() / "arcanum.json"; }

private:
    TemporaryFolder folder_;
    JsonArcanumStore store_;
};

//--- Format

TEST_F(JsonArcanumStoreTest, OpensTheExampleOfFormat1) {
    std::filesystem::copy_file(exampleFile(), file());

    EXPECT_EQ(store().load(folder()), arcanumNamed("Drowned Coast"));
}

TEST_F(JsonArcanumStoreTest, WritesTheSameBytesAsTheExampleAndNoOtherFile) {
    ASSERT_TRUE(store().create(folder(), arcanumNamed("Drowned Coast")).has_value());

    EXPECT_EQ(bytesOf(file()), bytesOf(exampleFile()));
    EXPECT_EQ(entriesIn(folder()), std::set{file().filename()});
}

struct Name {
    std::string_view caseName;
    std::string_view name;
};

constexpr auto kCaseName = [](const auto& info) { return std::string{info.param.caseName}; };

class JsonArcanumStoreNameTest : public JsonArcanumStoreTest, public ::testing::WithParamInterface<Name> {};

TEST_P(JsonArcanumStoreNameTest, IsTheSameAfterCreateAndLoad) {
    const auto arcanum = arcanumNamed(GetParam().name);

    ASSERT_TRUE(store().create(folder(), arcanum).has_value());

    EXPECT_EQ(store().load(folder()), arcanum);
}

INSTANTIATE_TEST_SUITE_P(Names, JsonArcanumStoreNameTest,
                         ::testing::Values(Name{"PolishLetters", "Zażółć gęślą jaźń"}, Name{"Emoji", "💎 Shards"},
                                           Name{"QuoteAndBackslash", R"("The Mill" \ C:\Games)"},
                                           Name{"ControlCharacters", std::string_view{"a\0b\x01\x1B\x7F", 6}}),
                         kCaseName);

//--- Folders

TEST_F(JsonArcanumStoreTest, WorksInAFolderWithPolishLettersAndSpaces) {
    const auto polish = folder() / u8"Gry Michała" / u8"Zatopione Wybrzeże Łódź";
    const auto arcanum = arcanumNamed("Zatopione Wybrzeże Łódź");

    ASSERT_TRUE(store().create(polish, arcanum).has_value());

    EXPECT_TRUE(std::filesystem::is_regular_file(polish / "arcanum.json"));
    EXPECT_EQ(store().load(polish), arcanum);
}

TEST_F(JsonArcanumStoreTest, AFileInsteadOfTheFolderIsAMissingFolder) {
    writeBytes(folder() / "Drowned Coast", "");

    EXPECT_EQ(store().load(folder() / "Drowned Coast"), std::unexpected{ArcanumLoadError::FolderMissing});
}

//--- Create that fails

TEST_F(JsonArcanumStoreTest, DoesNotReplaceAnArcanumThatItCannotRead) {
    writeBytes(file(), "damaged");

    EXPECT_EQ(store().create(folder(), arcanumNamed("Drowned Coast")),
              std::unexpected{ArcanumCreateError::AlreadyAnArcanum});
    EXPECT_EQ(bytesOf(file()), "damaged");
}

TEST_F(JsonArcanumStoreTest, AFileThatCannotBeWrittenGivesWriteFailedAndStaysAway) {
    ASSERT_NO_FATAL_FAILURE(forbidNewEntriesIn(folder()));

    EXPECT_EQ(store().create(folder(), arcanumNamed("Drowned Coast")),
              std::unexpected{ArcanumCreateError::WriteFailed});
    EXPECT_TRUE(entriesIn(folder()).empty());
}

TEST_F(JsonArcanumStoreTest, AFolderThatCannotBeMadeGivesNotWritable) {
    ASSERT_NO_FATAL_FAILURE(forbidNewEntriesIn(folder()));

    EXPECT_EQ(store().create(folder() / "Drowned Coast", arcanumNamed("Drowned Coast")),
              std::unexpected{ArcanumCreateError::NotWritable});
    EXPECT_TRUE(entriesIn(folder()).empty());
}

TEST_F(JsonArcanumStoreTest, CreateInAFileGivesWriteFailed) {
    writeBytes(folder() / "Drowned Coast", "");

    EXPECT_EQ(store().create(folder() / "Drowned Coast", arcanumNamed("Drowned Coast")),
              std::unexpected{ArcanumCreateError::WriteFailed});
}

//--- Load that fails

TEST_F(JsonArcanumStoreTest, AFileOfALaterVersionGivesArcanumNewerAndIsNotChanged) {
    constexpr std::string_view kLater = R"({ "title": "Drowned Coast", "stages": [{}], "schemaVersion": 2 })";
    writeBytes(file(), kLater);

    EXPECT_EQ(store().load(folder()), std::unexpected{ArcanumLoadError::ArcanumNewer});
    EXPECT_EQ(bytesOf(file()), kLater);
}

TEST_F(JsonArcanumStoreTest, AFileThatIsCutAnywhereGivesArcanumDamaged) {
    const auto example = bytesOf(exampleFile());
    const auto lastBrace = example.rfind('}');
    ASSERT_NE(lastBrace, std::string::npos);

    for (std::size_t size = 0; size <= lastBrace; ++size) {
        writeBytes(file(), std::string_view{example}.substr(0, size));

        EXPECT_EQ(store().load(folder()), std::unexpected{ArcanumLoadError::ArcanumDamaged}) << size << " bytes";
    }
}

TEST_F(JsonArcanumStoreTest, AFolderWithTheNameOfTheFileGivesNotReadable) {
    std::filesystem::create_directory(file());

    EXPECT_EQ(store().load(folder()), std::unexpected{ArcanumLoadError::NotReadable});
}

struct Damage {
    std::string_view caseName;
    std::string_view text;
};

class JsonArcanumStoreDamageTest : public JsonArcanumStoreTest, public ::testing::WithParamInterface<Damage> {};

TEST_P(JsonArcanumStoreDamageTest, GivesArcanumDamaged) {
    writeBytes(file(), GetParam().text);

    EXPECT_EQ(store().load(folder()), std::unexpected{ArcanumLoadError::ArcanumDamaged});
}

INSTANTIATE_TEST_SUITE_P(
    SchemaVersion, JsonArcanumStoreDamageTest,
    ::testing::Values(Damage{"Missing", R"({"name": "A", "sigils": [], "seeds": []})"},
                      Damage{"Null", R"({"schemaVersion": null, "name": "A", "sigils": [], "seeds": []})"},
                      Damage{"Text", R"({"schemaVersion": "1", "name": "A", "sigils": [], "seeds": []})"},
                      Damage{"Zero", R"({"schemaVersion": 0, "name": "A", "sigils": [], "seeds": []})"},
                      Damage{"Negative", R"({"schemaVersion": -1, "name": "A", "sigils": [], "seeds": []})"},
                      Damage{"Fraction", R"({"schemaVersion": 1.5, "name": "A", "sigils": [], "seeds": []})"}),
    kCaseName);

INSTANTIATE_TEST_SUITE_P(
    Fields, JsonArcanumStoreDamageTest,
    ::testing::Values(
        Damage{"UnknownField", R"({"schemaVersion": 1, "name": "A", "sigils": [], "seeds": [], "stages": []})"},
        Damage{"NameMissing", R"({"schemaVersion": 1, "sigils": [], "seeds": []})"},
        Damage{"NameIsANumber", R"({"schemaVersion": 1, "name": 7, "sigils": [], "seeds": []})"},
        Damage{"NameIsEmpty", R"({"schemaVersion": 1, "name": " ", "sigils": [], "seeds": []})"},
        Damage{"NameIsNotUtf8", "{\"schemaVersion\": 1, \"name\": \"\xFF\", \"sigils\": [], \"seeds\": []}"},
        Damage{"SigilsMissing", R"({"schemaVersion": 1, "name": "A", "seeds": []})"},
        Damage{"SigilsIsAnObject", R"({"schemaVersion": 1, "name": "A", "sigils": {}, "seeds": []})"},
        Damage{"SigilThatWouldBeLost", R"({"schemaVersion": 1, "name": "A", "sigils": [{}], "seeds": []})"},
        Damage{"SeedThatWouldBeLost", R"({"schemaVersion": 1, "name": "A", "sigils": [], "seeds": [{}]})"}),
    kCaseName);

INSTANTIATE_TEST_SUITE_P(
    Text, JsonArcanumStoreDamageTest,
    ::testing::Values(Damage{"NotJson", "Drowned Coast"}, Damage{"AList", "[]"},
                      Damage{"MoreAfterTheEnd",
                             R"({"schemaVersion": 1, "name": "A", "sigils": [], "seeds": []} "seeds": []})"}),
    kCaseName);

}  // namespace

}  // namespace arcaneum::adapters::test

//--- Contract

namespace arcaneum::application::test {

INSTANTIATE_TYPED_TEST_SUITE_P(Json, ArcanumStoreContract, ::testing::Types<adapters::test::JsonArcanumStoreSetup>);

}  // namespace arcaneum::application::test
