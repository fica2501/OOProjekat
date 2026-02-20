#ifndef TR_H
#define TR_H

#include "Command.h"
#include <iostream>
#include <string>

class TrCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif
