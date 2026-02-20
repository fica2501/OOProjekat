#ifndef TIME_H
#define TIME_H

#include "Command.h"
#include <iostream>
#include <chrono>
#include <ctime>

class TimeCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif

