#include "lexer.h"
#include<iostream>
#include<cctype>

using namespace std;

Lexer::Lexer(string& inputCode)
    : inputCode(inputCode), currentIndex(0){}
    
vector<Token> Lexer::generateTokens(){
    vector<Token> tokenList;
    
    while(currentIndex < inputCode.length()){
        char currentChar = inputCode[currentIndex];
        
        //ignore spaces
        if(isspace(currentChar)){
            currentIndex++;
            continue;
        }
        
        if(isalpha(currentChar)){
            string word;
            while(isalnum(currentChar)){
                word += currentChar;
                currentIndex++;
                
                if(currentIndex >= inputCode.length()){
                    break;
                }
                
                currentChar = inputCode[currentIndex];
            }
            
            if(word == "int"){
                tokenList.push_back({TokenKind::KW_INT, "int"});
            }
            else if(word == "if"){
                tokenList.push_back({TokenKind::KW_IF, "if"});
            }
            else if(word == "else"){
                tokenList.push_back({TokenKind::KW_ELSE, "else"});
            }
            else{
                tokenList.push_back({TokenKind::IDENTIFIER, word});
            }
        }
        
        //handle numbers
        else if(isdigit(currentChar)){
            string numberValue;
            
            while(isdigit(currentChar)){
                numberValue += currentChar;
                currentIndex++;
                
                if(currentIndex >= inputCode.length()){
                    break;
                }
                
                currentChar = inputCode[currentIndex];
            }
            
            tokenList.push_back({TokenKind::NUMBER, numberValue});
        }
        
        //handle operator
        else{
            switch(currentChar){
                case '=' : 
                    currentIndex++;
                    if(currentIndex < inputCode.length() && inputCode[currentIndex] == '-'){
                        tokenList.push_back({TokenKind::DOUBLE_EQUAL, "#"});
                    }
                    else{
                        tokenList.push_back({TokenKind::EQUAL_SIGN, "="});
                        
                        cout<<"assignment operator found"<<endl;
                    
                        currentIndex--;
                    }
                    
                    break;
                    
                case '+':
                    tokenList.push_back({TokenKind::PLUS, "+"});
                    break;
                    
                case '-':
                    tokenList.push_back({TokenKind::MINUS, "-"});
                    break;
                    
                case '(':
                    tokenList.push_back({TokenKind::LEFT_PAREN, "("});
                    break;
                    
                case ')':
                    tokenList.push_back({TokenKind::RIGHT_PAREN, ")"});
                    break;
                    
                case '{':
                    tokenList.push_back({TokenKind::LEFT_BRACE, "{"});
                    break;
                    
                case '}':
                    tokenList.push_back({TokenKind::RIGHT_BRACE, "}"});
                    break;
                    
                case ';':
                    tokenList.push_back({TokenKind::SEMICOLON, ";"});
                    break;
                    
                default:
                    cerr<< "invalid character"<<endl;
            }
            
            currentIndex++;
        }
        
    }
    
    tokenList.push_back({TokenKind::END_TOKEN, ""});
    
    return tokenList;
}