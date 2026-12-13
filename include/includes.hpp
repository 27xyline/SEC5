#pragma once

#include <cstddef>
#include <istream>
#include <string>
#include <unordered_set>
#include <vector>

struct Include {
    std::string name;
    std::size_t line;
};

using AllowedHeaders = std::unordered_set<std::string>;

std::string trim(const std::string& text);
std::string withoutComments(const std::string& line, bool& inBlockComment);
std::string headerName(const std::string& code);
void checkRead(const std::istream& input);

std::vector<Include> readIncludes(std::istream& source);
AllowedHeaders readAllowedHeaders(std::istream& input);
std::vector<Include> findForbidden(const std::vector<Include>& includes,
                                   const AllowedHeaders& allowed);
