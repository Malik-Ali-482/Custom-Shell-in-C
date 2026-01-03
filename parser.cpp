#include "parser.h"
#include <sstream>
#include <cstring>
#include <cstdlib>

Command parse_command(const std::string& input) {
    Command cmd;
    std::stringstream ss(input);
    std::string token;

    while (ss >> token) {
        if (token == "<") {
            ss >> cmd.input_file;
        }
        else if (token == ">") {
            ss >> cmd.output_file;
        }
        else if (token == "&") {
            cmd.background = true;
        }
        else {
            cmd.args.push_back(strdup(token.c_str()));
        }
    }
    cmd.args.push_back(NULL);
    return cmd;
}

std::vector<std::string> parse_pipeline(const std::string& input) {
    std::vector<std::string> cmds;
    std::stringstream ss(input);
    std::string part;
    while (getline(ss, part, '|'))
        cmds.push_back(part);
    return cmds;
}

void free_command(Command& cmd) {
    for (char* arg : cmd.args) {
        if (arg != NULL)
            free(arg);
    }
    cmd.args.clear();
}

