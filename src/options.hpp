#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include <vector>
#include <string>

struct RunningOpt {
  std::vector<std::string> input_list;
  bool help = false;
  bool recursively = false;
};

#endif
