#include <gtest/gtest.h>

#include "temporary_folder.hpp"

import std;
import arcaneum.adapters.storage.files;

namespace arcaneum::adapters::test {

namespace {

using arcaneum::test::bytesOf;
using arcaneum::test::entriesIn;
using arcaneum::test::TemporaryFolder;
using arcaneum::test::writeBytes;

//--- Helpers

class FilesTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-33,QR-02"); }
    void TearDown() override { changeWritePermission(std::filesystem::perm_options::add); }

    void forbidWrites() const { changeWritePermission(std::filesystem::perm_options::remove); }

    [[nodiscard]] const std::filesystem::path& folder() const { return folder_.path(); }
    [[nodiscard]] std::filesystem::path file() const { return folder() / "arcanum.json"; }

private:
    // Windows looks at the file that is replaced, and Linux at its folder.
    void changeWritePermission(std::filesystem::perm_options change) const {
        using std::filesystem::perms;
        constexpr auto kWrite = perms::owner_write | perms::group_write | perms::others_write;
        for (const auto& path : {folder(), file()}) {
            if (std::filesystem::exists(path)) {
                std::filesystem::permissions(path, kWrite, change);
            }
        }
    }

    TemporaryFolder folder_;
};

//--- Read

TEST_F(FilesTest, ReadsEachByteAsItIs) {
    const std::string bytes{"a\r\nb\n\0\x1A\xC5\x82", 9};
    writeBytes(file(), bytes);

    EXPECT_EQ(readFile(file()), bytes);
}

TEST_F(FilesTest, SaysThatAFileIsNotThere) {
    const auto read = readFile(file());

    ASSERT_FALSE(read.has_value());
    EXPECT_EQ(read.error(), std::errc::no_such_file_or_directory);
}

TEST_F(FilesTest, DoesNotReadAFolder) {
    EXPECT_FALSE(readFile(folder()).has_value());
}

//--- Replace

TEST_F(FilesTest, WritesEachByteAsItIs) {
    const std::string bytes{"a\r\nb\n\0\x1A\xC5\x82", 9};

    ASSERT_TRUE(replaceFile(file(), bytes).has_value());

    EXPECT_EQ(bytesOf(file()), bytes);
}

TEST_F(FilesTest, ReplacesALongerFileAndLeavesNoOtherFile) {
    writeBytes(file(), "the old and longer text");

    ASSERT_TRUE(replaceFile(file(), "new").has_value());

    EXPECT_EQ(bytesOf(file()), "new");
    EXPECT_EQ(entriesIn(folder()), std::set{file().filename()});
}

TEST_F(FilesTest, AFailedWriteLeavesTheOldFileAndNoTemporaryFile) {
    writeBytes(file(), "old");
    forbidWrites();

    EXPECT_FALSE(replaceFile(file(), "new").has_value());

    EXPECT_EQ(bytesOf(file()), "old");
    EXPECT_EQ(entriesIn(folder()), std::set{file().filename()});
}

TEST_F(FilesTest, RemovesTheTemporaryFileWhenTheMoveFails) {
    std::filesystem::create_directories(file() / "a folder with the name of the file");

    EXPECT_FALSE(replaceFile(file(), "new").has_value());

    EXPECT_EQ(entriesIn(folder()), std::set{file().filename()});
}

TEST_F(FilesTest, ATemporaryFileThatStayedCannotRedirectTheWrite) {
    const auto other = folder() / "other.txt";
    writeBytes(other, "a different file of the user");
    std::filesystem::create_hard_link(other, folder() / "arcanum.json.tmp");

    ASSERT_TRUE(replaceFile(file(), "new").has_value());

    EXPECT_EQ(bytesOf(file()), "new");
    EXPECT_EQ(bytesOf(other), "a different file of the user");
    EXPECT_EQ(entriesIn(folder()), (std::set{file().filename(), other.filename()}));
}

}  // namespace

}  // namespace arcaneum::adapters::test
