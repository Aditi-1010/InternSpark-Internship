#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>
#include <cerrno>
std::vector<std::string> tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}
int main() {
    std::string input;
    while (true) {
        std::cout << "myshell> " << std::flush;
        if (!std::getline(std::cin, input)) {
            std::cout << "\nExiting shell due to EOF.\n";
            break;
        }
        std::vector<std::string> args = tokenize(input);
        if (args.empty()) {
            continue;
        }
        if (args[0] == "exit") {
            std::cout << "Exiting shell...\n";
            break;
        }
        std::vector<char*> c_args;
        for (auto& arg : args) {
            c_args.push_back(&arg[0]);
        }
        c_args.push_back(nullptr);
        pid_t pid = fork();

        if (pid < 0) {
            std::cerr << "Critical Error: Failed to spawn child process. " 
                      << std::strerror(errno) << "\n";
        } 
        else if (pid == 0) {
            if (execvp(c_args[0], c_args.data()) == -1) {
                std::cerr << "myshell: " << c_args[0] << ": " << std::strerror(errno) << "\n";
                std::_Exit(EXIT_FAILURE);
            }
        } 
        else {
            int status;
            pid_t wait_result = waitpid(pid, &status, 0);
            if (wait_result == -1) {
                std::cerr << "Error while waiting for child process to finish.\n";
            } else {
                if (WIFSIGNALED(status)) {
                    std::cerr << "[Process terminated abnormally by signal " << WTERMSIG(status) << "]\n";
                }
            }
        }
    }
    return 0;
}