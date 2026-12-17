#include "includes.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::ifstream openFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("could not open " + path);
    }
    return file;
}

int main(int argc, char* argv[]) {
    std::string command;
    if (argc > 1) {
        command = argv[1];
    }

    const bool list = command == "list" and argc == 3;
    const bool check = command == "check" and argc == 4;

    if (!list and !check) {
        std::cerr << "Usage:\n"
                  << "  build/sec5 list <source.cpp>\n"
                  << "  build/sec5 check <source.cpp> <allowed.txt>\n";
        return 0;
    }

    try {
        std::ifstream source = openFile(argv[2]);
        const std::vector<Include> includes = readIncludes(source);

        if (list) {
            std::set<std::string> printed;
            for (const Include& include : includes) {
                if (printed.count(include.name) == 0) {
                    printed.insert(include.name);
                    std::cout << include.name << '\n';
                }
            }
        }

        if (check) {
            std::ifstream allowlistFile = openFile(argv[3]);
            const std::set<std::string> allowed = readAllowedHeaders(allowlistFile);
            const std::vector<Include> forbidden = findForbidden(includes, allowed);

            for (const Include& include : forbidden) {
                std::cout << argv[2] << ':' << include.line << ": header not allowed: " << include.name << '\n';
            }
        }
        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 0;
    }
}
