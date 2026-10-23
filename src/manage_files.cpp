#include "manage_files.hpp"
#include "options.hpp"

#include <filesystem>

void insert_files(std::string dir, RunningOpt& run_options) {
  run_options.input_list.push_back(dir);
}

void search_insert_files(std::string dir, RunningOpt& run_options) {
  if (run_options.recursively) {  
    for (auto const& dir_entry : std::filesystem::recursive_directory_iterator{dir}) { 
      insert_files(dir_entry.path(), run_options);
    }
  } else {
    for (auto const& dir_entry : std::filesystem::directory_iterator{dir}) { 
      insert_files(dir_entry.path(), run_options);
    }
  }
}
