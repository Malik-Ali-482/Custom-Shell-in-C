#include "redirection.h"
#include <fcntl.h>
#include <unistd.h>
#include <iostream>

void handle_redirection(Command& cmd) {
    if (!cmd.input_file.empty()) {
        int fd = open(cmd.input_file.c_str(), O_RDONLY);
        if (fd < 0) {
            perror("Input redirection failed");
            return;
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }

    if (!cmd.output_file.empty()) {
        int fd = open(cmd.output_file.c_str(),
                      O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            perror("Output redirection failed");
            return;
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
}

