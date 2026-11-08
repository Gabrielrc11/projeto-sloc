#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include "file_info.h"
#include <vector>
#include <string>
#include <filesystem>

struct RunningOpt {
  std::vector<FileInfo> input_list;
  bool help = false;
  bool recursively = false;
  std::string sort_field;
  bool sort_descending = false;
};

namespace fs = std::filesystem;

void validate(int argc, char* argv[], RunningOpt& run_options);

file_type_e get_file_type(const fs::path& p);

#endif
