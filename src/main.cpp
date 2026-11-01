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

//== Aux functions

// trim from left
inline std::string ltrim(const std::string& s, const char* t = " \t\n\r\f\v") {
  std::string clone{ s };
  clone.erase(0, clone.find_first_not_of(t));
  return clone;
}

//== Main entry

int main(int argc, char* argv[]) {
  RunningOpt run_options;

  validate(argc, argv, run_options);

  // WIP: Verify if files is in vector
  std::cout << "Arquivos carregados: \n\n";
  for (const auto& file : run_options.input_list) {
    std::cout << file << "\n";
  }

  return EXIT_SUCCESS;
}
