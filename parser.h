#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

#include<iostream>
#include<map>
#include<vector>
#include<memory>
using namespace std;

class ASTNode{
public:
    virtual void generateCode(ostream& out) = 0;
    virtual void generateLeft(ostream& out) = 0;
    virtual void generateRight(ostream& out) = 0;
};

class NumberNode : public ASTNode{
public: 
    int numberData;
    
    NumberNode(int numberData);
    
    void generateCode(ostream& out);
    void generateLeft(ostream& out);
    void generateRight(ostream& out);
};

class VariableNode : public ASTNode{
public: 
    static map<string, int>memoryMap;
    static int memoryIndex;
    
    string variableData;
    int address;
    
    VariableNode(string variableData);
    VariableNode() {}
    
    void generateCode(ostream& out);
    void generateLeft(ostream& out);
    void generateRight(ostream& out);
};


class VariableDeclaration : public VariableNode{
public: 
    string variableName;
    shared_ptr<ASTNode> expressionValue;
    
    VariableDeclaration(string variableName, shared_ptr<ASTNode> expressionValue);
    
    void generateCode(ostream& out);
    void generateRight(ostream& out) {}
    void generateLeft(ostream& out) {}
};


class BinaryExpression : public ASTNode{
public:
    shared_ptr<ASTNode> leftSide;
    shared_ptr<ASTNode>rightSide;
    
    char operationType;
    
    BinaryExpression(shared_ptr<ASTNode> leftSide, char operationType, shared_ptr<ASTNode>rightSide);
    
    void generateCode(ostream& out);
    void generateRight(ostream& out) {}
    void generateLeft(ostream& out) {}
};

class IfStatement : public ASTNode{
public: 
    shared_ptr<ASTNode> conditionNode;
    shared_ptr<ASTNode> ifBranch;
    shared_ptr<ASTNode> elseBranch;
    
    IfStatement(shared_ptr<ASTNode> conditionNode, shared_ptr<ASTNode> ifBranch, shared_ptr<ASTNode> elseBranch);
    
    void generateCode(ostream& out);
    void generateRight(ostream& out) {}
    void generateLeft(ostream& out) {}
};

class BlockStatement : public ASTNode{
public: 
    vector<shared_ptr<ASTNode>> statementList;
    
    BlockStatement() {}
    
    void addStatement(shared_ptr<ASTNode> statement);
    
    void generateCode(ostream& out);
    void generateRight(ostream& out) {}
    void generateLeft(ostream& out) {}
};

class Parser{
public: 
    Parser(vector<Token>& tokenList);
    
    shared_ptr<ASTNode> parseProgram();
    
private:
    vector<Token> tokenList;
    size_t currentToken;
    
    shared_ptr<ASTNode> parseExpression();
    shared_ptr<ASTNode> parseExpressionStatement();
    shared_ptr<ASTNode> parsePrimary();
    shared_ptr<ASTNode> parseStatement();
    
    shared_ptr<ASTNode> parseVariableDeclaration();
    shared_ptr<ASTNode> parseVariableAssignment();
    shared_ptr<ASTNode> parseConditional();
    shared_ptr<ASTNode> parseBlock();
    
    bool matchTokens(vector<TokenKind> expectedKinds);
    bool reachedEnd();
    bool checkToken(TokenKind expectedKind);
    void moveForward();
    Token previousToken();
    void consumeToken(TokenKind expectedKind, string errorMessage);
    
};

#endif
