#include "config.hpp"

#include <cstdlib>
#include <fstream>
#include <random>
#include <string>
#include <system_error>

namespace minuteur {

namespace fs = std::filesystem;

std::string_view Environment(const char* name) {
  const char* value = std::getenv(name);
  return value ? std::string_view(value) : std::string_view{};
}

fs::path ConfigPath(std::string_view name) {
  const fs::path config(Environment("XDG_CONFIG_HOME"));
  if (config.is_absolute()) {
    return config / "minuteur" / name;
  }
  const fs::path home(Environment("HOME"));
  if (home.is_absolute()) {
    return home / ".config" / "minuteur" / name;
  }
  return {};
}

bool SaveSetting(const fs::path& path, std::string_view value) {
  if (path.empty()) {
    return false;
  }
  std::error_code error;
  fs::create_directories(path.parent_path(), error);
  if (error) {
    return false;
  }

  auto temporary = path;
  temporary += "." + std::to_string(std::random_device{}());
  std::ofstream output(temporary);
  output << value << '\n';
  output.close();
  if (output) {
    fs::rename(temporary, path, error);
    if (!error) {
      return true;
    }
  }

  fs::remove(temporary, error);
  return false;
}

}
