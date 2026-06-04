#include "parser.h"
#include "lexer.h"

#include<iostream>
#include<algorithm>
#include<sstream>

using namespace std;

map<string, int> VariableNode::memoryMap;

int VariableNode::memoryIndex = 1;

NumberNode::NumberNode(int numberData)
:numberData(numberData){}

void NumberNode::generateCode(ostream& out){
    out<< "ldi A " << numberData << endl;
    cout<< "loading number into A" << endl;
}

void NumberNode::generateLeft(ostream& out){
    out<< "ldi A "<< numberData<<endl;
}

void NumberNode::generateRight(ostream& out){
    out<< "ldi B "<< numberData<<endl;
}

VariableNode:: VariableNode(string variableData)
: variableData(variableData){
    if(memoryMap.find(variableData) == memoryMap.end()){
        memoryMap[variableData] = memoryIndex++;
    }
    address = memoryMap[variableData];
}

void VariableNode::generateCode(ostream& out){
    cout<< "storing variable in memory" << endl;
    out<<"mov M A " << memoryMap[variableData] << endl;
}

void VariableNode::generateLeft(ostream& out){
    out<< "mov A M " << memoryMap[variableData]<<endl;
}

void VariableNode::generateRight(ostream& out){
    out<< "mov B M "<< memoryMap[variableData]<<endl;
}

BinaryExpression::BinaryExpression(shared_ptr<ASTNode> leftSide, char operationType, shared_ptr<ASTNode>rightSide)
:leftSide(leftSide), operationType(operationType), rightSide(rightSide){}

void BinaryExpression::generateCode(ostream& out){
    cout<< "generating binary operation" << endl;
    
    leftSide->generateLeft(out);
    rightSide->generateRight(out);
    
    switch(operationType){
        case '+': 
            out<< "add" <<endl;
            break;
            
        case '-':
            out<< "sub" <<endl;
            break;
            
        case '#':
            out<< "cmp" <<endl;
            break;
        
        default:
            throw runtime_error("unsupported operator");
    }
}

VariableDeclaration::VariableDeclaration(string variableName, shared_ptr<ASTNode> expressionValue)
: variableName(variableName), expressionValue(expressionValue){
    if(memoryMap.find(variableName) == memoryMap.end()){
        memoryMap[variableName] = memoryIndex++;
    }
}

void VariableDeclaration::generateCode(ostream& out){
    expressionValue->generateCode(out);
    cout<<"saving variable value" << endl;
    out<< "mov M A "<<memoryMap[variableName] <<endl;
}

IfStatement::IfStatement(shared_ptr<ASTNode> conditionNode, shared_ptr<ASTNode> ifBranch, shared_ptr<ASTNode> elseBranch)
: conditionNode(conditionNode), ifBranch(ifBranch), elseBranch(elseBranch){}

// void IfStatement::generateCode(ostream& out){
//     conditionNode->generateCode(out);
//     out<< "jnz %ELSE_LABEL" <<endl;
    
//     ifBranch->generateCode(out);
//     out<< "jmp %END_IF" <<endl;
//     out<< "ELSE_LABEL:" <<endl;
    
//     if(elseBranch){
//         elseBranch->generateCode(out);
//     }
    
//     out<<"END_IF:" <<endl;
// }

void IfStatement::generateCode(ostream& out){
    static int labelCounter = 0;

    int currentLabel = labelCounter++;

    string elseLabel = "ELSE_" + to_string(currentLabel);
    string endLabel  = "END_IF_" + to_string(currentLabel);

    conditionNode->generateCode(out);

    out << "jnz %" << elseLabel << endl;

    ifBranch->generateCode(out);

    out << "jmp %" << endLabel << endl;

    out << elseLabel << ":" << endl;

    if(elseBranch){
        elseBranch->generateCode(out);
    }

    out << endLabel << ":" << endl;
}

void BlockStatement::addStatement(shared_ptr<ASTNode> statement){
    statementList.push_back(statement);
}

void BlockStatement::generateCode(ostream& out){
    cout<< "starting block code generation" <<endl;
    
    for(auto stmt: statementList){
        stmt->generateCode(out);
    }
    
    cout<<"finish block generation" <<endl;
}

Parser::Parser(vector<Token>& tokenList)
: tokenList(tokenList), currentToken(0){
    cout<< "parser initiated" <<endl;
}


shared_ptr<ASTNode> Parser::parseProgram(){
    shared_ptr<BlockStatement> rootNode = make_shared<BlockStatement>();
    
    while(!reachedEnd()){
        rootNode->addStatement(parseStatement());
    }
    return rootNode;
}

shared_ptr<ASTNode> Parser:: parseStatement(){
    if(matchTokens({TokenKind::KW_INT})){
        return parseVariableDeclaration();
    }
    else if(matchTokens({TokenKind::KW_IF})){
        return parseConditional();
    }
    else if(matchTokens({TokenKind::IDENTIFIER})){
        return parseVariableAssignment();
    }
    
    return parseExpressionStatement();
}

