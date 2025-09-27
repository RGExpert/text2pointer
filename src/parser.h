#pragma once
#include "lex.h"
#include <string_view>

class Parser {

public:
    Parser() = default;
    Parser (std::string_view string);

    void parse_string(std::string_view string);
    std::string get_code();

private:
    Lex m_lexer {};
    std::string m_code{};

    bool opt_match(TokenType token);
    void must_match(TokenType token);
    void advance();

    void parse();
    void type();
    void point_to();
    void array_of();
    void type_name();
    std::string getToken();

};
