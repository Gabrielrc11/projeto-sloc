/*!
 * @file options.hpp
 * @brief Definition of RunningOpt and command line argument validation.
 */

#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include "file_info.h"
#include <vector>
#include <string>
#include <filesystem>

/// Stores the options collected from the command line.
struct RunningOpt {
  std::vector<FileInfo> input_list;  //!< List of source files to be processed.
  bool help = false;                 //!< Whether the help was requested.
  bool recursively = false;          //!< Whether directories should be explored recursively.
  std::string sort_field;            //!< Sort field (f, t, c, d, b, s or a); empty means no sorting.
  bool sort_descending = false;      //!< Whether the table should be sorted in descending order.
};

namespace fs = std::filesystem;

/*!
 * @brief Parses and validates the command line arguments, filling in the running options.
 *
 * Prints the help and terminates the program if no argument is given, if help is
 * requested, or if any argument is invalid.
 *
 * @param argc Number of command line arguments.
 * @param argv Command line arguments.
 * @param run_options Running options to be filled in.
 */
void validate(int argc, char* argv[], RunningOpt& run_options);

/*!
 * @brief Identifies the file type from its extension.
 *
 * @param p Path of the file.
 * @return The corresponding file type, or UNDEF if the extension is not supported.
 */
file_type_e get_file_type(const fs::path& p);

#endif
