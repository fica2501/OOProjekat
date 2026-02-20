#include "Prompt.h"
#include <iomanip> 

PromptCommand::PromptCommand(std::string& promptRef) : prompt(promptRef) {}

void PromptCommand::execute(std::istringstream& iss) {
    std::string newPrompt;
    if (!(iss >> std::quoted(newPrompt))) {
        std::cerr << "Usage: prompt \"newPrompt\"\n";
        return;
    }
    prompt = newPrompt;
}
