#include "lex.h"
#include <algorithm>
#include <cassert>
#include <cctype>
#include <string>
#include <string_view>
#include <unordered_map>

struct TokenMapping {
    std::string_view v;
    TokenType t;
};

bool Lex::match(TokenType token) {
    if (m_lookahead == INVALID) {
        m_lookahead = lex();
    }

    return m_lookahead == token;
}

void Lex::advance() {
    m_lookahead = lex();
}

Lex::Lex(std::string_view input)
    : m_input(input)
    , m_current(m_input.begin()) {
}

void Lex::set_input(std::string_view input) {
    m_input = input;
    m_current = m_input.begin();

    m_yytext.clear();
    m_lookahead = INVALID;
}

std::string_view Lex::getLexme() {
    return m_yytext;
}

const std::unordered_map<std::string_view, TokenType> tokenMap = {
    {"is", IS},
    {"a", AN},
    {"an", AN},
    {"to", TO},
    {"of", OF},

    {"that", THAT},
    {"return", RETURN},
    {"returns", RETURN},

    {"type", TYPE},

    {"pointer", POINTER},
    {"pointers", POINTER},

    {"array", ARRAY},
    {"arrays", ARRAY},

    {"struct", STRUCT},
    {"structs", STRUCT},

    {"function", FUNCTION},
    {"functions", FUNCTION},
};



TokenType Lex::lex() {

    while (m_current != m_input.end() && std::isspace(*m_current)) {
        ++m_current;
    }

    if (m_current == m_input.end()) {
        return EOI;
    }

    auto next_whitespace = std::find_if(m_current, m_input.end(), ::isspace);
    std::string token (m_current, next_whitespace);
    m_current = next_whitespace;

    if (token.empty()) {
        return EOI;
    }

    if (auto mapToken = tokenMap.find(token); mapToken != tokenMap.end()) {

        m_yytext = mapToken->first;

        return mapToken->second;
    }

    if (std::isalpha(token[0])) {
        m_yytext = token;

        // Shity hack: make it so it recognizes well now types (int float etc.)
        if (m_yytext.back() == 's') {
            m_yytext.pop_back();
        }

        return VARNAME;
    }

    if (std::isdigit(token[0])) {
        m_yytext = token;
        return NUMBER;
    }

    assert(0 && "INVALID TOKEN FOUND");
}

