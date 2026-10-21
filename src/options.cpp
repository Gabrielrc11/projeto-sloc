#include "options.hpp"

#include <iostream>
#include <cstring>

void usage (std::string_view msg = "") {
  if (!msg.empty()) {
    std::cerr << "Error: " << msg << "\n\n";
  }

  std::cout << "-- Welcome to sloc, version 1.0, (c) DIMAp/UFRN --\n\n"
            << "sloc is a program that counts lines of code of a C++ programming project.\n\n"
            << "USAGE\n"
            << "  sloc [-h | --help] [-r] [(-s | -S) f|t|c|b|s|a] <file | directory>\n\n"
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

void validate (int argc, char* argv[], RunningOpt& run_options) {
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
      usage();
      std::exit(EXIT_SUCCESS);
    } else if (std::strcmp(argv[i], "-r") == 0) {
      run_options.recursively = true;
    } else {
      usage("Error: Unknown option '" + std::string(argv[i]) + "'.");
      std::exit(EXIT_FAILURE);
    }
  }
}
