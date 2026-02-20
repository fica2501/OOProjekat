#include "Echo.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <string>

#ifdef _WIN32
#include <io.h>
#define isatty _isatty
#define fileno _fileno
#else
#include <unistd.h>
#endif

void EchoCommand::execute(std::istringstream& iss) {
    std::string token;
    std::string option;
   
    std::vector<std::string> args;

    while (iss >> token) {
        if (token.size() > 1 && token[0] == '-' && option.empty()) {
            option = token;
        }
        else {
            args.push_back(token);
        }
    }

    // (pipe)
    if (!isatty(fileno(stdin))) {
        std::string line;
        while (std::getline(std::cin, line)) {
            std::cout << line << "\n";
        }
        return;
    }
    // Ako postoje argumenti
    if (!args.empty()) {
        bool printedFromFile = false;
        for (size_t i = 0; i < args.size(); ++i) {
            std::ifstream file(args[i]);
            if (file) {
                printedFromFile = true;
                std::string line;
                while (std::getline(file, line)) {
                    std::cout << line << "\n";
                }
            }
            else {
                if (option == "-r") {
                    std::string revers = args[i];
                    std::reverse(revers.begin(), revers.end());
                    std::cout << revers;
                    if (i + 1 < args.size()) std::cout << " ";

                }
                
                else {
                    std::cout << args[i];
                    if (i + 1 < args.size()) std::cout << " ";
                }

            }
            
        }
     

        if (!printedFromFile) std::cout << "\n";
        return;
    }

    // čitaj unos do EOF
    std::vector<std::string> lines;
    std::string line;
    while (true) {
        if (!std::getline(std::cin, line)) break;
        if (line == "EOF") break;
        lines.push_back(line);
    }

    for (auto& l : lines) {

        if (option == "-r") {
            std::reverse(l.begin(), l.end());

        }
        else
        {
            std::cout << l << "\n";
        }

        
    }
}
