#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>

class Shell {
public:
    Shell();
    void run();

private:
    bool executeCommand(std::vector<std::string>& args);
    std::vector<std::string> parseLine(const std::string& line);
    
    // Built-in commands
    bool builtinCd(std::vector<std::string>& args);
    bool builtinHelp(std::vector<std::string>& args);
    bool builtinExit(std::vector<std::string>& args);
};

#endif // SHELL_H
