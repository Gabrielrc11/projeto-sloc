/*!
 * @file main.cpp
 * @description
 * This program implements a single line of code count for C/C++ programs.
 * @author	Add your name here
 * @date	September, 9th 2026.
 * @remark On 2022-09-9 changed ...
 */

#include <cstdlib>
#include <dirent.h>
#include <fstream>
#include <iostream>
#include <string>
#include "file_info.h"
#include "options.hpp"
#include "parser.h"
#include "manage_files.hpp"

void exit(RunningOpt& run_options) {
  std::string sep(130, '-'); // Number of separators ("-")

  size_t max_len = std::string("Filename").size(); // Minimum max_len is characters of string "Filename"
  for (const auto& file : run_options.input_list) {
    max_len = std::max(max_len, file.size());
  }
  max_len += 10; // Gap into headers

  std::cout << "Files processed: " << run_options.input_list.size() << "\n"
            << sep << "\n"
            << std::left
            << std::setw(max_len) << "Filename"
            << std::setw(20) << "Language"
            << std::setw(15) << "Comments"
            << std::setw(15) << "Dox Comments"
            << std::setw(15) << "Blank"
            << std::setw(15) << "Code"
            << "# of lines\n"
            << sep << "\n";

  for (const auto& file : run_options.input_list) {
    std::cout << std::setw(max_len) << file
              << std::setw(20) << language(file)
              << "\n";
  }
}

int main(int argc, char* argv[]) {
  RunningOpt run_options;

  validate(argc, argv, run_options);

  exit(run_options);

  return EXIT_SUCCESS;
}
