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
   * @brief Constructs a FileInfo from file.
   *
   * @param file File stream to be parsed.
   * @return A FileInfo from the provided file.
   */
  static FileInfo from_file(std::ifstream file);

private:
  /*!
   * @brief States for Parser Finite State Machine.
   */
  enum state_e : uint8_t {
    SOURCE = 0,       //< Source code.
    STRING,           //< String.
    RAW_STRING,       //< Raw string.
    SINGLE_COMMENT,   //< Single line comment.
    MULTI_COMMENT,    //< Multiple line comment.
    DOXYGEN_COMMENT,  //< Doxygen comment.
    UNDEFINED         //< Undefined state.
  };

  /*!
   * @brief Tokens for characters which could trigger a state change.
   *
   * Tokens are sorted in ASCII table ordering.
   */
  enum token_e : uint8_t {
    END_OF_FILE = 0,    //< EOF.
    LINE_FEED,          //< New line \n.
    EXCLAMATION,        //< Exclamation mark !.
    QUOTATION,          //< Quotation mark ".
    LEFT_PARENTHESIS,   //< Left parenthesis (.
    RIGHT_PARENTHESIS,  //< Right parenthesis ).
    ASTERISK,           //< Asterisk *.
    SLASH,              //< Slash /.
    LESS_THAN,          //< Less than mark <.
    UPPER_R,            //< Uppercase R.
    BACKSLASH           //< Backslash \.
  };

  std::istream& m_input;  //< Input stream reference.
  state_e m_state;        //< Current state.
  token_e m_token;        //< Last token read.

  explicit Parser(std::istream& input)
      : m_input{ input }, m_state{ SOURCE }, m_token{ END_OF_FILE } {}

  void parse();
};

#endif
