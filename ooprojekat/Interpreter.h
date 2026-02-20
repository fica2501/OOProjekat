#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <string>

class Interpreter {
    std::string prompt;
public:
    Interpreter();
    void run();
    void runLine(const std::string& line); 

    std::string& getPromptRef() { return prompt; }
};

#endif
