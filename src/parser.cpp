/*!
 * @file parser.cpp
 * @brief Implementation of Parser.
 *
 * @see parser.h
 */

#include "parser.h"
#include "file_info.h"

FileInfo Parser::from_file(std::ifstream& file) {
  Parser parser{ file };
  return parser.parse();
}

FileInfo Parser::parse() {
  while (m_input.get(m_char))
    ;

  return m_info;
}
