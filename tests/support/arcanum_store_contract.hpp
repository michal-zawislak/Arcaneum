#pragma once

#include <gtest/gtest.h>

import std;
import arcaneum.application.ports;
import arcaneum.domain;

namespace arcaneum::application::test {

template <typename Setup>
concept ArcanumStoreSetup = std::default_initializable<Setup> && requires(Setup setup) {
    { setup.store() } -> std::same_as<ArcanumStore&>;
    { setup.emptyFolder() } -> std::convertible_to<std::filesystem::path>;
};

template <ArcanumStoreSetup StoreSetup>
class ArcanumStoreContract : public ::testing::Test {
protected:
    void SetUp() override { this->RecordProperty("requirements", "FR-26,FR-31,FR-33,QR-02"); }

    [[nodiscard]] ArcanumStore& store() { return setup_.store(); }
    [[nodiscard]] std::filesystem::path emptyFolder() { return setup_.emptyFolder(); }
    [[nodiscard]] std::filesystem::path missingFolder() { return emptyFolder() / "Drowned Coast"; }

    [[nodiscard]] static domain::Arcanum arcanumNamed(std::string_view name) {
        return domain::Arcanum{domain::Title::from(name).value()};
    }

private:
    StoreSetup setup_;
};

TYPED_TEST_SUITE_P(ArcanumStoreContract);

//--- Create

TYPED_TEST_P(ArcanumStoreContract, LoadsAnArcanumEqualToTheCreatedOne) {
    const auto folder = this->missingFolder();
    const auto arcanum = this->arcanumNamed("Drowned Coast");

    ASSERT_TRUE(this->store().create(folder, arcanum).has_value());

    EXPECT_EQ(this->store().load(folder), arcanum);
}

TYPED_TEST_P(ArcanumStoreContract, CreatesInAnEmptyFolder) {
    const auto folder = this->emptyFolder();
    const auto arcanum = this->arcanumNamed("Drowned Coast");

    ASSERT_TRUE(this->store().create(folder, arcanum).has_value());

    EXPECT_EQ(this->store().load(folder), arcanum);
}

TYPED_TEST_P(ArcanumStoreContract, CreatesAllMissingFoldersAbove) {
    const auto worlds = this->emptyFolder() / "Games" / "Worlds";
    const auto folder = worlds / "Drowned Coast";

    ASSERT_TRUE(this->store().create(folder, this->arcanumNamed("Drowned Coast")).has_value());

    EXPECT_EQ(this->store().load(worlds), std::unexpected{ArcanumLoadError::NoArcanum});
    EXPECT_EQ(this->store().load(worlds.parent_path()), std::unexpected{ArcanumLoadError::NoArcanum});
}

TYPED_TEST_P(ArcanumStoreContract, RefusesToCreateOverAnArcanumAndDoesNotChangeIt) {
    const auto folder = this->missingFolder();
    const auto first = this->arcanumNamed("Drowned Coast");
    ASSERT_TRUE(this->store().create(folder, first).has_value());

    const auto second = this->store().create(folder, this->arcanumNamed("North Coast"));

    EXPECT_EQ(second, std::unexpected{ArcanumCreateError::AlreadyAnArcanum});
    EXPECT_EQ(this->store().load(folder), first);
}

TYPED_TEST_P(ArcanumStoreContract, KeepsTheArcanaOfDifferentFoldersApart) {
    const auto folder = this->emptyFolder();
    const auto drowned = this->arcanumNamed("Drowned Coast");
    const auto north = this->arcanumNamed("North Coast");

    ASSERT_TRUE(this->store().create(folder / "Drowned Coast", drowned).has_value());
    ASSERT_TRUE(this->store().create(folder / "North Coast", north).has_value());

    EXPECT_EQ(this->store().load(folder / "Drowned Coast"), drowned);
    EXPECT_EQ(this->store().load(folder / "North Coast"), north);
}

//--- Load

TYPED_TEST_P(ArcanumStoreContract, RefusesToLoadAMissingFolder) {
    EXPECT_EQ(this->store().load(this->missingFolder()), std::unexpected{ArcanumLoadError::FolderMissing});
}

TYPED_TEST_P(ArcanumStoreContract, RefusesToLoadAnEmptyFolder) {
    EXPECT_EQ(this->store().load(this->emptyFolder()), std::unexpected{ArcanumLoadError::NoArcanum});
}

REGISTER_TYPED_TEST_SUITE_P(ArcanumStoreContract, LoadsAnArcanumEqualToTheCreatedOne, CreatesInAnEmptyFolder,
                            CreatesAllMissingFoldersAbove, RefusesToCreateOverAnArcanumAndDoesNotChangeIt,
                            KeepsTheArcanaOfDifferentFoldersApart, RefusesToLoadAMissingFolder,
                            RefusesToLoadAnEmptyFolder);

}  // namespace arcaneum::application::test
