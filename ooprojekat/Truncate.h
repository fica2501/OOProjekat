#ifndef TRUNCATE_H
#define TRUNCATE_H

#include "Command.h"
#include <iostream>
#include <fstream>
#include <string>

class TruncateCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif
