#include <iostream>
#include "commands.hpp"

namespace envguard {
    int cmd_init(const std::vector<std::string>& args) {
        std::cout << "envguard: init command is yet to be implemented\n";
        return 1;
    }
    int cmd_push(const std::vector<std::string>& args) {
        std::cout << "envguard: push command is yet to be implemented\n";
        return 1;
    }
    int cmd_pull(const std::vector<std::string>& args) {
        std::string key;
        for (size_t i = 0; i < args.size(); ++i) {
            if (args[i] == "--key" && i + 1 < args.size()) {
                key = args[i + 1];
            }
        }
        if (key.empty()) std::cerr << "envguard pull: missing required --key <TEAM_KEY>\n";
        std::cout << "envguard: pull command is yet to be implemented\n";
        return 1;
    }
}