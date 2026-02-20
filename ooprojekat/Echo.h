#ifndef ECHO_H
#define ECHO_H

#include "Command.h"
#include <string>

class EchoCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif
