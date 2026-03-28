#include "Shell.h"
#include <iostream>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>
#include <cerrno>
#include <cstdlib>

Shell::Shell() {
    // Basic initialization if needed
}

void Shell::run() {
    std::string line;
    bool status = true;

    // REPL: Read-Eval-Print Loop
    do {
        std::cout << "> ";
        
        // Read
        if (!std::getline(std::cin, line)) {
            // Reached EOF (e.g. Ctrl+D)
            std::cout << std::endl;
            break;
        }

        if (line.empty()) {
            continue;
        }

        std::vector<std::string> args = parseLine(line);
        if (args.empty()) {
            continue;
        }

        // Eval & Print
        status = executeCommand(args);
    } while (status);
}

std::vector<std::string> Shell::parseLine(const std::string& line) {
    std::vector<std::string> args;
    std::istringstream iss(line);
    std::string token;
    
    while (iss >> token) {
        args.push_back(token);
    }
    
    return args;
}

bool Shell::builtinCd(std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cerr << "cd: expected argument to \"cd\"\n";
    } else {
        if (chdir(args[1].c_str()) != 0) {
            std::cerr << "cd: error changing directory: " << strerror(errno) << "\n";
        }
    }
    return true; // Keep shell running
}

bool Shell::builtinHelp(std::vector<std::string>& args) {
    (void)args; // unused argument
    std::cout << "Professional C++ Linux Shell\n";
    std::cout << "Built-in commands:\n";
    std::cout << "  cd <dir>   Change directory\n";
    std::cout << "  help       Show this help message\n";
    std::cout << "  exit       Exit the shell\n";
    std::cout << "Other commands will be executed as external system programs.\n";
    return true; // Keep shell running
}

bool Shell::builtinExit(std::vector<std::string>& args) {
    (void)args; // unused argument
    return false; // Terminate shell loop
}

bool Shell::executeCommand(std::vector<std::string>& args) {
    // 1. Check built-ins first
    if (args[0] == "cd") {
        return builtinCd(args);
    } else if (args[0] == "help") {
        return builtinHelp(args);
    } else if (args[0] == "exit") {
        return builtinExit(args);
    }

    // 2. Process execution for external commands
    pid_t pid = fork();

    if (pid < 0) {
        // Fork failed
        std::cerr << "Error: Fork failed: " << strerror(errno) << "\n";
    } else if (pid == 0) {
        // Child process
        // Convert robust C++ vector of strings to C-style string array required by execvp
        std::vector<char*> c_args;
        for (auto& arg : args) {
            c_args.push_back(const_cast<char*>(arg.c_str()));
        }
        c_args.push_back(nullptr); // Null-terminate the array exactly as execvp expects

        // Execute the command
        if (execvp(c_args[0], c_args.data()) == -1) {
            std::cerr << "Command execution failed: " << strerror(errno) << "\n";
        }
        
        // If execvp returns, it means execution failed. We MUST exit the child process.
        exit(EXIT_FAILURE);
    } else {
        // Parent process
        int status;
        do {
            // Wait for the specific child process to terminate
            waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return true;
}
