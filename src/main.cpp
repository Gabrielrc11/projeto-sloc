/*!
 * @file main.cpp
 * @description
 * This program implements a single line of code count for C/C++ programs.
 * @author	Add your name here
 * @date	September, 9th 2026.
 * @remark On 2022-09-9 changed ...
 */
#include <cstdint>
#include <cstdlib>
#include <dirent.h>
#include <string>
#include <utility>
#include <vector>

//== Enumerations

/// This enumeration lists all the supported languages.
enum lang_type_e : std::uint8_t {
  C = 0,  //!< C language
  CPP,    //!< C++ language
  H,      //!< C/C++ header
  HPP,    //!< C++ header
  UNDEF,  //!< Undefined type.
};

//== Class/Struct declaration

/// Integer type for counting lines.
using count_t = unsigned long;
/// Stores the file information we are collecting.
class FileInfo {
  std::string filename;      //!< the filename.
  lang_type_e type{ CPP };   //!< the language type.
  count_t n_blank{ 0 };      //!< # of blank lines in the file.
  count_t n_comments{ 0 };   //!< # of comment lines.
  count_t n_docblocks{ 0 };  //!< # of comment lines inside a doc block.
  count_t n_loc{ 0 };        //!< # lines of code.
  count_t n_lines{ 0 };      //!< # of lines.

public:
  /// Ctro.
  FileInfo(std::string fn = "",
           lang_type_e t = UNDEF,
           count_t nb = 0,
           count_t nc = 0,
           count_t nl = 0,
           count_t ni = 0)
      : filename{ std::move(fn) }, type{ t }, n_blank{ nb }, n_comments{ nc }, n_loc{ nl },
        n_lines{ ni } {
    /* empty*/
  }
};

/// The running options provided via CLI.
struct RunningOpt {
  std::vector<std::string> input_list;  //!< This might be a list of filenames or a directories.
  // TODO: add other running options here.
};

//== Aux functions

// trim from left
inline std::string ltrim(const std::string& s, const char* t = " \t\n\r\f\v") {
  std::string clone{ s };
  clone.erase(0, clone.find_first_not_of(t));
  return clone;
}

//== Main entry

int main(int argc, char* argv[]) {
  // TODO
  return EXIT_SUCCESS;
}
