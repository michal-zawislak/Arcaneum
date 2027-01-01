#include <gtest/gtest.h>

import std;
import arcaneum.domain;

using namespace arcaneum::domain;
using namespace std::string_view_literals;

namespace {

//--- Compile-time contract

static_assert(!std::is_default_constructible_v<FolderName>);
static_assert(!std::is_constructible_v<FolderName, std::string>);
static_assert(!std::is_convertible_v<std::string, FolderName>);
static_assert(std::copyable<FolderName>);
static_assert(std::is_nothrow_move_constructible_v<FolderName>);

//--- Helpers

std::string repeat(std::string_view text, std::size_t count) {
    return std::views::repeat(text, count) | std::views::join | std::ranges::to<std::string>();
}

std::string folderNameFor(std::string_view title) {
    return FolderName::forTitle(Title::from(title).value()).text();
}

class FolderNameTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-26,FR-31"); }
};

struct Conversion {
    std::string_view name;
    std::string_view title;
    std::string_view expected;
};

constexpr auto kCaseName = [](const auto& info) { return std::string{info.param.name}; };

class FolderNameConversionTest : public FolderNameTest, public ::testing::WithParamInterface<Conversion> {};

TEST_P(FolderNameConversionTest, GivesThePermittedName) {
    EXPECT_EQ(folderNameFor(GetParam().title), GetParam().expected);
}

//--- Characters

INSTANTIATE_TEST_SUITE_P(PermittedCharacters, FolderNameConversionTest,
                         ::testing::Values(Conversion{"Words", "Drowned Coast", "Drowned Coast"},
                                           Conversion{"PolishLetters", "Zażółć gęślą jaźń", "Zażółć gęślą jaźń"},
                                           Conversion{"FourBytes", "💎 mine", "💎 mine"},
                                           Conversion{"OtherPunctuation", "St. Mary's (old) & co; #1, 50%!",
                                                      "St. Mary's (old) & co; #1, 50%!"},
                                           Conversion{"PointAtTheStart", ".hidden", ".hidden"}),
                         kCaseName);

INSTANTIATE_TEST_SUITE_P(ForbiddenCharacters, FolderNameConversionTest,
                         ::testing::Values(Conversion{"ColonAndQuestionMark", "Curse: The Mill?", "Curse The Mill"},
                                           Conversion{"EachOfThem", R"(a<b>c:d"e/f\g|h?i*j)", "a b c d e f g h i j"},
                                           Conversion{"BetweenSpaces", "Curse : ? Mill", "Curse Mill"},
                                           Conversion{"AtTheStart", "\"Old\" mill", "Old mill"},
                                           Conversion{"BeforeAPointAtTheEnd", "The mill?.", "The mill"},
                                           Conversion{"AfterAPointAtTheEnd", "The mill.?", "The mill"},
                                           Conversion{"OnlyForbidden", "???", "Arcanum"}),
                         kCaseName);

INSTANTIATE_TEST_SUITE_P(
    ControlCharacters, FolderNameConversionTest,
    ::testing::Values(Conversion{"Null", "a\0z"sv, "a z"}, Conversion{"FirstAfterNull", "a\x01z", "a z"},
                      Conversion{"LastBeforeSpace", "a\x1Fz", "a z"}, Conversion{"Delete", "a\x7Fz", "a z"},
                      Conversion{"FirstOfTwoBytes", "a\u0080z", "a z"}, Conversion{"LastOfTwoBytes", "a\u009Fz", "a z"},
                      Conversion{"TildeBeforeDeleteStays", "a~z", "a~z"},
                      Conversion{"FirstLetterAfterThemStays", "a\u00A1z", "a\u00A1z"}),
    kCaseName);

//--- End

INSTANTIATE_TEST_SUITE_P(PointsAndSpacesAtTheEnd, FolderNameConversionTest,
                         ::testing::Values(Conversion{"OnePoint", "The mill.", "The mill"},
                                           Conversion{"PointsAndSpaces", "The mill. . ..", "The mill"},
                                           Conversion{"OnlyPoints", "...", "Arcanum"},
                                           Conversion{"OnlyPointsAndSpaces", ". . .", "Arcanum"}),
                         kCaseName);

