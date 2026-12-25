#include "parser.cpp"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <locale>
#include <codecvt>
#include <sstream>
#include <cstring>

std::string readFileContents(const std::string& filename) {
    try {
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + filename);
        }

        std::string content;
        file.seekg(0, std::ios::end);
        content.resize(file.tellg());
        file.seekg(0, std::ios::beg);
        file.read(&content[0], content.size());
        file.close();

        const unsigned char UTF8_BOM[3] = { 0xEF, 0xBB, 0xBF };
        if (content.length() >= 3 && memcmp(content.c_str(), UTF8_BOM, 3) == 0) {
            content.erase(0, 3);
        }

        return content;
    }
    catch (const std::exception& e) {
        throw std::runtime_error("Error reading file: " + std::string(e.what()));
    }
}

void compileBanglaCode(const std::string& inputFileName) {
    try {
        std::string banglaCode = readFileContents(inputFileName);
        Parser parser(banglaCode);
        std::string cppCode = parser.parse();

        std::string cppFileName = "temp_output.cpp";
        std::string exeFileName = "temp_output.exe";
        
        std::ofstream cppFile(cppFileName);
        if (!cppFile.is_open()) {
            throw std::runtime_error("Could not create temporary C++ file");
        }
        cppFile << cppCode;
        cppFile.close();

        std::string compileCommand = "g++ -o " + exeFileName + " " + cppFileName;
        int compileResult = std::system(compileCommand.c_str());
        
        if (compileResult != 0) {
            std::remove(cppFileName.c_str());
            throw std::runtime_error("C++ compilation failed");
        }

        std::string runCommand = ".\\" + exeFileName;
        int runResult = std::system(runCommand.c_str());

        std::remove(cppFileName.c_str());
        std::remove(exeFileName.c_str());

        if (runResult != 0) {
            throw std::runtime_error("Program execution failed");
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        exit(1);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: bangla <filename.bn>\n";
        return 1;
    }

    std::string inputFileName = argv[1];
    compileBanglaCode(inputFileName);
    return 0;
}