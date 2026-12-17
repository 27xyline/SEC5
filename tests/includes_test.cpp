#include "includes.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <string>
#include <vector>

TEST(Trim, TestA) {
    const std::string text = "\t  vector\n";
    EXPECT_EQ(trim(text), "vector");
}

TEST(Trim, TestB) {
    const std::string text = " # include     \n";
    EXPECT_EQ(trim(text), "# include");
}

TEST(Trim, TestC) {
    const std::string text = " \v  \n";
    EXPECT_EQ(trim(text), "");
}

TEST(WithoutComments, TestA) {
    bool inBlockComment = false;
    const std::string line = "#include <vector> // #include <ignored>";
    EXPECT_EQ(withoutComments(line, inBlockComment), "#include <vector> ");
    EXPECT_FALSE(inBlockComment);
}

TEST(WithoutComments, TestB) {
    bool inBlockComment = false;
    const std::string line = "#include <vector> /* #include <ignored> */ #include <sstream>";
    EXPECT_EQ(withoutComments(line, inBlockComment), "#include <vector>  #include <sstream>");
    EXPECT_FALSE(inBlockComment);
}

TEST(WithoutComments, TestC) {
    bool inBlockComment = false;
    const std::string line1 = "#include <vector> /* #include <ignored>";
    const std::string line2 = "#include <ignored> */ #include <sstream>";
    EXPECT_EQ(withoutComments(line1, inBlockComment), "#include <vector> ");
    EXPECT_TRUE(inBlockComment);
    EXPECT_EQ(withoutComments(line2, inBlockComment), " #include <sstream>");
    EXPECT_FALSE(inBlockComment);
}

TEST(HeaderName, TestA) {
    const std::string code = " # include <vector> ";
    EXPECT_EQ(headerName(code), "vector");
}

TEST(HeaderName, TestB) {
    const std::string code = "#include \"lib/config.hpp\"";
    EXPECT_EQ(headerName(code), "lib/config.hpp");
}

TEST(HeaderName, TestC) {
    const std::string code = "#include <vector";
    EXPECT_EQ(headerName(code), "");
}

TEST(HeaderName, TestD) {
    const std::string code = "#include <vector> text";
    EXPECT_EQ(headerName(code), "");
}

TEST(HeaderName, TestE) {
    const std::string code = "include <vector>";
    EXPECT_EQ(headerName(code), "");
}

TEST(ReadIncludes, TestA) {
    std::istringstream source(
        "#include <vector>\n"
        "// #include <ignored>\n"
        "/*\n"
        "#include <ignored>\n"
        "*/\n"
        "  # include \"lib/config.hpp\" // local header\n"
        "#include <broken\"\n"
        "#include <extra> text\n"
    );
        
    const std::vector<Include> includes = readIncludes(source);

    ASSERT_EQ(includes.size(), 2u);
    EXPECT_EQ(includes[0].name, "vector");
    EXPECT_EQ(includes[0].line, 1u);
    EXPECT_EQ(includes[1].name, "lib/config.hpp");
    EXPECT_EQ(includes[1].line, 6u);
}

TEST(ReadAllowedHeaders, TestA) {
    std::istringstream input(
        " vector  \r\n"
        "\n"
        "\tlib/config.hpp\r\n"
        "vector\n"
    );

    const std::set<std::string> expected{"vector", "lib/config.hpp"};

    EXPECT_EQ(readAllowedHeaders(input), expected);
}

TEST(FindForbidden, TestA) {
    const std::vector<Include> includes{
        {"iostream", 1},
        {"vector", 2},
        {"vector", 3},
    };

    const std::vector<Include> forbidden = findForbidden(includes, {"iostream"});
    
    ASSERT_EQ(forbidden.size(), 2u);
    EXPECT_EQ(forbidden[0].name, "vector");
    EXPECT_EQ(forbidden[0].line, 2u);
    EXPECT_EQ(forbidden[1].name, "vector");
    EXPECT_EQ(forbidden[1].line, 3u);
}
