/*!
 * @file manage_files.hpp
 * @brief Functions to collect source files and identify their language.
 */

#ifndef MANAGE_FILES_HPP
#define MANAGE_FILES_HPP

#include "options.hpp"

#include <string>

/*!
 * @brief Searches a directory for supported source files and adds them to the input list.
 *
 * If `run_options.recursively` is set, subdirectories are also explored.
 * Files with unsupported extensions are ignored.
 *
 * @param dir Path of the directory to search.
 * @param run_options Running options whose input list receives the files found.
 */
void search_insert_files(std::string dir, RunningOpt& run_options);

/*!
 * @brief Adds a single file to the input list, along with its file type.
 *
 * @param dir Path of the file to be added.
 * @param run_options Running options whose input list receives the file.
 */
void insert_files(std::string dir, RunningOpt& run_options);

/*!
 * @brief Returns the language name of a file, based on its extension.
 *
 * @param file Path of the file.
 * @return "C++", "C", "C/C++ header", "C++ header" or "UNDEF".
 */
std::string language(std::string file);

#endif
