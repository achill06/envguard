#pragma once

#include <string>
#include <vector>

namespace envguard {

int cmd_scan(const std::vector<std::string>& args);
int cmd_init(const std::vector<std::string>& args);
int cmd_push(const std::vector<std::string>& args);
int cmd_pull(const std::vector<std::string>& args);

} // namespace envguard
