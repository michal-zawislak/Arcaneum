#include <gtest/gtest.h>

#include "arcanum_store_contract.hpp"
#include "memory_arcanum_store.hpp"

import std;
import arcaneum.application.ports;
import arcaneum.domain;

namespace arcaneum::application::test {

namespace {

//--- Helpers

std::filesystem::path gamesFolder() {
    return std::filesystem::current_path().root_path() / "Games";
}

domain::Arcanum drownedCoast() {
    return domain::Arcanum{domain::Title::from("Drowned Coast").value()};
}

class MemoryArcanumStoreSetup {
public:
    MemoryArcanumStoreSetup() { store_.addFolder(gamesFolder()); }

    [[nodiscard]] ArcanumStore& store() { return store_; }
    [[nodiscard]] static std::filesystem::path emptyFolder() { return gamesFolder(); }

private:
    MemoryArcanumStore store_;
};

//--- Errors that a test sets

TEST(MemoryArcanumStoreTest, GivesTheSetErrorForTheNextCreateOnlyAndStoresNothing) {
    MemoryArcanumStore store;
    store.failNextCreate(ArcanumCreateError::DiskFull);

    EXPECT_EQ(store.create(gamesFolder(), drownedCoast()), std::unexpected{ArcanumCreateError::DiskFull});
    EXPECT_EQ(store.load(gamesFolder()), std::unexpected{ArcanumLoadError::FolderMissing});
    EXPECT_TRUE(store.create(gamesFolder(), drownedCoast()).has_value());
}

TEST(MemoryArcanumStoreTest, GivesTheSetErrorForTheNextLoadOnly) {
    MemoryArcanumStore store;
    ASSERT_TRUE(store.create(gamesFolder(), drownedCoast()).has_value());
    store.failNextLoad(ArcanumLoadError::ArcanumDamaged);

    EXPECT_EQ(store.load(gamesFolder()), std::unexpected{ArcanumLoadError::ArcanumDamaged});
    EXPECT_EQ(store.load(gamesFolder()), drownedCoast());
}

}  // namespace

//--- Contract

INSTANTIATE_TYPED_TEST_SUITE_P(Memory, ArcanumStoreContract, ::testing::Types<MemoryArcanumStoreSetup>);

}  // namespace arcaneum::application::test
