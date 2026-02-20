#include "Truncate.h"

void TruncateCommand::execute(std::istringstream& iss) {
    std::string filename;
    if (!(iss >> filename)) {
        std::cerr << "Usage: truncate filename\n";
        return;
    }

    std::ofstream file(filename, std::ios::trunc);
    if (!file) {
        std::cerr << "Error: cannot open file " << filename << "\n";
    }
}
