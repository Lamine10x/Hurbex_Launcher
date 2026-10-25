#include "hurbex/platforms/Vdf.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("VDF : blocs imbriqués, clés en minuscules, échappements") {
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

TEST_CASE("VDF : un texte cassé est refusé") {
    CHECK_FALSE(vdf::parse(R"("a" { "b" "c" )"));
    CHECK_FALSE(vdf::parse(R"("a" "b)"));
}
