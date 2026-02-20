#ifndef DATE_H
#define DATE_H

#include "Command.h"
#include <iostream>
#include <chrono>
#include <ctime>

class DateCommand : public Command {
public:
    void execute(std::istringstream& iss) override;
};

#endif
