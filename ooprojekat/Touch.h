#ifndef TOUCH_H
#define TOUCH_H

#include "Command.h"
#include <iostream>
#include <fstream>
#include <string>

class TouchCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif
