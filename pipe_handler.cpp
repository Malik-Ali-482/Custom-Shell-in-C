#include "pipe_handler.h"
#include "parser.h"

#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <iostream>

void execute_pipeline(const std::vector<std::string>& cmds) {
    int n = cmds.size();
    int pipes[2 * (n - 1)];

    // Create pipes
    for (int i = 0; i < n - 1; i++) {
        if (pipe(pipes + i * 2) < 0) {
            perror("pipe failed");
            return;
        }
    }

    // Fork processes
    for (int i = 0; i < n; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            // Read from previous pipe
            if (i > 0)
                dup2(pipes[(i - 1) * 2], STDIN_FILENO);

            // Write to next pipe
            if (i < n - 1)
                dup2(pipes[i * 2 + 1], STDOUT_FILENO);

            // Close all pipe FDs
            for (int j = 0; j < 2 * (n - 1); j++)
                close(pipes[j]);

            Command cmd = parse_command(cmds[i]);
            execvp(cmd.args[0], cmd.args.data());

            perror("pipeline exec failed");
            free_command(cmd);
            exit(1);
        }
    }

    // Parent closes pipes
    for (int i = 0; i < 2 * (n - 1); i++)
        close(pipes[i]);

    // Wait for all children
    for (int i = 0; i < n; i++)
        wait(NULL);
}

