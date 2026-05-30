#ifndef LEXER_H
#define LEXER_H

#include<string>
#include<vector>

using namespace std;

enum class TokenKind{
    KW_INT, IDENTIFIER, ASSIGN, NUMBER, PLUS, MINUS, LEFT_PAREN, RIGHT_PAREN, KW_IF, KW_ELSE, DOUBLE_EQUAL, LEFT_BRACE, RIGHT_BRACE, SEMICOLON, END_TOKEN, EQUAL_SIGN
};


struct Token{
    TokenKind kind;
    string lexeme;
};

class Lexer{
public:
    Lexer(string& inputCode);
    
    vector<Token> generateTokens();
    
private:
    string& inputCode;
    size_t currentIndex;
};

#endif