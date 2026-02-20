#include "Head.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

void HeadCommand::execute(std::istringstream& iss) {
    std::string token;
    std::vector<std::string> options;  // sada možemo imati više opcija
    std::vector<std::string> args;

    // Parsiraj sve argumente i opcije
    while (iss >> token) {
        if (token.size() > 1 && token[0] == '-') {
            options.push_back(token);
        }
        else {
            args.push_back(token);
        }
    }

    // --- Obrada poznatih opcija ---
    bool reversFlag = false;
    int n = 10;
    for (auto& opt : options) {
        if (opt.rfind("-n", 0) == 0) {
            std::string numStr = opt.substr(2);
            if (numStr.empty() && !args.empty()) {
                numStr = args[0];
                args.erase(args.begin());
            }
            if (!numStr.empty()) {
                try {
                    n = std::stoi(numStr);
                }
                catch (...) {
                    std::cerr << "Error: invalid number for -n option\n";
                    return;
                }
            }
        }
        
        if (opt == "-r") 
        {
            reversFlag = true;
        }
    }

    // --- Čitanje linija ---
    std::vector<std::string> lines;
    std::string filename;
    if (!args.empty()) filename = args[0];

    if (!filename.empty()) {
        std::ifstream file(filename);
        if (!file) {
            std::cerr << "Error: cannot open file " << filename << "\n";
            return;
        }
        std::string line;
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
    }
    else {
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line == "EOF") break;
            lines.push_back(line);
        }
    }

    // --- Ispis samo prvih n linija ---
    for (int i = 0; i < n && i < (int)lines.size(); i++) {

        if (reversFlag) {
            std::reverse(lines[i].begin(), lines[i].end());
        }
        std::cout << lines[i] << "\n";
    }
}