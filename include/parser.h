/*!
 * @file parser.h
 * @brief Implementation of Parser Class
 */

#include <cstdint>

class Parser {
public:
  /*!
   * @brief States for Parser State Machine.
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
};
