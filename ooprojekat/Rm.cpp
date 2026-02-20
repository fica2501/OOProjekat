#include "Rm.h"

void RmCommand::execute(std::istringstream& iss) {
    std::string filename;
    if (!(iss >> filename)) {
        std::cerr << "Usage: rm filename\n";
        return;
    }

    if (std::remove(filename.c_str()) != 0) {
        std::cerr << "Error: cannot remove file " << filename << "\n";
    }
}
