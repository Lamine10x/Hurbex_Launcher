#include "hurbex/ui/CoverRetry.h"

#include <catch2/catch_test_macros.hpp>

using namespace hurbex;

TEST_CASE("Cover retry: RmlUi's warning gives the file") {
    CHECK(CoverRetry::failedFile("Could not load texture: C:/Hurbex/covers/a.tga") == "C:/Hurbex/covers/a.tga");
    CHECK(CoverRetry::failedFile("Syntax error parsing property").empty());
}

TEST_CASE("Cover retry: a failed file is asked for again under a new name, at most three times") {
    CoverRetry retry;
    const std::string file = "C:/Hurbex/covers/a.tga";
    CHECK(retry.pathFor(file) == file); // never failed: unchanged
    REQUIRE(retry.failed(file));
    CHECK(retry.waitMilliseconds(file) == 1000);
    const std::string second = retry.pathFor(file);
    CHECK(second == "C:/Hurbex/covers/./a.tga");
    // The warning of the second try names the new path: counted for the same file.
    REQUIRE(retry.failed(second));
    CHECK(retry.pathFor(file) == "C:/Hurbex/covers/././a.tga");
    CHECK(retry.waitMilliseconds(file) == 4000);
    REQUIRE(retry.failed(file));
    CHECK_FALSE(retry.failed(file)); // a damaged file is not asked for forever
    CHECK(retry.pathFor("C:/Hurbex/covers/b.tga") == "C:/Hurbex/covers/b.tga"); // other files untouched
}
