#include "Batch.h"
#include "Interpreter.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

BatchCommand::BatchCommand(Interpreter& i) : interpreter(i) {}

void BatchCommand::execute(std::istringstream& iss) {
    std::string token;
    std::string option;
    std::vector<std::string> args;

    // --- Parsiraj
    while (iss >> token) {
        if (token.size() > 1 && token[0] == '-' && option.empty()) {
            option = token; 
        }
        else {
            args.push_back(token);
        }
    }

    if (!option.empty()) {
        
        // if (option == "-x") { std::cout << "Batch X mode\n"; }
    
        std::cout << "[Batch opcija detektovana: " << option << "]\n";
    }

    // --- čitaj iz standardnog ulaza) ---
    if (args.empty()) {
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line == "EOF") break;
            interpreter.runLine(line);
        }
        return;
    }

    std::string filename = args[0];
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error: cannot open batch file " << filename << "\n";
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        interpreter.runLine(line);
    }
}
