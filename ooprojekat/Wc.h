#ifndef WC_H
#define WC_H

#include "Command.h"
#include <iostream>
#include <fstream>
#include <string>

class WcCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif
