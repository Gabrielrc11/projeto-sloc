/*!
 * @file parser.h
 * @brief Definition of Parser Class.
 */

#ifndef PARSER_H
#define PARSER_H

#include <fstream>
#include <istream>
#include "file_info.h"
#include "states.h"

/*!
 * @brief File parser.
 */
class Parser {
public:
  /*!
   * @brief Constructs a FileInfo from file.
   *
   * @param file File stream to be parsed.
   * @return A FileInfo from the provided file.
   */
  static FileInfo from_file(std::ifstream& file);

private:
  std::istream& m_input;  //< Input stream reference.
  FileInfo m_info;        //< Collected File Info.
  State* m_state;         //< Pointer to current state.
  char m_char;            //< Last char read.

  explicit Parser(std::istream& input) : m_input{ input }, m_info{}, m_state{ nullptr }, m_char{} {}

  FileInfo parse();
};

#endif
