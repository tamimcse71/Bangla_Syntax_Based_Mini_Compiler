#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <codecvt>

enum TokenType {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    OPERATOR,
    SEMICOLON,
    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
private:
    std::string source;
    size_t position;
    std::unordered_map<std::string, TokenType> keywords;
    std::unordered_map<std::string, std::string> bengaliNumerals;

    void initKeywords() {
        keywords["মূল"] = KEYWORD;
        keywords["নিন"] = KEYWORD;
        keywords["প্রিন্ট"] = KEYWORD;
    }

    void initBengaliNumerals() {
        bengaliNumerals["০"] = "0";
        bengaliNumerals["১"] = "1";
        bengaliNumerals["২"] = "2";
        bengaliNumerals["৩"] = "3";
        bengaliNumerals["৪"] = "4";
        bengaliNumerals["৫"] = "5";
        bengaliNumerals["৬"] = "6";
        bengaliNumerals["৭"] = "7";
        bengaliNumerals["৮"] = "8";
        bengaliNumerals["৯"] = "9";
    }

    bool isBengaliNumeral(const std::string& str) {
        return bengaliNumerals.find(str) != bengaliNumerals.end();
    }

    std::string convertBengaliNumber(const std::string& bengaliNum) {
        std::string result;
        std::string currentChar;
        size_t pos = 0;
        
        while (pos < bengaliNum.length()) {
            size_t charLen = getBanglaCharLength(static_cast<unsigned char>(bengaliNum[pos]));
            if (pos + charLen > bengaliNum.length()) break;
            
            currentChar = bengaliNum.substr(pos, charLen);
            if (bengaliNumerals.find(currentChar) != bengaliNumerals.end()) {
                result += bengaliNumerals[currentChar];
            }
            pos += charLen;
        }
        return result;
    }

    bool isBanglaCharStart(unsigned char c) {
        return (c >= 0xE0 && c <= 0xE7);
    }

    size_t getBanglaCharLength(unsigned char c) {
        if (c < 0x80) return 1;
        if ((c & 0xE0) == 0xC0) return 2;
        if ((c & 0xF0) == 0xE0) return 3;
        if ((c & 0xF8) == 0xF0) return 4;
        return 1;
    }

    std::string getNextChar() {
        if (position >= source.length()) return "";
        
        unsigned char c = static_cast<unsigned char>(source[position]);
        size_t charLen = getBanglaCharLength(c);
        
        if (position + charLen > source.length()) {
            throw std::runtime_error("Invalid UTF-8 sequence");
        }

        std::string result = source.substr(position, charLen);
        position += charLen;
        return result;
    }

public:
    Lexer(const std::string& src) : source(src), position(0) {
        initKeywords();
        initBengaliNumerals();
    }

    Token getNextToken() {
        while (position < source.length() && std::isspace(static_cast<unsigned char>(source[position]))) {
            position++;
        }

        if (position >= source.length()) {
            return {END_OF_FILE, ""};
        }

        unsigned char c = static_cast<unsigned char>(source[position]);

        if (c < 0x80) {  // ASCII characters
            if (c == '+' || c == '-' || c == '*' || c == '/' || 
                c == '(' || c == ')' || c == '{' || c == '}') {
                position++;
                return {OPERATOR, std::string(1, c)};
            }
            if (c == ';') {
                position++;
                return {SEMICOLON, ";"};
            }
            if (std::isdigit(c)) {
                std::string num;
                while (position < source.length() && std::isdigit(static_cast<unsigned char>(source[position]))) {
                    num += source[position++];
                }
                return {NUMBER, num};
            }
        }

        if (isBanglaCharStart(c)) {
            std::string word;
            std::string nextChar;
            
            while (position < source.length() && 
                   (isBanglaCharStart(static_cast<unsigned char>(source[position])) || 
                    static_cast<unsigned char>(source[position]) == 0xE0)) {
                nextChar = getNextChar();
                if (nextChar.empty()) break;
                word += nextChar;
            }

            // Check if it's a Bengali number
            bool allNumerals = true;
            std::string temp;
            size_t pos = 0;
            
            while (pos < word.length()) {
                size_t charLen = getBanglaCharLength(static_cast<unsigned char>(word[pos]));
                if (pos + charLen > word.length()) {
                    allNumerals = false;
                    break;
                }
                
                temp = word.substr(pos, charLen);
                if (!isBengaliNumeral(temp)) {
                    allNumerals = false;
                    break;
                }
                pos += charLen;
            }

            if (allNumerals) {
                return {NUMBER, convertBengaliNumber(word)};
            }

            // Check if it's a keyword
            if (keywords.find(word) != keywords.end()) {
                return {keywords[word], word};
            }

            return {IDENTIFIER, word};
        }

        throw std::runtime_error("Unexpected character at position " + std::to_string(position));
    }
};