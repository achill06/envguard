#include <iostream>
#include <string>
#include <vector>

#include "commands.hpp"

namespace {

    void print_usage() {
        std::cerr <<
            "envguard - prevent secret leaks, sync .env files E2EE\n\n"
            "USAGE:\n"
            "    envguard <COMMAND> [OPTIONS]\n\n"
            "COMMANDS:\n"
            "    scan              Scan working directory for exposed secrets\n"
            "    init              Generate local keypair + Team Key\n"
            "    push              Encrypt and upload .env ciphertext\n"
            "    pull --key <KEY>  Download and decrypt .env ciphertext\n"
            "    help              Show this message\n";
    }

}

int main (int argc, char** argv) {
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty()) {
        print_usage();
        return 1;
    }
    const std::string& command = args[0];
    std::vector<std::string> arguments(args.begin() + 1, args.end());
    if(command=="scan"){
        return envguard::cmd_scan(arguments);
    }
    else if(command=="init"){
        return envguard::cmd_init(arguments);
    }
    else if(command=="push"){
        return envguard::cmd_push(arguments);
    }
    else if(command=="pull"){
        return envguard::cmd_pull(arguments);
    }
    else if(command=="help" || command=="--help" || command=="-h"){
        print_usage();
        return 0;
    }
    std::cerr << "envguard: unknown command '" << command << "'\n\n";
    print_usage();
    return 1;
}