#ifndef BATCH_H
#define BATCH_H

#include "Command.h"
#include "Interpreter.h"
#include <iostream>
#include <fstream>
#include <string>

class BatchCommand : public Command {
public:
    BatchCommand(Interpreter& interp);
    void execute(std::istringstream& iss) override;

private:
    Interpreter& interpreter;
};

#endif