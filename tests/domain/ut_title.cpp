#include <gtest/gtest.h>

import std;
import arcaneum.domain;

using namespace arcaneum::domain;

namespace {

//--- Compile-time contract

static_assert(!std::is_default_constructible_v<Title>);
static_assert(!std::is_constructible_v<Title, std::string>);
static_assert(!std::is_convertible_v<std::string, Title>);
static_assert(std::copyable<Title>);
static_assert(std::is_nothrow_move_constructible_v<Title>);
static_assert(std::equality_comparable<Title>);

//--- Helpers

std::string repeat(std::string_view text, std::size_t count) {
    return std::views::repeat(text, count) | std::views::join | std::ranges::to<std::string>();
}

class TitleTest : public ::testing::Test {
protected:
    void SetUp() override { RecordProperty("requirements", "FR-20,FR-31"); }
};

struct Input {
    std::string_view name;
    std::string_view text;
};

struct Conversion {
    std::string_view name;
    std::string_view text;
    std::string_view expected;
};

constexpr auto kCaseName = [](const auto& info) { return std::string{info.param.name}; };

//--- White space

class TitleWhiteSpaceTest : public TitleTest, public ::testing::WithParamInterface<Conversion> {};

TEST_P(TitleWhiteSpaceTest, BecomesOneSpaceBetweenWords) {
    const auto title = Title::from(GetParam().text);

    ASSERT_TRUE(title.has_value());
    EXPECT_EQ(title->text(), GetParam().expected);
}

INSTANTIATE_TEST_SUITE_P(
    Groups, TitleWhiteSpaceTest,
    ::testing::Values(Conversion{"None", "Butler", "Butler"},
                      Conversion{"OneSpaceStays", "Bloody letter", "Bloody letter"},
                      Conversion{"SpacesAndLineEnd", "  Bloody \n letter ", "Bloody letter"},
                      Conversion{"Tabs", "\tBloody\t\tletter\t", "Bloody letter"},
                      Conversion{"WindowsLineEnds", "Bloody\r\nletter\r\n", "Bloody letter"},
                      Conversion{"VerticalTabAndFormFeed", "Bloody\v\fletter", "Bloody letter"},
                      Conversion{"NextLine", "Bloody\u0085letter", "Bloody letter"},
                      Conversion{"NoBreakSpace", "\u00A0Bloody\u00A0letter\u00A0", "Bloody letter"},
                      Conversion{"EmSpace", "Bloody\u2003letter", "Bloody letter"},
                      Conversion{"LineAndParagraphSeparator", "Bloody\u2028\u2029letter", "Bloody letter"},
                      Conversion{"IdeographicSpace", "Bloody\u3000letter", "Bloody letter"}),
    kCaseName);

//--- Empty

class TitleEmptyTest : public TitleTest, public ::testing::WithParamInterface<Input> {};

TEST_P(TitleEmptyTest, IsRefused) {
    EXPECT_EQ(Title::from(GetParam().text), std::unexpected{TitleError::TitleEmpty});
}

INSTANTIATE_TEST_SUITE_P(NoText, TitleEmptyTest,
                         ::testing::Values(Input{"NoCharacter", ""}, Input{"OneSpace", " "},
                                           Input{"MixedWhiteSpace", " \t\r\n "},
                                           Input{"UnicodeWhiteSpace", "\u00A0\u2003\u3000"}),
                         kCaseName);

//--- Length

TEST_F(TitleTest, OneCharacterIsAccepted) {
    EXPECT_TRUE(Title::from("X").has_value());
}

TEST_F(TitleTest, LimitCountsCharactersAndNotBytes) {
    const auto longest = repeat("ł", 200);
    const auto title = Title::from(longest);

    ASSERT_TRUE(title.has_value());
    EXPECT_EQ(title->text(), longest);
    EXPECT_EQ(Title::from(repeat("ł", 201)), std::unexpected{TitleError::TitleTooLong});
}

TEST_F(TitleTest, LimitCountsCharactersOfFourBytes) {
    EXPECT_TRUE(Title::from(repeat("💎", 200)).has_value());
    EXPECT_EQ(Title::from(repeat("💎", 201)), std::unexpected{TitleError::TitleTooLong});
}

TEST_F(TitleTest, LimitAppliesAfterWhiteSpaceIsReduced) {
    const auto spaces = repeat(" ", 300);

    EXPECT_TRUE(Title::from(spaces + "Bloody" + spaces + "letter" + spaces).has_value());
}

TEST_F(TitleTest, LimitCountsTheSpacesBetweenWords) {
    const auto words = repeat("a ", 99);

    EXPECT_TRUE(Title::from(words + "aa").has_value());
    EXPECT_EQ(Title::from(words + "aaa"), std::unexpected{TitleError::TitleTooLong});
}

//--- UTF-8

class TitleUtf8Test : public TitleTest, public ::testing::WithParamInterface<Input> {};

TEST_P(TitleUtf8Test, KeepsEachCharacter) {
    const auto title = Title::from(GetParam().text);

    ASSERT_TRUE(title.has_value());
    EXPECT_EQ(title->text(), GetParam().text);
}

INSTANTIATE_TEST_SUITE_P(
    FirstAndLastOfEachLength, TitleUtf8Test,
    ::testing::Values(Input{"LastOfOneByte", "\x7F"}, Input{"FirstOfTwo", "\xC2\x80"}, Input{"LastOfTwo", "\xDF\xBF"},
                      Input{"FirstOfThree", "\xE0\xA0\x80"}, Input{"LastBeforeSurrogates", "\xED\x9F\xBF"},
                      Input{"FirstAfterSurrogates", "\xEE\x80\x80"}, Input{"LastOfThree", "\xEF\xBF\xBF"},
                      Input{"FirstOfFour", "\xF0\x90\x80\x80"}, Input{"LastOfFour", "\xF4\x8F\xBF\xBF"}),
    kCaseName);

class TitleNotUtf8Test : public TitleTest, public ::testing::WithParamInterface<Input> {};

TEST_P(TitleNotUtf8Test, IsRefused) {
    EXPECT_EQ(Title::from(GetParam().text), std::unexpected{TitleError::NotUtf8});
}

INSTANTIATE_TEST_SUITE_P(
    BadBytes, TitleNotUtf8Test,
    ::testing::Values(Input{"Latin2",
                            "\xB3"
                            "aka"},
                      Input{"ContinuationAlone", "\x80"}, Input{"CutAtTheEnd", "Butler\xC5"},
                      Input{"CutBeforeALetter",
                            "\xE2\x82"
                            "a"},
                      Input{"CutInFourBytes", "\xF0\x9F\x92"}, Input{"OverlongInTwoBytes", "\xC1\xBF"},
                      Input{"OverlongInThreeBytes", "\xE0\x9F\xBF"}, Input{"OverlongInFourBytes", "\xF0\x8F\xBF\xBF"},
                      Input{"FirstSurrogate", "\xED\xA0\x80"}, Input{"LastSurrogate", "\xED\xBF\xBF"},
                      Input{"AfterTheLastCharacter", "\xF4\x90\x80\x80"}, Input{"FiveBytes", "\xF8\x88\x80\x80\x80"},
                      Input{"NeverInUtf8", "\xFF"}),
    kCaseName);

TEST_F(TitleTest, BadBytesAfterTheLimitAreFound) {
    EXPECT_EQ(Title::from(repeat("a", 201) + "\xFF"), std::unexpected{TitleError::NotUtf8});
}

//--- Equality

TEST_F(TitleTest, EqualIfAllBytesAreEqual) {
    EXPECT_EQ(Title::from("Bloody letter"), Title::from(" Bloody  letter "));
    EXPECT_NE(Title::from("Butler"), Title::from("butler"));
}

TEST_F(TitleTest, SameLetterWithDifferentBytesIsNotEqual) {
    EXPECT_NE(Title::from("\u00F3"), Title::from("o\u0301"));
}

}  // namespace
