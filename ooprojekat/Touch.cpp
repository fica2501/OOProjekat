#include "Touch.h"
#include <iostream>
#include <fstream>
#include <sys/stat.h>


static bool fileExists(const std::string& path) {
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}

void TouchCommand::execute(std::istringstream& iss) {
    std::string filename;
    if (!(iss >> filename)) {
        std::cerr << "Usage: touch filename\n";
        return;
    }

    if (fileExists(filename)) {
        std::cerr << "Greska! Fajl vec postoji!\n";
        return;
    }

    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Error: cannot create file " << filename << "\n";
    }
}
