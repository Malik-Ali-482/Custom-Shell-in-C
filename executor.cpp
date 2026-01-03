#include "executor.h"
#include "parser.h"
#include "redirection.h"

#include <unistd.h>
#include <sys/wait.h>
#include <iostream>

void execute_command(const std::string& input) {
    Command cmd = parse_command(input);

    // Built-in cd
    if (cmd.args[0] && std::string(cmd.args[0]) == "cd") {
        if (cmd.args[1] == NULL) {
            std::cerr << "cd: missing argument\n";
        } else {
            chdir(cmd.args[1]);
        }
        free_command(cmd);
        return;
    }

    pid_t pid = fork();

    if (pid == 0) {
        handle_redirection(cmd);
        execvp(cmd.args[0], cmd.args.data());
        perror("exec failed");
        free_command(cmd);
        exit(1);
    }
    else if (pid > 0) {
        if (!cmd.background)
            waitpid(pid, NULL, 0);
        free_command(cmd);
    }
    else {
        perror("fork failed");
        free_command(cmd);
    }
}

