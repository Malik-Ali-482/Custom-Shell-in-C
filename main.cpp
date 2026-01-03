#include <iostream>
#include "executor.h"
#include "pipe_handler.h"
#include "parser.h"

int main() {
    std::string input;

    while (true) {
        std::cout << "myShell> ";
        getline(std::cin, input);

        if (input == "quit") break;
        if (input.empty()) continue;

        auto cmds = parse_pipeline(input);
        if (cmds.size() == 1)
            execute_command(cmds[0]);
        else
            execute_pipeline(cmds);
    }
    return 0;
}

