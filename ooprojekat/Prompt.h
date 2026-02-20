#ifndef PROMPT_H
#define PROMPT_H

#include "Command.h"
#include <iostream>
#include <string>

class PromptCommand : public Command {
public:
    PromptCommand(std::string& promptRef);
    void execute(std::istringstream& iss) override;

private:
    std::string& prompt;
};

#endif
