#ifndef COMMAND_H
#define COMMAND_H

#include <sstream>

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(std::istringstream& iss) = 0;
};

#endif
