#include "includes.hpp"

#include <gtest/gtest.h>
#include <sstream>

TEST(ReadIncludes, FindsHeadersAndSkipsCommentedDirectives) {
    std::istringstream source(
        "#include <vector>\n"
        "// #include <ignored>\n"
        "/*\n"
        "#include <ignored>\n"
        "*/\n"
        "  # include \"lib/config.hpp\" // local header\n"
        "#include <broken\"\n"
        "#include <extra> text\n");
    const auto includes = readIncludes(source);

    ASSERT_EQ(includes.size(), 2u);
    EXPECT_EQ(includes[0].name, "vector");
    EXPECT_EQ(includes[0].line, 1u);
    EXPECT_EQ(includes[1].name, "lib/config.hpp");
    EXPECT_EQ(includes[1].line, 6u);
}

TEST(ReadAllowedHeaders, TrimsWhitespaceAndDeduplicates) {
    std::istringstream input(" vector  \r\n\n\tlib/config.hpp\r\nvector\n");
    const AllowedHeaders expected{"vector", "lib/config.hpp"};
    EXPECT_EQ(readAllowedHeaders(input), expected);
}

TEST(FindForbidden, ReturnsOnlyHeadersOutsideAllowedSet) {
    const std::vector<Include> includes{{"iostream", 1}, {"vector", 2}, {"vector", 3}};
    const auto forbidden = findForbidden(includes, {"iostream"});
    ASSERT_EQ(forbidden.size(), 2u);
    EXPECT_EQ(forbidden[0].name, "vector");
    EXPECT_EQ(forbidden[0].line, 2u);
    EXPECT_EQ(forbidden[1].name, "vector");
    EXPECT_EQ(forbidden[1].line, 3u);
}
