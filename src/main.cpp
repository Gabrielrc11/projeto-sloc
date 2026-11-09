/*!
 * @file main.cpp
 * @brief Entry point of sloc, a program that counts lines of code, comments, 
 * doc comments and blank lines of C/C++ source files.
 * @author Gabriel Carvalho
 * @author Loren...
 * @date	November 2026.
 */

#include <algorithm>
#include <cstdlib>
#include <dirent.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "file_info.h"
#include "options.hpp"
#include "parser.h"
#include "manage_files.hpp"

/*!
 * @brief Parses every file in the input list and collects its line counts.
 *
 * Terminates the program if any file cannot be opened.
 *
 * @param run_options Running options holding the input list.
 * @return The FileInfo of each file, in the same order as the input list.
 */
std::vector<FileInfo> get_info(const RunningOpt& run_options) {
  std::vector<FileInfo> files_info;

  for (const auto& input : run_options.input_list) {
    std::ifstream file{ input.filename };
    if (!file.is_open()) {
      std::cerr << "Sorry, unable to read " << input.filename << "\n";
      std::exit(EXIT_FAILURE);
    }
    FileInfo info = Parser::from_file(file);
    info.filename = input.filename;
    info.type = input.type;
    files_info.push_back(info);
  }

  return files_info;
}

/*!
 * @brief Compares two files in ascending order by the given field.
 *
 * @param a First file.
 * @param b Second file.
 * @param field Sort field: (f)ilename, (t)ype, (c)omments, (d)oc comments,
 *              (b)lank lines, (s)loc or (a)ll lines.
 * @return true if `a` comes before `b`.
 */
bool order_type(const FileInfo& a, const FileInfo& b, char field) {
  if (field == 'f') {
    return a.filename < b.filename;
  } else if (field == 't') {
    return language(a.filename) < language(b.filename);
  } else if (field == 'c') {
    return a.n_comments < b.n_comments;
  } else if (field == 'd') {
    return a.n_docblocks < b.n_docblocks;
  } else if (field == 'b') {
    return a.n_blank < b.n_blank;
  } else if (field == 's') {
    return a.n_loc < b.n_loc;
  } else {
    return a.n_lines < b.n_lines;
  }
}

/// Function object that compares two FileInfo, used by std::sort.
struct FileInfoComparator {
  char field;       //!< Sort field.
  bool descending;  //!< Whether the order is descending.

  /*!
   * @brief Compares two files according to the field and the order.
   *
   * @param a First file.
   * @param b Second file.
   * @return true if `a` comes before `b`.
   */
  bool operator()(const FileInfo& a, const FileInfo& b) const {
    if (descending) {
      return order_type(b, a, field);
    }
    return order_type(a, b, field);
  }
};

/*!
 * @brief Sorts the files according to the sort options; keeps the original order if none was given.
 *
 * @param files_info Files to be sorted.
 * @param run_options Running options holding the sort field and order.
 */
void sort(std::vector<FileInfo>& files_info, const RunningOpt& run_options) {
  if (run_options.sort_field.empty()) {
    return;
  }

  FileInfoComparator comparator{ run_options.sort_field[0], run_options.sort_descending };
  std::sort(files_info.begin(), files_info.end(), comparator);
}

/*!
 * @brief Prints the table with the line counts of each file.
 *
 * The SUM line is printed only if more than one file was processed.
 *
 * @param files_info Files to be printed.
 */
void exit(const std::vector<FileInfo>& files_info) {
  size_t max_len = std::string("Filename").size(); // Minimum max_len is characters of string "Filename"
  for (const auto& info : files_info) {
    max_len = std::max(max_len, info.filename.size());
  }
  max_len += 10; // Gap into headers
  std::string sep(max_len+100, '-'); // Number of separators ("-")

  std::cout << "Files processed: " << files_info.size() << "\n"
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

  int comments_sum = 0;
  int docblocks_sum = 0;
  int blank_sum = 0;
  int loc_sum = 0;
  int lines_sum = 0;

  // Builds "123 (12.34%)" as a single cell
  auto cell {[](const auto count, const double denominator) {
    std::ostringstream oss;
    oss << count << " (" << std::fixed << std::setprecision(1) << ((count/denominator) * 100) << "%)";
    return oss.str();
  }};

  for (const auto& info : files_info) {
    std::cout << std::setw(max_len) << info.filename
              << std::setw(20) << language(info.filename) << std::fixed << std::setprecision(2)
              << std::setw(15) << cell(info.n_comments, (double)info.n_lines)
              << std::setw(15) << cell(info.n_docblocks, (double)info.n_lines)
              << std::setw(15) << cell(info.n_blank, (double)info.n_lines)
              << std::setw(15) << cell(info.n_loc, (double)info.n_lines)
              << info.n_lines << "\n";

    comments_sum += info.n_comments;
    docblocks_sum += info.n_docblocks;
    blank_sum += info.n_blank;
    loc_sum += info.n_loc;
    lines_sum += info.n_lines;
  }

  std::cout << sep << "\n";

  if (files_info.size() > 1) {
    std::cout << std::setw(max_len) << "SUM"
              << std::setw(20) << ""
              << std::setw(15) << comments_sum
              << std::setw(15) << docblocks_sum
              << std::setw(15) << blank_sum
              << std::setw(15) << loc_sum
              << lines_sum << "\n"
              << sep << "\n";
  }
}

/*!
 * @brief Program entry point.
 *
 * @param argc Number of command line arguments.
 * @param argv Command line arguments.
 * @return EXIT_SUCCESS on success.
 */
int main(int argc, char* argv[]) {
  RunningOpt run_options;

  validate(argc, argv, run_options);

  std::vector<FileInfo> files_info = get_info(run_options);

  sort(files_info, run_options);

  exit(files_info);

  return EXIT_SUCCESS;
}
