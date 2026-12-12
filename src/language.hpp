#pragma once

#include <array>
#include <string_view>

namespace minuteur {

enum class Language { Automatic, French, English };

struct Messages {
  std::string_view countdown;
  std::string_view stopwatch;
  std::array<std::string_view, 3> units;
  std::string_view ready;
  std::string_view set_duration;
  std::string_view running;
  std::string_view paused;
  std::string_view elapsed;
  std::string_view limit_reached;
  std::string_view start;
  std::string_view pause;
  std::string_view resume;
  std::string_view restart;
  std::string_view space;
  std::string_view reset_countdown;
  std::string_view reset_stopwatch;
  std::string_view quit;
  std::string_view field;
  std::string_view duration;
  std::string_view language;
  std::string_view session_only;
  std::string_view theme;
  std::string_view ignored_line;
  std::string_view ignored_lines;
};

Language SystemLanguage();
Language NextLanguage(Language preference);
Language LoadLanguage();
bool SaveLanguage(Language preference);
const Messages& TextFor(Language language);
std::string_view LanguageLabel(Language preference, Language system_language);

}