//--- Names that Windows reserves

class FolderNameReservedTest : public FolderNameTest, public ::testing::WithParamInterface<std::string_view> {};

TEST_P(FolderNameReservedTest, GetsAHyphen) {
    const std::string reserved{GetParam()};

    EXPECT_EQ(folderNameFor(reserved), reserved + "-");
    EXPECT_EQ(folderNameFor(reserved + ".txt"), reserved + "-.txt");
}

INSTANTIATE_TEST_SUITE_P(AllNames, FolderNameReservedTest,
                         ::testing::Values("CON", "PRN", "AUX", "NUL", "COM1", "COM2", "COM3", "COM4", "COM5", "COM6",
                                           "COM7", "COM8", "COM9", "LPT1", "LPT2", "LPT3", "LPT4", "LPT5", "LPT6",
                                           "LPT7", "LPT8", "LPT9"));

INSTANTIATE_TEST_SUITE_P(ReservedNames, FolderNameConversionTest,
                         ::testing::Values(Conversion{"FirstLetterLarge", "Nul", "Nul-"},
                                           Conversion{"SmallLetters", "lpt9", "lpt9-"},
                                           Conversion{"MixedLetters", "cOm1", "cOm1-"},
                                           Conversion{"BeforePointsAtTheEnd", "Nul...", "Nul-"},
                                           Conversion{"BeforeASpaceAndAPoint", "Nul .", "Nul-"},
                                           Conversion{"BeforeTwoPoints", "nul.tar.gz", "nul-.tar.gz"},
                                           Conversion{"BetweenForbiddenCharacters", "<nul>", "nul-"}),
                         kCaseName);

INSTANTIATE_TEST_SUITE_P(NotReservedNames, FolderNameConversionTest,
                         ::testing::Values(Conversion{"StartOfALongerWord", "Console", "Console"},
                                           Conversion{"NoDigit", "COM", "COM"}, Conversion{"DigitZero", "COM0", "COM0"},
                                           Conversion{"TwoDigits", "COM10", "COM10"},
                                           Conversion{"FirstOfTwoWords", "Nul island", "Nul island"},
                                           Conversion{"AfterAPoint", "The.nul", "The.nul"}),
                         kCaseName);

//--- Length

TEST_F(FolderNameTest, LimitCountsCharactersAndNotBytes) {
    EXPECT_EQ(folderNameFor(repeat("ł", 80)), repeat("ł", 80));
    EXPECT_EQ(folderNameFor(repeat("ł", 81)), repeat("ł", 80));
}

TEST_F(FolderNameTest, LimitOf255BytesKeepsWholeCharacters) {
    EXPECT_EQ(folderNameFor(repeat("💎", 80)), repeat("💎", 63));
    EXPECT_EQ(folderNameFor(repeat("💎", 63) + "abc"), repeat("💎", 63) + "abc");
    EXPECT_EQ(folderNameFor(repeat("💎", 63) + "abcd"), repeat("💎", 63) + "abc");
    EXPECT_EQ(folderNameFor(repeat("💎", 63) + "ab💎c"), repeat("💎", 63) + "ab");
}

TEST_F(FolderNameTest, EightyCharactersOfThreeBytesStay) {
    EXPECT_EQ(folderNameFor(repeat("語", 80)), repeat("語", 80));
}

TEST_F(FolderNameTest, LongestTitleIsCut) {
    EXPECT_EQ(folderNameFor(repeat("a", 200)), repeat("a", 80));
}

TEST_F(FolderNameTest, CutNameDoesNotEndWithASpaceOrAPoint) {
    EXPECT_EQ(folderNameFor(repeat("a", 79) + " mill"), repeat("a", 79));
    EXPECT_EQ(folderNameFor(repeat("a", 78) + ". mill"), repeat("a", 78));
}

TEST_F(FolderNameTest, NothingStaysAfterTheCut) {
    EXPECT_EQ(folderNameFor(repeat(".", 80) + "mill"), "Arcanum");
}

TEST_F(FolderNameTest, ReservedNameWithAHyphenIsNotLongerThanTheLimit) {
    EXPECT_EQ(folderNameFor("nul." + repeat("a", 76)), "nul-." + repeat("a", 75));
}

}  // namespace
