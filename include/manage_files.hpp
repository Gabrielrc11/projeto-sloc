#ifndef MANAGE_FILES_HPP
#define MANAGE_FILES_HPP

#include "options.hpp"

#include <string>

void search_insert_files(std::string dir, RunningOpt& run_options);

void insert_files(std::string dir, RunningOpt& run_options);

std::string language(std::string file);

#endif