shared_ptr<ASTNode> Parser::parseVariableAssignment(){
    string variableName = previousToken().lexeme;
    if(VariableNode::memoryMap.find(variableName) == VariableNode::memoryMap.end()){
        throw runtime_error("variable not declared");
    }
    
    consumeToken(TokenKind::EQUAL_SIGN, "expected '='");
    shared_ptr<ASTNode> exprValue = parseExpression();
    
    consumeToken(TokenKind::SEMICOLON, "expected ';'");
    
    return make_shared<VariableDeclaration>(variableName, exprValue);
}

shared_ptr<ASTNode> Parser::parseVariableDeclaration(){
    consumeToken(TokenKind::IDENTIFIER, "expected identifier");
    
    string variableName = previousToken().lexeme;
    if(VariableNode::memoryMap.find(variableName) != VariableNode::memoryMap.end()){
        throw runtime_error("variable already declared");
    }
    
    shared_ptr<ASTNode> initialValue = NULL;
    if(matchTokens({TokenKind::EQUAL_SIGN})){
        initialValue = parseExpression();
    }else{
        consumeToken(TokenKind::SEMICOLON, "expected ';'");
        
        return make_shared<VariableNode>(variableName);
    }
    
    consumeToken(TokenKind::SEMICOLON, "expected ';'");
    return make_shared<VariableDeclaration>(variableName, initialValue);
}

shared_ptr<ASTNode>Parser::parseConditional(){
    consumeToken(TokenKind::LEFT_PAREN, "expected '('");
    shared_ptr<ASTNode> conditionExpr = parseExpression();
    
    consumeToken(TokenKind::RIGHT_PAREN, "expected ')'");
    shared_ptr<ASTNode> thenBlock = parseBlock();
    shared_ptr<ASTNode> elseBlock = NULL;
    
    if(matchTokens({TokenKind::KW_ELSE})){
        elseBlock = parseBlock();
    }
    
    return make_shared<IfStatement>(conditionExpr, thenBlock, elseBlock);
}

shared_ptr<ASTNode>Parser:: parseBlock(){
    if(matchTokens({TokenKind::LEFT_BRACE})){
        shared_ptr<BlockStatement> block = make_shared<BlockStatement>();
        
        while(!checkToken(TokenKind::RIGHT_BRACE) && !reachedEnd()){
            block->addStatement(parseStatement());
        }
        
        consumeToken(TokenKind::RIGHT_BRACE, "expected '}'");
        
        return block;
    }
    
    return parseStatement();
}

shared_ptr<ASTNode>Parser:: parseExpressionStatement(){
    shared_ptr<ASTNode> expr = parseExpression();
    consumeToken(TokenKind::SEMICOLON, "expected ';'");
    return expr;
}

shared_ptr<ASTNode>Parser:: parseExpression(){
    shared_ptr<ASTNode> leftNode = parsePrimary();
    
    while(matchTokens({TokenKind::PLUS, TokenKind::MINUS, TokenKind::DOUBLE_EQUAL})){
        char currentOperator = previousToken().lexeme[0];
        shared_ptr<ASTNode> rightNode = parsePrimary();
        
        leftNode = make_shared<BinaryExpression>(leftNode, currentOperator, rightNode);
    }
    return leftNode;
}

shared_ptr<ASTNode>Parser::parsePrimary(){
    if(matchTokens({TokenKind::NUMBER})){
        return make_shared<NumberNode>(stoi(previousToken().lexeme));
    }
    else if(matchTokens({TokenKind::IDENTIFIER})){
        return make_shared<VariableNode>(previousToken().lexeme);
    }
    else if(matchTokens({TokenKind::LEFT_PAREN})){
        shared_ptr<ASTNode> expr = parseExpression();
        consumeToken(TokenKind::RIGHT_PAREN, "expected ')'");
        
        return expr;
    }
    
    throw runtime_error("unexpected token");
}

bool Parser::matchTokens(vector<TokenKind> expectedKinds){
    auto matchedToken = find_if(expectedKinds.begin(), expectedKinds.end(), [&](TokenKind type){
        return type == tokenList[currentToken].kind;
    });
    
    if(matchedToken != expectedKinds.end()){
        currentToken++;
        return true;
    }
    
    return false;
}

bool Parser::reachedEnd(){
    return currentToken >= tokenList.size() || tokenList[currentToken].kind == TokenKind::END_TOKEN;
}

bool Parser::checkToken(TokenKind expectedKind){
    if(reachedEnd()){
        return false;
    }
    
    return tokenList[currentToken].kind == expectedKind;
}

Token Parser::previousToken(){
    return tokenList[currentToken-1];
}

void Parser::moveForward(){
    if(!reachedEnd()){
        currentToken++;
        return;
    }
    
    cout<<"token stream ended" <<endl;
}

void Parser::consumeToken(TokenKind expectedKind, string errorMessage){
    if(checkToken(expectedKind)){
        moveForward();
    }
    else{
        cout<< errorMessage<<endl;
        throw runtime_error("wrong token found");
    }
}








