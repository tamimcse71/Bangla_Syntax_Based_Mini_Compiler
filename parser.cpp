#include "lexer.cpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>

class Parser {
private:
    Lexer lexer;
    Token currentToken;
    std::unordered_map<std::string, std::string> variableMap;
    int varCounter = 0;

    std::string getUniqueVarName(const std::string& bengaliName) {
        if (variableMap.find(bengaliName) == variableMap.end()) {
            variableMap[bengaliName] = "var_" + std::to_string(++varCounter);
        }
        return variableMap[bengaliName];
    }

    void advance() {
        currentToken = lexer.getNextToken();
    }

    void expect(TokenType type) {
        if (currentToken.type != type) {
            throw std::runtime_error("Expected token type " + std::to_string(type) + 
                                   " but got " + std::to_string(currentToken.type));
        }
        advance();
    }

    void expectSemicolon() {
        if (currentToken.type != SEMICOLON) {
            throw std::runtime_error("Expected semicolon after statement");
        }
        advance();
    }

    std::string parseExpression() {
        std::ostringstream expr;
        bool needSpace = false;

        while (currentToken.type != SEMICOLON && currentToken.type != END_OF_FILE) {
            if (currentToken.type == NUMBER) {
                if (needSpace) expr << " ";
                expr << currentToken.value;
                needSpace = true;
            } else if (currentToken.type == IDENTIFIER) {
                if (needSpace) expr << " ";
                expr << getUniqueVarName(currentToken.value);
                needSpace = true;
            } else if (currentToken.type == OPERATOR) {
                if (currentToken.value == "(" || currentToken.value == ")") {
                    expr << currentToken.value;
                    needSpace = false;
                } else {
                    if (needSpace) expr << " ";
                    expr << currentToken.value;
                    needSpace = true;
                }
            } else {
                throw std::runtime_error("Unexpected token in expression: " + currentToken.value);
            }
            advance();
        }
        return expr.str();
    }

public:
    Parser(const std::string& source) : lexer(source) {
        advance();
    }

    std::string parse() {
        std::ostringstream cppCode;
        cppCode << "#include <iostream>\n#include <string>\n";
        cppCode << "using namespace std;\n\n";
        cppCode << "int main() {\n";

        try {
            while (currentToken.type != END_OF_FILE) {
                if (currentToken.type == KEYWORD && currentToken.value == "মূল") {
                    advance();
                    expect(OPERATOR); // (
                    expect(OPERATOR); // )
                    expect(OPERATOR); // {
                } else if (currentToken.type == KEYWORD && currentToken.value == "নিন") {
                    advance();
                    if (currentToken.type == IDENTIFIER) {
                        std::string bengaliName = currentToken.value;
                        std::string varName = getUniqueVarName(bengaliName);
                        cppCode << "    int " << varName << ";\n";
                        cppCode << "    cin >> " << varName << ";\n";
                        advance();
                        expectSemicolon();
                    } else {
                        throw std::runtime_error("Expected identifier after নিন");
                    }
                } else if (currentToken.type == KEYWORD && currentToken.value == "প্রিন্ট") {
                    advance();
                    cppCode << "    cout << ";
                    cppCode << parseExpression();
                    expectSemicolon();
                    cppCode << " << endl;\n";
                } else if (currentToken.type == OPERATOR && currentToken.value == "}") {
                    advance();
                    break;
                } else {
                    throw std::runtime_error("Unexpected token: " + currentToken.value);
                }
            }
        } catch (const std::exception& e) {
            throw std::runtime_error(std::string("Parsing error: ") + e.what());
        }

        cppCode << "    return 0;\n}\n";
        return cppCode.str();
    }
};