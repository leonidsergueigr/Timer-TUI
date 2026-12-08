#include "language.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <system_error>

namespace minuteur {
namespace {

constexpr Messages french{
    .countdown = "Compte à rebours",
    .stopwatch = "Chronomètre",
    .units = {"HEURES", "MINUTES", "SECONDES"},
    .ready = "Prêt",
    .set_duration = "Régler une durée",
    .running = "En cours",
    .paused = "En pause",
    .elapsed = "Temps écoulé",
    .limit_reached = "Limite atteinte",
    .start = "Démarrer",
    .pause = "Pause",
    .resume = "Reprendre",
    .restart = "Relancer",
    .space = "Espace",
    .reset_countdown = "Réinitialiser",
    .reset_stopwatch = "Remettre à zéro",
    .quit = "Quitter",
    .field = "Champ",
    .duration = "Durée",
    .language = "Langue",
    .session_only = "cette session",
};

constexpr Messages english{
    .countdown = "Countdown",
    .stopwatch = "Stopwatch",
    .units = {"HOURS", "MINUTES", "SECONDS"},
    .ready = "Ready",
    .set_duration = "Set a duration",
    .running = "Running",
    .paused = "Paused",
    .elapsed = "Time's up",
    .limit_reached = "Limit reached",
    .start = "Start",
    .pause = "Pause",
    .resume = "Resume",
    .restart = "Restart",
    .space = "Space",
    .reset_countdown = "Reset",
    .reset_stopwatch = "Reset",
    .quit = "Quit",
    .field = "Field",
    .duration = "Duration",
    .language = "Language",
    .session_only = "this session",
};

namespace fs = std::filesystem;

std::string_view Environment(const char* name) {
  const char* value = std::getenv(name);
  return value ? std::string_view(value) : std::string_view{};
}

fs::path LanguagePath() {
  fs::path config(Environment("XDG_CONFIG_HOME"));
  if (config.is_absolute()) {
    return config / "minuteur" / "language";
  }
  const fs::path home(Environment("HOME"));
  if (home.is_absolute()) {
    return home / ".config" / "minuteur" / "language";
  }
  return {};
}

std::string_view LanguageCode(Language preference) {
  switch (preference) {
    case Language::French:
      return "fr";
    case Language::English:
      return "en";
    case Language::Automatic:
      return "auto";
  }
  return "auto";
}

}

Language SystemLanguage() {
  for (const char* variable : {"LC_ALL", "LC_MESSAGES", "LANG"}) {
    const auto locale = Environment(variable);
    if (!locale.empty()) {
      const auto code = locale.substr(0, locale.find_first_of("_-.@"));
      return code == "fr" ? Language::French : Language::English;
    }
  }
  return Language::English;
}

Language NextLanguage(Language preference) {
  switch (preference) {
    case Language::Automatic:
      return Language::French;
    case Language::French:
      return Language::English;
    case Language::English:
      return Language::Automatic;
  }
  return Language::Automatic;
}

Language LoadLanguage() {
  std::ifstream input(LanguagePath());
  std::string code;
  input >> code;
  if (code == LanguageCode(Language::French)) {
    return Language::French;
  }
  if (code == LanguageCode(Language::English)) {
    return Language::English;
  }
  return Language::Automatic;
}

bool SaveLanguage(Language preference) {
  const auto path = LanguagePath();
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
  output << LanguageCode(preference) << '\n';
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

const Messages& TextFor(Language language) {
  return language == Language::French ? french : english;
}

std::string_view LanguageLabel(Language preference, Language system_language) {
  switch (preference) {
    case Language::French:
      return "Français";
    case Language::English:
      return "English";
    case Language::Automatic:
      return system_language == Language::French ? "Auto (FR)" : "Auto (EN)";
  }
  return "Auto";
}

}
