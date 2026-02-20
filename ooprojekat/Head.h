#ifndef HEAD_H
#define HEAD_H

#include "Command.h"
#include <iostream>
#include <fstream>
#include <string>

class HeadCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif
