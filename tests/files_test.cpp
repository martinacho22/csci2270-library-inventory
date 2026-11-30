#include "files.h"
#include <gtest/gtest.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <stdexcept>

using namespace library;
namespace fs = std::filesystem;

class FileTest : public testing::Test {
protected:
    fs::path folder;
    void SetUp() override {
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        folder = fs::temp_directory_path() / ("library-test-" + std::to_string(stamp));
        ASSERT_TRUE(fs::create_directory(folder));
    }
    void TearDown() override { fs::remove_all(folder); }
    std::string path() const { return (folder / "books.csv").string(); }
};

TEST_F(FileTest, MissingInputReportsError) {
    EXPECT_THROW(loadFile(path()), std::runtime_error);
}

TEST_F(FileTest, ExportsAndReloadsInventory) {
    Inventory books;
    books.add({1, "One", "Author", 2020, true});
    exportNewFile(books, path());
    EXPECT_EQ(loadFile(path()).size(), 1U);
}

TEST_F(FileTest, RefusesToOverwriteExistingFile) {
    exportNewFile(Inventory{}, path());
    EXPECT_THROW(exportNewFile(Inventory{}, path()), std::runtime_error);
}

TEST_F(FileTest, ExistingDataSurvivesFailedExport) {
    Inventory original;
    original.add({1, "Keep", "Author", 2020, true});
    exportNewFile(original, path());
    EXPECT_THROW(exportNewFile(Inventory{}, path()), std::runtime_error);
    EXPECT_EQ(loadFile(path()).find(1)->title, "Keep");
}

TEST_F(FileTest, RefusesSymbolicLinkDestination) {
    const auto target = folder / "target.csv";
    exportNewFile(Inventory{}, target.string());
    fs::create_symlink(target, path());
    EXPECT_THROW(exportNewFile(Inventory{}, path()), std::runtime_error);
}

TEST_F(FileTest, ReportsMissingDestinationDirectory) {
    const auto missing = (folder / "missing" / "books.csv").string();
    EXPECT_THROW(exportNewFile(Inventory{}, missing), std::runtime_error);
}

TEST_F(FileTest, SupportsSpacesInFilePath) {
    const auto spaced = (folder / "my books.csv").string();
    exportNewFile(Inventory{}, spaced);
    EXPECT_EQ(loadFile(spaced).size(), 0U);
}
