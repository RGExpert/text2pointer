#include "lex.h"
#include "parser.h"
#include <array>
#include <iostream>
#include <string_view>

void printall(std::string_view string) {
    Lex lex {string};

    while (!lex.match(EOI)) {
        std::cout << lex.m_yytext << '\n';
        lex.advance();
    }
}

void run_tests(bool verbose=false) {
    constexpr std::array tests = {
        "y is an array of 10 floats",
        "v is a pointer to an pointer to int",
        "z is a pointer to a struct of type a_struct",
        "x is a pointer to an array of 10 pointers to functions that return int",
        "x is a pointer to an array of 10 pointers to functions that return pointers to char",
        "p is a pointer to function that return pointer to an array of 7 pointers to chars",
        "FCSB is a pointer to an pointer to an pointer to an array of 10 pointers to an pointer to functions that return structs of type fortza_steaua",
    };

    Parser parser {};

    for (size_t i = 0; i < tests.size(); ++i) {
        parser.parse_string(tests[i]);
        std::cout << "Test " << i <<" passed!\n";
        if (verbose) {
            std::cout << "Input : " << tests[i] <<'\n';
            std::cout << "Output: " << parser.get_code() << "\n\n";
        }
    }

}

void run_interactive() {
    Parser parser;

    std::string line;
    std::cout << "< ";

    while (std::getline(std::cin, line)) {
        if (!line.empty()) {
            parser.parse_string(line);
            std::cout << "> " << parser.get_code() << "\n";
        }

        std::cout << "< ";
    }
    std::cout << '\n';
}

int main(int argc, char* argv[]) {
    bool verbose = false;
    bool print_result = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-t") {
            verbose = true;
        }

        if (arg == "-v") {
            print_result = true;
        }
    }

    if (verbose) {
        run_tests(print_result);
    } else {
        run_interactive();
    }
}
