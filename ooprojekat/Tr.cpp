#include "Tr.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <sys/stat.h>
#include <iomanip>

bool fileExists(const std::string& name) {
    struct stat buffer;
    return (stat(name.c_str(), &buffer) == 0);
}

void TrCommand::execute(std::istringstream& iss) {
    std::string token;
    std::string option;
    std::vector<std::string> args;

    // --- Parsiranje argumenata i opcija ---
    while (iss >> std::quoted(token)) {
        if (token.size() > 1 && token[0] == '-' && option.empty()) {
            option = token; // zapamti prvu opciju
        }
        else {
            args.push_back(token);
        }
    }

    
    if (!option.empty()) {
        // Primer: if (option == "-r") { std::cout << "[Tr opcija: -r]\n"; }
        // Za sad samo ispis da znamo da detektuje:
        // std::cout << "[Tr opcija detektovana: " << option << "]\n";
    }

    // --- Validacija argumenata ---
    if (args.empty()) {
        std::cerr << "Usage: tr [inputFile] \"what\" [\"with\"]\n";
        return;
    }

    std::string arg1 = args[0]; // fajl ili prvi string
    std::string arg2, arg3;
    if (args.size() >= 2) arg2 = args[1];
    if (args.size() >= 3) arg3 = args[2];

    std::string text;

    // --- Ako postoji fajl ---
    if (fileExists(arg1)) {
        std::ifstream file(arg1);
        if (!file) {
            std::cerr << "Error: cannot open file " << arg1 << "\n";
            return;
        }
        std::ostringstream buf;
        buf << file.rdbuf();
        text = buf.str();
    }
    else {
        // --- Čitanje sa stdin ---
        std::ostringstream buf;
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line == "EOF") break;
            buf << line << "\n";
        }
        text = buf.str();
    }

    // --- ZAMENA ILI BRISANJE ---
    if (!arg2.empty() && !arg3.empty()) {
        size_t pos;
        while ((pos = text.find(arg2)) != std::string::npos)
            text.replace(pos, arg2.size(), arg3);
    }
    else if (!arg2.empty()) {
        size_t pos;
        while ((pos = text.find(arg2)) != std::string::npos)
            text.erase(pos, arg2.size());
    }

    // --- Ispis rezultata ---
    std::cout << text;

    // dodatno
    if (option == "-x") {}
}
