#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>

struct Command {
    std::vector<char*> args;
    std::string input_file;
    std::string output_file;
    bool background = false;
};

Command parse_command(const std::string& input);
std::vector<std::string> parse_pipeline(const std::string& input);
void free_command(Command& cmd);

#endif

