#pragma once

#include <string>
#include <string_view>

enum TokenType {
    INVALID = -1,
    EOI = 0,
    VARNAME,
    NUMBER,
    IS,
    AN,
    TO,
    OF,
    THAT,
    TYPE,
    RETURN,
    POINTER,
    ARRAY,
    STRUCT,
    FUNCTION,
};

class Lex {

public:
    Lex() = default;
    Lex(std::string_view input);

    void set_input(std::string_view input);
    std::string_view getLexme();

    bool match(TokenType token);
    void advance();
    friend void printall(std::string_view string);


private:
    std::string m_yytext{};
    std::string m_input{};
    std::string::iterator m_current;
    TokenType m_lookahead {INVALID};

    TokenType lex();
};
