/*!
 * @file options.cpp
 * @brief Implementation of RunningOpt.
 *
 * @see options.hpp
 */

#include "options.hpp"
#include <cstring>
#include <filesystem>
#include <iostream>
#include "file_info.h"
#include "manage_files.hpp"

namespace fs = std::filesystem;

/*!
 * @brief Prints the program's manual page.
 *
 * @param msg Optional error message, printed to the standard error before the manual.
 */
void usage(std::string_view msg = "") {
  if (!msg.empty()) {
    std::cerr << msg << "\n\n";
  }

  std::cout << "-- Welcome to sloc, version 1.0, (c) DIMAp/UFRN --\n\n"
            << "sloc is a program that counts lines of code of a C++ programming project.\n\n"
            << "USAGE\n"
            << "  sloc [-h | --help] [-r] [(-s | -S) f|t|c|d|b|s|a] <file | directory>\n\n"
            << "OPTIONS\n"
            << "  -h/--help\n"
            << "                    Display this information.\n\n"
            << "  -r\n"
            << "                    Look for files recursively in the directory provided.\n\n"
            << "  -s f|t|c|d|b|s|a\n"
            << "                    Sort table in ASCENDING order by (f)ilename, (t) filetype,\n"
            << "                    (c)omments, (d)oc comments, (b)lank lines, (s)loc, or (a)ll.\n"
            << "                    Default is to show files in ordem of appearance.\n\n"
            << "  -S f|t|c|d|b|s|a\n"
            << "                    Sort table in DESCENDING order by (f)ilename, (t) filetype,\n"
            << "                    (c)omments, (d)oc comments, (b)lank lines, (s)loc, or (a)ll.\n"
            << "                    Default is to show files in ordem of appearance.\n\n";
}

file_type_e get_file_type(const fs::path& p) {
  std::string extension = p.extension();
  if (extension == ".cpp")
    return CPP;
  if (extension == ".hpp")
    return HPP;
  if (extension == ".c")
    return C;
  if (extension == ".h")
    return H;
  return UNDEF;
}

void validate(int argc, char* argv[], RunningOpt& run_options) {
  if (argc == 1) {
    usage();
    std::exit(EXIT_FAILURE);
  }

  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
      usage();
      std::exit(EXIT_SUCCESS);
    } else if (std::strcmp(argv[i], "-r") == 0) {
      run_options.recursively = true;
    }
  }

  bool input_empty = true;

  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-r") == 0) {
      continue;
    } else if (std::strcmp(argv[i], "-s") == 0 || std::strcmp(argv[i], "-S") == 0) {
      if (i + 1 >= argc) {
        usage("Error: Option '" + std::string(argv[i]) + "' requires a sort field.");
        std::exit(EXIT_FAILURE);
      }

      const char* field = argv[i + 1];
      if (std::strlen(field) != 1 || std::strchr("ftcdbsa", field[0]) == nullptr) {
        usage("Error: Invalid sort field '" + std::string(field) + "'.");
        std::exit(EXIT_FAILURE);
      }

      run_options.sort_field = field;
      run_options.sort_descending = std::strcmp(argv[i], "-S") == 0;
      ++i;
    } else if (argv[i][0] == '-') {
      usage("Error: Unknown option '" + std::string(argv[i]) + "'.");
      std::exit(EXIT_FAILURE);
    } else if (!fs::exists(argv[i])) {
      usage("Error: File is not exists");
      std::exit(EXIT_FAILURE);
    } else if (fs::is_directory(argv[i])) {
      input_empty = false;
      search_insert_files(argv[i], run_options);
    } else if (fs::is_regular_file(argv[i])) {
      if (get_file_type(argv[i]) == UNDEF) {
        usage("Error: File type is not allowed");
        std::exit(EXIT_FAILURE);
      }

      input_empty = false;
      insert_files(argv[i], run_options);
    } else {
      usage("Error: Unknown option '" + std::string(argv[i]) + "'.");
      std::exit(EXIT_FAILURE);
    }
  }

  if (input_empty) {
    usage("Error: Input file or directory empty.");
    std::exit(EXIT_FAILURE);
  }
}
