/*!
 * @file parser.h
 * @brief Definition of Parser Class.
 */

#ifndef PARSER_H
#define PARSER_H

#include <cstdint>
#include <fstream>
#include <istream>
#include "file_info.h"

/*!
 * @brief File parser.
 */
class Parser {
public:
  /*!
   * @brief States for Parser Finite State Machine.
   */
  enum state_e : uint8_t {
    SOURCE = 0,            //< Source code.
    STRING,                //< String ["].
    PRE_RAW_STRING,        //< Init of raw string [R].
    START_RAW_STRING,      //< Mid of raw string ["].
    RAW_STRING,            //< Raw string [(].
    END_RAW_STRING,        //< End of raw string [)].
    START_SINGLE_COMMENT,  //< Init of single line comment [/].
    SINGLE_COMMENT,        //< Single line comment [/].
    START_MULTI_COMMENT,   //< Start of multiple line comment [*].
    MULTI_COMMENT,         //< Multiple line comment [/].
    END_MULTI_COMMENT,     //< Multiple line comment [*].
    DOXYGEN_COMMENT,       //< Doxygen comment [!] or [*].
    UNDEFINED              //< Undefined state.
  };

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
  state_e m_state;        //< Current state.
  char m_char;            //< Last char read.

  explicit Parser(std::istream& input) : m_input{ input }, m_info{}, m_state{ SOURCE }, m_char{} {}

  FileInfo parse();
};

#endif
