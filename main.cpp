#include<iostream>
#include<fstream>
using namespace std;

#include<memory>

#include "lexer.h"
#include "parser.h"

void printTokenStream(vector<Token>& allTokens){
    for(Token currentToken: allTokens){
        cout<< "Lexeme : " <<currentToken.lexeme << " | Token Type : " << static_cast<int>(currentToken.kind) <<endl;
    }
}


int main(){
    ifstream inputSource("input.txt");
    ofstream outputAssembly("output.asm");
    
    if(!outputAssembly.is_open()){
        cerr<< "can't open output file" <<endl;
    }
    
    string fullSourceCode((istreambuf_iterator<char>(inputSource)), istreambuf_iterator<char>());
    
    inputSource.close();
    
    Lexer tokenScanner(fullSourceCode);
    vector<Token> tokenSequence = tokenScanner.generateTokens();
    
    printTokenStream(tokenSequence);
    
    
    cout<< "passing tokens to parser" <<endl;
    
    Parser syntaxAnalyzer(tokenSequence);
    shared_ptr<ASTNode> rootTree = syntaxAnalyzer.parseProgram();
    
    if(rootTree){
        cout<< "assembly generation started" <<endl;
        
        outputAssembly << ".text" <<endl;
        
        rootTree->generateCode(outputAssembly);
    }else{
        cerr<<"syntax analysis failed" <<endl;
    }
    
    outputAssembly << "hlt" <<endl;
    
    outputAssembly.close();
    
    cout<<"assembly written successfully" <<endl;
    
    return 0;
    
}
    
    

// #include <iostream>
// #include <string>
// #include <vector>

// #include "lexer.h"

// using namespace std;

// // Convert token enum into readable string
// string tokenToString(TokenKind kind) {

//     switch (kind) {

//         case TokenKind::KW_INT:
//             return "KW_INT";

//         case TokenKind::IDENTIFIER:
//             return "IDENTIFIER";

//         case TokenKind::ASSIGN:
//             return "ASSIGN";

//         case TokenKind::NUMBER:
//             return "NUMBER";

//         case TokenKind::PLUS:
//             return "PLUS";

//         case TokenKind::MINUS:
//             return "MINUS";

//         case TokenKind::LEFT_PAREN:
//             return "LEFT_PAREN";

//         case TokenKind::RIGHT_PAREN:
//             return "RIGHT_PAREN";

//         case TokenKind::KW_IF:
//             return "KW_IF";

//         case TokenKind::KW_ELSE:
//             return "KW_ELSE";

//         case TokenKind::DOUBLE_EQUAL:
//             return "DOUBLE_EQUAL";

//         case TokenKind::LEFT_BRACE:
//             return "LEFT_BRACE";

//         case TokenKind::RIGHT_BRACE:
//             return "RIGHT_BRACE";

//         case TokenKind::SEMICOLON:
//             return "SEMICOLON";

//         case TokenKind::EQUAL_SIGN:
//             return "EQUAL_SIGN";

//         case TokenKind::END_TOKEN:
//             return "END_TOKEN";

//         default:
//             return "UNKNOWN";
//     }
// }

// int main() {

//     // Sample source program
//     string sampleCode = R"(

//         int x = 10;

//         if (x == 10) {
//             x = x + 5;
//         }
//         else {
//             x = x - 1;
//         }

//     )";

//     // Create lexer object
//     Lexer lexicalAnalyzer(sampleCode);

//     // Generate tokens
//     vector<Token> generatedTokens =
//         lexicalAnalyzer.generateTokens();

//     for (const auto& tk : generatedTokens) {

//         cout << "Token : "
//              << tokenToString(tk.kind);

//         // Formatting output
//         if (
//             tokenToString(tk.kind).length()
//             < 10
//         ) {

//             cout << "\t\t";
//         }
//         else {

//             cout << "\t";
//         }

//         cout << "| Lexeme : "
//              << tk.lexeme
//              << endl;
//     }


//     return 0;
// }   
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
