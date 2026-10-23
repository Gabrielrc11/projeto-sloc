/*!
 * @file file_info.h
 * @brief Definition of FileInfo class.
 */

#ifndef FILE_INFO_H
#define FILE_INFO_H

#include <cstdint>
#include <string>

/// Integer type for counting lines.
using count_t = unsigned long;

/// This enumeration lists all the supported languages.
enum file_type_e : std::uint8_t {
  C = 0,  //!< C language.
  CPP,    //!< C++ language.
  H,      //!< C/C++ header.
  HPP,    //!< C++ header.
  UNDEF,  //!< Undefined type.
};

/// Stores the file information we are collecting.
class FileInfo {
  std::string filename;      //!< the filename.
  file_type_e type{ CPP };   //!< the language type.
  count_t n_blank{ 0 };      //!< Number of blank lines in the file.
  count_t n_comments{ 0 };   //!< Number of comment lines.
  count_t n_docblocks{ 0 };  //!< Number of comment lines inside a doc block.
  count_t n_loc{ 0 };        //!< Number of lines of code.
  count_t n_lines{ 0 };      //!< Number of lines.

public:
  // TODO: Review the need for this constructor.
  /// Ctro.
  FileInfo(std::string fn = "",
           file_type_e t = UNDEF,
           count_t nb = 0,
           count_t nc = 0,
           count_t nl = 0,
           count_t ni = 0)
      : filename{ std::move(fn) }, type{ t }, n_blank{ nb }, n_comments{ nc }, n_loc{ nl },
        n_lines{ ni } {}
};

#endif
