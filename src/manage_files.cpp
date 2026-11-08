/*!
 * @file manage_files.cpp
 * @brief Implementation of the functions that collect source files.
 *
 * @see manage_files.hpp
 */

#include "manage_files.hpp"
#include "options.hpp"

#include <filesystem>

void insert_files(std::string dir, RunningOpt& run_options) {
  FileInfo info;
  info.filename = dir;
  info.type = get_file_type(dir);
  run_options.input_list.push_back(info);
}

void search_insert_files(std::string dir, RunningOpt& run_options) {
  if (run_options.recursively) {
    for (auto const& dir_entry : std::filesystem::recursive_directory_iterator{dir}) {
      if (get_file_type(dir_entry.path()) != UNDEF) {
        insert_files(dir_entry.path(), run_options);
      }
    }
  } else {
    for (auto const& dir_entry : std::filesystem::directory_iterator{dir}) {
      if (get_file_type(dir_entry.path()) != UNDEF) {
        insert_files(dir_entry.path(), run_options);
      }
    }
  }
}

std::string language(std::string file) {
  std::string language;
  if (get_file_type(file) == CPP) {
    language = "C++";
  } else if (get_file_type(file) == C) {
    language = "C";
  } else if (get_file_type(file) == H) {
    language = "C/C++ header";
  } else if (get_file_type(file) == HPP) {
    language = "C++ header";
  } else {
    language = "UNDEF";
  }

  return language;
}
