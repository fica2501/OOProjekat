#ifndef RM_H
#define RM_H

#include "Command.h"
#include <iostream>
#include <cstdio>   
#include <string>

class RmCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif
