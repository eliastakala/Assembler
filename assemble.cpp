#include <iostream>
#include <fstream>
#include <string>
#include <bitset>
#include <typeinfo>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Parser {
    public:
        string assemblyText;
        ifstream myFile;
        string currentLine;

        Parser(const string& path) : myFile(path) {}

        bool hasMoreLines() {
            return myFile.peek() != EOF;
        }

        void advance() {
            getline(myFile, currentLine);
            if (currentLine[0] == '/' && currentLine[1] == '/') {
                advance();
            }
            string cleaned;
            for (char c : currentLine) {
                if (c != ' ') {
                    cleaned += c;
                }
            }
            currentLine = cleaned;
            if (currentLine.empty()) {
                advance();
            }
        }

        string instructionType() {
            string instructionType = "C_INSTRUCTION";
            char firstChar = currentLine.front();
            if (firstChar == '@') {
                instructionType = "A_INSTRUCTION";
            }
            if (firstChar == '(') {
                instructionType = "L_INSTRUCTION";
            }
            //  if (currentLine.find('=') != std::string::npos) {
            //     instructionType = "C_INSTRUCTION";
            // }
            return instructionType;
        }

        string symbol(string instruction) {
            int i = 0;
            if(instruction[i] == '(' || instruction[i] == ')' || instruction[i] == '@')
            {
                instruction.erase(i,1);
            } else {
                i++;
            }
            return instruction;
        }

        string dest(string instruction) {
            size_t pos = instruction.find("=");
            if  (pos != std::string::npos) {
                string dest_part = instruction.substr(0, pos);
                return dest_part;
            } else {
                return "";
            }
        }

        string comp(string instruction) {
            size_t pos = instruction.find("=");
            if (pos != std::string::npos) {
                pos = pos + 1; 
            } else {
                pos = 0;
            }
            size_t jumpPos = instruction.find(";");
            if (jumpPos != std::string::npos) {
                return instruction.substr(pos, jumpPos - pos);
            } 
            return instruction.substr(pos);
        }

        string jump(string instruction) {
            size_t pos = instruction.find(";");
            if (pos != std::string::npos) {
                string jump_part = instruction.substr(pos + 1);
                return jump_part;
            }
            return "";
        }
};

class Code {

    const std::unordered_map<std::string, std::string> jumpTable = {
        {"JGT", "001"},
        {"JEQ", "010"},
        {"JGE", "011"},
        {"JLT", "100"},
        {"JNE", "101"},
        {"JLE", "110"},
        {"JMP", "111"},
    };

    const std::unordered_map<std::string, std::string> destTable = {
        {"M", "001"},
        {"D", "010"},
        {"DM", "011"},
        {"A", "100"},
        {"AM", "101"},
        {"AD", "110"},
        {"ADM", "111"},
    };

    const std::unordered_map<std::string, std::string> compTable = {
        {"0", "0101010"},
        {"1", "0111111"},
        {"-1", "0111010"},
        {"D", "0001100"},
        {"A", "0110000"},
        {"!D", "0001101"},
        {"!A", "0110001"},
        {"-D", "0001111"},
        {"-A", "0110011"},
        {"D+1", "0011111"},
        {"A+1", "0110111"},
        {"D-1", "0001110"},
        {"A-1", "0110010"},
        {"D+A", "0000010"},
        {"D-A", "0010011"},
        {"A-D", "0000111"},
        {"D&A", "0000000"},
        {"D|A", "0010101"},
        {"M", "1110000"},
        {"!M", "1110001"},
        {"-M", "1110011"},
        {"M+1", "1110111"},
        {"M-1", "1110010"},
        {"D+M", "1000010"},
        {"D-M", "1010011"},
        {"M-D", "1000111"},
        {"D&M", "1000000"},
        {"D|M", "1010101"},
    };

    public:

        string dest(string instruction) {
            if (!instruction.empty()) {
                string destString = destTable.at(instruction);
                return destString;
            }
            return "000";
        }

        string comp(string instruction) {
            if (!instruction.empty()) {
                string compString = compTable.at(instruction);
                return compString;
            }
            return "";
        }

        string jump(string instruction) {
            if (!instruction.empty()) {
                string jumpString = jumpTable.at(instruction);
                return jumpString;
            }
            return "000";
        }
};

class Assembler {
    public:
        
        string myPath;
        ofstream WriteFile{"output.hack"};

        Assembler(const string& path) : myPath(path) {}

        Parser p{myPath};
        Code c;

        const std::unordered_map<string, int> symbolTable;

        void buildMap() {
            int i=0;
            while (p.hasMoreLines()) {
                p.advance();
                string current = p.currentLine;
                string instructionType = p.instructionType();
                if (instructionType == "L_INSTRUCTION" || instructionType == "A_INSTRUCTION") {
                    current = p.symbol(current);
                }
                if (instructionType == "C_INSTRUCTION") {
                    string pComp = p.comp(current);
                    string pDest = p.dest(current);
                    string pJump = p.jump(current);
                    string cComp = c.comp(pComp);
                    string cDest = c.dest(pDest);
                    string cJump = "000";
                    if (!pJump.empty()) {
                        cJump = c.jump(pJump);
                    }

                    string binaryString = "111" + cComp + cDest + cJump;
                    WriteFile << binaryString << "\n";
                } else {
                    int number = std::stoi(current);
                    string binaryString = std::bitset<16>(number).to_string();
                    WriteFile << binaryString << "\n";
                }
            }
        }

        void assemble() {
            while (p.hasMoreLines()) {
                p.advance();
                string current = p.currentLine;
                string instructionType = p.instructionType();
                if (instructionType == "L_INSTRUCTION" || instructionType == "A_INSTRUCTION") {
                    current = p.symbol(current);
                }
                if (instructionType == "C_INSTRUCTION") {
                    string pComp = p.comp(current);
                    string pDest = p.dest(current);
                    string pJump = p.jump(current);
                    string cComp = c.comp(pComp);
                    string cDest = c.dest(pDest);
                    string cJump = "000";
                    if (!pJump.empty()) {
                        cJump = c.jump(pJump);
                    }

                    string binaryString = "111" + cComp + cDest + cJump;
                    WriteFile << binaryString << "\n";
                } else {
                    int number = std::stoi(current);
                    string binaryString = std::bitset<16>(number).to_string();
                    WriteFile << binaryString << "\n";
                }
            }
            p.myFile.close();
            WriteFile.close();
        }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Insert path argument\n";
        return 1;
    }
    Assembler a(argv[1]);
    a.assemble();
    cout << "Debug: assembly finished!\n";
    return 0;
};
