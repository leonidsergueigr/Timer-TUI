#pragma once

#include <filesystem>
#include <string_view>

namespace minuteur {

std::string_view Environment(const char* name);
std::filesystem::path ConfigPath(std::string_view name);
bool SaveSetting(const std::filesystem::path& path, std::string_view value);

}
