#include "commands.hpp"

#include <iostream>

// NOTE: libsodium (XSalsa20-Poly1305) integration is not wired up yet.
// These are command skeletons matching the CLI surface in the README
// roadmap so `scan` can ship first while sync gets built out.

namespace envguard {

int cmd_init(const std::vector<std::string>& /*args*/) {
    std::cout << "envguard init: not yet implemented (libsodium keypair generation pending)\n";
    return 1;
}

int cmd_push(const std::vector<std::string>& /*args*/) {
    std::cout << "envguard push: not yet implemented (encryption pending)\n";
    return 1;
}

int cmd_pull(const std::vector<std::string>& args) {
    std::string key;
    for (size_t i = 0; i < args.size(); ++i) {
        if (args[i] == "--key" && i + 1 < args.size()) {
            key = args[i + 1];
        }
    }
    if (key.empty()) {
        std::cerr << "envguard pull: missing required --key <TEAM_KEY>\n";
        return 1;
    }
    std::cout << "envguard pull: not yet implemented (decryption pending)\n";
    return 1;
}

} // namespace envguard
