#include "includes.hpp"

#include <stdexcept>

std::string trim(const std::string& text) {
    const std::string spaces = " \t\r\n\f\v";

    const std::size_t first = text.find_first_not_of(spaces);
    const std::size_t last = text.find_last_not_of(spaces);

    if (first == std::string::npos) {
        return "";
    }
    return text.substr(first, last - first + 1);
}

std::string withoutComments(const std::string& line, bool& inBlockComment) {
    std::string code;

    for (std::size_t i = 0; i < line.size(); i++) {
        if (inBlockComment) {
            if (line.compare(i, 2, "*/") == 0) {
                inBlockComment = false;
                i++;
            }
        }
        else if (line.compare(i, 2, "//") == 0) {
            break;
        }
        else if (line.compare(i, 2, "/*") == 0) {
            inBlockComment = true;
            i++;
        } 
        else {
            code += line[i];
        }
    }
    return code;
}

std::string headerName(const std::string& code) {
    const std::size_t start = code.find_first_of("<\"");
    if (start == std::string::npos) {
        return "";
    }

    const std::string prefix = trim(code.substr(0, start));
    if (prefix.empty() or prefix[0] != '#' or trim(prefix.substr(1)) != "include") {
        return "";
    }

    char closing;
    if (code[start] == '<') {
        closing = '>';
    } else {
        closing = '"';
    }

    const std::size_t end = code.find(closing, start + 1);
    if (end == std::string::npos or !trim(code.substr(end + 1)).empty()) {
        return "";
    }
    return code.substr(start + 1, end - start - 1);
}

void checkRead(const std::istream& input) {
    if (input.bad() or !input.eof()) {
        throw std::runtime_error("could not read input");
    }
}

std::vector<Include> readIncludes(std::istream& source) {
    std::vector<Include> includes;
    bool inBlockComment = false;
    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(source, line)) {
        lineNumber++;
        const std::string code = withoutComments(line, inBlockComment);
        const std::string name = headerName(code);
        if (!name.empty()) {
            includes.push_back({name, lineNumber});
        }
    }
    checkRead(source);
    return includes;
}

AllowedHeaders readAllowedHeaders(std::istream& input) {
    AllowedHeaders allowed;
    std::string line;
    while (std::getline(input, line)) {
        const std::string name = trim(line);
        if (!name.empty()) {
            allowed.insert(name);
        }
    }
    checkRead(input);
    return allowed;
}

std::vector<Include> findForbidden(const std::vector<Include>& includes,
                                   const AllowedHeaders& allowed) {
    std::vector<Include> forbidden;
    for (const Include& include : includes) {
        if (allowed.count(include.name) == 0) {
            forbidden.push_back(include);
        }
    }
    return forbidden;
}
