#include "commands.hpp"
#include "entropy.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>

namespace fs = std::filesystem;

namespace envguard {

namespace {

// Values below this length aren't worth flagging (too short to be a real secret).
constexpr size_t kMinValueLength = 16;

// Empirically chosen threshold; base64/hex secrets sit well above this,
// plain English/config words sit well below it.
constexpr double kEntropyThreshold = 4.0;

// Placeholder/dummy patterns we deliberately ignore to cut false positives.
// This is the seed for the AST/context-aware pass planned in the roadmap.
bool looks_like_placeholder(const std::string& key, const std::string& value) {
    static const std::regex placeholder_pattern(
        "DUMMY|EXAMPLE|PLACEHOLDER|CHANGE_?ME|YOUR_|TODO|XXX|FIXME|TEST_?KEY",
        std::regex::icase);
    return std::regex_search(key, placeholder_pattern) ||
           std::regex_search(value, placeholder_pattern);
}

struct Finding {
    std::string file;
    int line;
    std::string key;
    double entropy;
};

void scan_file(const fs::path& path, std::vector<Finding>& findings) {
    std::ifstream in(path);
    if (!in) return;

    static const std::regex kv_pattern(R"(^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(.+?)\s*$)");

    std::string line_text;
    int line_no = 0;
    while (std::getline(in, line_text)) {
        line_no++;
        if (line_text.empty() || line_text[0] == '#') continue;

        std::smatch m;
        if (!std::regex_match(line_text, m, kv_pattern)) continue;

        std::string key = m[1];
        std::string value = m[2];

        // Strip surrounding quotes if present.
        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }

        if (value.size() < kMinValueLength) continue;
        if (looks_like_placeholder(key, value)) continue;

        double e = shannon_entropy(value);
        if (e >= kEntropyThreshold) {
            findings.push_back({path.string(), line_no, key, e});
        }
    }
}

bool should_skip_dir(const fs::path& p) {
    std::string name = p.filename().string();
    return name == ".git" || name == "node_modules" || name == "target" ||
           name == "build" || name == ".venv";
}

} // namespace

int cmd_scan(const std::vector<std::string>& args) {
    fs::path root = args.empty() ? fs::current_path() : fs::path(args[0]);

    std::vector<Finding> findings;

    for (auto it = fs::recursive_directory_iterator(root);
         it != fs::recursive_directory_iterator(); ++it) {
        if (it->is_directory() && should_skip_dir(*it)) {
            it.disable_recursion_pending();
            continue;
        }
        if (!it->is_regular_file()) continue;

        std::string filename = it->path().filename().string();
        if (filename.rfind(".env", 0) == 0) {
            scan_file(it->path(), findings);
        }
    }

    if (findings.empty()) {
        std::cout << "envguard: no likely secrets found.\n";
        return 0;
    }

    std::cout << "envguard: found " << findings.size() << " potential secret(s):\n\n";
    for (const auto& f : findings) {
        std::cout << "  " << f.file << ":" << f.line
                   << "  " << f.key
                   << "  (entropy=" << f.entropy << ")\n";
    }
    std::cout << "\nIf these are safe, rename with a DUMMY/EXAMPLE prefix or add an ignore rule.\n";
    return 1;
}

} // namespace envguard
