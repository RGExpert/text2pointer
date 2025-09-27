#include "parser.h"
#include "lex.h"
#include <cassert>
#include <string_view>

//TODO: ERROR HANDLING

Parser::Parser (std::string_view string)
: m_lexer(string) {
}

bool Parser::opt_match(TokenType token) {
    return m_lexer.match(token);
}

void Parser::must_match(TokenType token) {
    assert(m_lexer.match(token) && "Must match failed");
}

void Parser::advance() {
    m_lexer.advance();
}

std::string Parser::getToken() {
    return std::string(m_lexer.getLexme());
}

std::string Parser::get_code() {
    return m_code;
}

void Parser::parse_string(std::string_view string) {
    m_lexer.set_input(string);
    m_code.clear();
    parse();
}

void Parser::parse() {
    must_match(VARNAME);
    m_code = getToken();
    advance();

    must_match(IS);
    advance();

    type();
}

void Parser::type() {
    must_match(AN);
    advance();

    if (opt_match(POINTER)) {
        m_code = "*" + m_code;
        advance();

        must_match(TO);
        advance();

        point_to();

        return;
    }

    if (opt_match(ARRAY)) {
        advance();

        must_match(OF);
        advance();

        array_of();
        return;
    }

    assert(0 && "Invalid token in type");
}

void Parser::point_to() {
    if (opt_match(AN)) {
        advance();
    }

        if (opt_match(ARRAY)) {
            m_code = "(" + m_code + ")";
            advance();

            must_match(OF);
            advance();

            array_of();

            return;
        }

        if (opt_match(POINTER)) {
            m_code = "*" + m_code;
            advance();

            must_match(TO);
            advance();

            point_to();

            return;
        }


    if (opt_match(FUNCTION)) {
        advance();

        must_match(THAT);
        advance();

        must_match(RETURN);
        advance();

        m_code = "(" + m_code +")()";

        type_name();
        return;
    }

    type_name();
    return;

    return;
}

void Parser::array_of() {

    must_match(NUMBER);
    m_code += "[" + getToken() + "]";
    advance();

    type_name();

    return;
}

void Parser::type_name() {

    if (opt_match(STRUCT)) {
        advance();

        must_match(OF);
        advance();

        must_match(TYPE);
        advance();

        type_name();
        m_code = "struct " + m_code;
        return;
    }

    if (opt_match(POINTER)) {
        m_code = "*" + m_code;
        advance();

        must_match(TO);
        advance();

        point_to();

        return;
    }

    must_match(VARNAME);

    m_code = getToken() + " " + m_code;

    return;
}

