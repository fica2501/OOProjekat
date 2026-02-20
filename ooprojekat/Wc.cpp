#include "Wc.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <vector>

// helper funkcija za proveru postojanja fajla
static bool fileExists(const std::string& name) {
    struct stat buffer;
    return (stat(name.c_str(), &buffer) == 0);
}

void WcCommand::execute(std::istringstream& iss) {
    std::string token;
    std::string mainOption;  // -w ili -c
    std::vector<std::string> extraOptions; // dodatne opcije (npr. -r, -x)
    std::vector<std::string> args;

    // --- Parsiranje argumenata ---
    while (iss >> token) {
        if (token.size() > 1 && token[0] == '-') {
            if (token == "-w" || token == "-c")
                mainOption = token; // glavna opcija
            else
                extraOptions.push_back(token); // dodatne opcije
        }
        else {
            args.push_back(token);
        }
    }

    if (mainOption.empty()) {
        std::cerr << "Usage: wc -w|-c [filename|string]\n";
        return;
    }

    // --- Mesto za tvoju dodatnu logiku ---
    for (const auto& opt : extraOptions) {
        if (opt == "-r") { std::cout << "[reverse mode enabled]\n"; }
        
    }

    // --- Ako nema dodatnih argumenata, čitaj sa stdin ---
    if (args.empty()) {
        std::string text, word;
        size_t count = 0;
        if (mainOption == "-w") {
            while (std::cin >> word) count++;
        }
        else if (mainOption == "-c") {
            while (std::getline(std::cin, text))
                count += text.size();
        }
        std::cout << count << "\n";
        return;
    }

    // --- Ako je literalni string u navodnicima ---
    std::string rest = args[0];
    if (rest.size() >= 2 && rest.front() == '"' && rest.back() == '"') {
        std::string literal = rest.substr(1, rest.size() - 2);
        if (mainOption == "-w") {
            std::istringstream ss(literal);
            std::string word;
            size_t count = 0;
            while (ss >> word) count++;
            std::cout << count << "\n";
        }
        else if (mainOption == "-c") {
            std::cout << literal.size() << "\n";
        }
        return;
    }

    // --- Ako je fajl ---
    if (fileExists(rest)) {
        std::ifstream file(rest);
        if (!file) {
            std::cerr << "Error: cannot open file " << rest << "\n";
            return;
        }

        size_t count = 0;
        if (mainOption == "-w") {
            std::string word;
            while (file >> word) count++;
        }
        else if (mainOption == "-c") {
            char ch;
            while (file.get(ch)) count++;
        }
        std::cout << count << "\n";
        return;
    }

    // --- Inače tretiraj kao običan string ---
    if (mainOption == "-w") {
        std::istringstream ss(rest);
        std::string word;
        size_t count = 0;
        while (ss >> word) count++;
        std::cout << count << "\n";
    }
    else if (mainOption == "-c") {
        std::cout << rest.size() << "\n";
    }
}
