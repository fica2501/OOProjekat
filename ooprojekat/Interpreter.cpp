#include "Interpreter.h"
#include "Batch.h"
#include "Head.h"
#include "Tr.h"
#include "Truncate.h"
#include "Wc.h"
#include "Command.h"
#include "Echo.h"
#include "Time.h"
#include "Date.h"
#include "Touch.h"
#include "Rm.h"
#include "Prompt.h"

#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>

Interpreter::Interpreter() : prompt("$") {}

void Interpreter::run() {
    std::string line;
    while (true) {
        std::cout << prompt << " ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;
        if (line == "exit") break;
        runLine(line);
    }
}

void Interpreter::runLine(const std::string& lineInput) {
    std::string line = lineInput;
    if (line.empty()) return;

    // piep
    if (line.find('|') != std::string::npos) {
        std::vector<std::string> parts;
        std::stringstream ss(line);
        std::string segment;
        while (std::getline(ss, segment, '|')) {
            if (!segment.empty() && segment[0] == ' ')
                segment.erase(0, 1);
            parts.push_back(segment);
        }

        std::string inputData;
        for (size_t i = 0; i < parts.size(); i++) {
            std::istringstream iss(parts[i]);
            std::string cmdName;
            iss >> cmdName;

            // <>
            std::string restOfLine;
            std::getline(iss, restOfLine);
            if (!restOfLine.empty() && restOfLine[0] == ' ')
                restOfLine.erase(0, 1);

            std::string inputFile, outputFile;
            bool append = false;
            std::ostringstream cmdBuffer;
            std::string token;
            std::istringstream tmp(restOfLine);
            while (tmp >> token) {
                if (token == "<") tmp >> inputFile;
                else if (token == ">") { tmp >> outputFile; append = false; }
                else if (token == ">>") { tmp >> outputFile; append = true; }
                else if (token[0] == '<') inputFile = token.substr(1);
                else if (token.rfind(">>", 0) == 0) { outputFile = token.substr(2); append = true; }
                else if (token[0] == '>') { outputFile = token.substr(1); append = false; }
                else {
                    if (token.size() >= 2 && token.front() == '"' && token.back() == '"')
                        token = token.substr(1, token.size() - 2);
                    cmdBuffer << token << " ";
                }
            }

            std::istringstream cmdArgs(cmdBuffer.str());

            Command* cmd = nullptr;
            if (cmdName == "echo") cmd = new EchoCommand();
            else if (cmdName == "time") cmd = new TimeCommand();
            else if (cmdName == "date") cmd = new DateCommand();
            else if (cmdName == "wc") cmd = new WcCommand();
            else if (cmdName == "tr") cmd = new TrCommand();
            else if (cmdName == "head") cmd = new HeadCommand();
            else if (cmdName == "truncate") cmd = new TruncateCommand();
            else if (cmdName == "rm") cmd = new RmCommand();
            else if (cmdName == "touch") cmd = new TouchCommand();
            else if (cmdName == "prompt") cmd = new PromptCommand(getPromptRef());
            else if (cmdName == "batch") cmd = new BatchCommand(*this);
            else std::cerr << "Unknown command in pipe: " << cmdName << "\n";

            if (cmd) {
                
                std::streambuf* oldCin = std::cin.rdbuf();
                std::streambuf* oldCout = std::cout.rdbuf();
                std::ifstream inFile;
                std::ofstream outFile;


                std::istringstream prevInput(inputData);
                if (i > 0 && inputFile.empty()) {
                    std::cin.rdbuf(prevInput.rdbuf());
                }
                if (!inputFile.empty()) {
                    inFile.open(inputFile);
                    if (!inFile) {
                        std::cerr << "Error: cannot open input file " << inputFile << "\n";
                        delete cmd;
                        continue;
                    }
                    std::cin.rdbuf(inFile.rdbuf());
                }

                std::ostringstream buffer;
                if (i < parts.size() - 1 && outputFile.empty()) {
                    std::cout.rdbuf(buffer.rdbuf());
                }
                if (!outputFile.empty()) {
                    if (append) outFile.open(outputFile, std::ios::app);
                    else outFile.open(outputFile);
                    if (!outFile) {
                        std::cerr << "Error: cannot open output file " << outputFile << "\n";
                        delete cmd;
                        continue;
                    }
                    std::cout.rdbuf(outFile.rdbuf());
                }

                cmd->execute(cmdArgs);

                std::cin.rdbuf(oldCin);
                std::cout.rdbuf(oldCout);

                if (i < parts.size() - 1 && outputFile.empty()) {
                    inputData = buffer.str();
                }

                delete cmd;
            }
        }
        return;
    }

    // pipe BEZ
    std::istringstream iss(line);
    std::string command;
    iss >> command;
    if (command == "exit") return;

    std::string restOfLine;
    std::getline(iss, restOfLine);
    if (!restOfLine.empty() && restOfLine[0] == ' ')
        restOfLine.erase(0, 1);

    std::string inputFile, outputFile;
    bool append = false;
    std::ostringstream cmdBuffer;
    std::string token;
    std::istringstream tmp(restOfLine);
    while (tmp >> token) {
        if (token == "<") tmp >> inputFile;
        else if (token == ">") { tmp >> outputFile; append = false; }
        else if (token == ">>") { tmp >> outputFile; append = true; }
        else if (token[0] == '<') inputFile = token.substr(1);
        else if (token.rfind(">>", 0) == 0) { outputFile = token.substr(2); append = true; }
        else if (token[0] == '>') { outputFile = token.substr(1); append = false; }
        else {
            if (token.size() >= 2 && token.front() == '"' && token.back() == '"')
                token = token.substr(1, token.size() - 2);
            cmdBuffer << token << " ";
        }
    }

    std::istringstream cmdArgs(cmdBuffer.str());

    Command* cmd = nullptr;
    if (command == "echo") cmd = new EchoCommand();
    else if (command == "time") cmd = new TimeCommand();
    else if (command == "date") cmd = new DateCommand();
    else if (command == "touch") cmd = new TouchCommand();
    else if (command == "rm") cmd = new RmCommand();
    else if (command == "wc") cmd = new WcCommand();
    else if (command == "truncate") cmd = new TruncateCommand();
    else if (command == "tr") cmd = new TrCommand();
    else if (command == "head") cmd = new HeadCommand();
    else if (command == "prompt") cmd = new PromptCommand(getPromptRef());
    else if (command == "batch") cmd = new BatchCommand(*this);
    else std::cerr << "Unknown command: " << command << "\n";

    if (cmd) {
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::ifstream inFile;
        std::ofstream outFile;

        if (!inputFile.empty()) {
            inFile.open(inputFile);
            if (!inFile) {
                std::cerr << "Error: cannot open input file " << inputFile << "\n";
                delete cmd;
                return;
            }
            std::cin.rdbuf(inFile.rdbuf());
        }

        if (!outputFile.empty()) {
            if (append) outFile.open(outputFile, std::ios::app);
            else outFile.open(outputFile);
            if (!outFile) {
                std::cerr << "Error: cannot open output file " << outputFile << "\n";
                delete cmd;
                return;
            }
            std::cout.rdbuf(outFile.rdbuf());
        }

        cmd->execute(cmdArgs);

        std::cin.rdbuf(cinBuf);
        std::cout.rdbuf(coutBuf);

        delete cmd;
    }
}
