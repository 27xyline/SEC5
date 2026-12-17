#pragma once

#include <cstddef>
#include <istream>
#include <string>
#include <set>
#include <vector>

struct Include {
    std::string name;
    std::size_t line;
};

std::string trim(const std::string& text);
std::string withoutComments(const std::string& line, bool& inBlockComment);
std::string headerName(const std::string& code);

std::vector<Include> readIncludes(std::istream& source);
std::set<std::string> readAllowedHeaders(std::istream& input);
std::vector<Include> findForbidden(const std::vector<Include>& includes, const std::set<std::string>& allowed);
