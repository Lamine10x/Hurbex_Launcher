#include "hurbex/platforms/Vdf.h"

#include <catch2/catch_test_macros.hpp>
#include <string>

using namespace hurbex;

TEST_CASE("VDF: nested blocks, lowercase keys, escapes") {
    const auto root = vdf::parse(R"("LibraryFolders"
{
    // commentaire
    "0" { "path" "C:\\Program Files (x86)\\Steam" }
    "1" { "path" "D:\\SteamLibrary" "label" "" }
})");
    REQUIRE(root);
    const auto* folders = root->child("libraryfolders");
    REQUIRE(folders != nullptr);
    CHECK(folders->children.size() == 2);
    CHECK(folders->child("1")->value("path") == "D:\\SteamLibrary");
}

TEST_CASE("VDF: broken text is rejected") {
    CHECK_FALSE(vdf::parse(R"("a" { "b" "c" )"));
    CHECK_FALSE(vdf::parse(R"("a" "b)"));
}

TEST_CASE("VDF: a text nested far too deep is rejected, without a crash") {
    std::string deep;
    for (int i = 0; i < 100000; ++i) {
        deep += R"("a" { )"; // 100,000 levels: would overflow the stack without the limit
    }
    CHECK_FALSE(vdf::parse(deep));

    std::string fine;
    for (int i = 0; i < 10; ++i) {
        fine += R"("a" { )";
    }
    fine += R"("k" "v" )";
    for (int i = 0; i < 10; ++i) {
        fine += "} ";
    }
    CHECK(vdf::parse(fine));
}
