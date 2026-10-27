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

  /*!
   * @brief Returns last char read.
   *
   * @return Last char read.
   */
  char get_char() const;

  /*!
   * @brief Transitions parser into another state.
   *
   * @param state Pointer to new state.
   */
  void transition_to(State* state);

  /*!
   * @brief Parser destructor.
   */
  ~Parser();

private:
  std::istream& m_input;  //< Input stream reference.
  FileInfo m_info;        //< Collected File Info.
  State* m_state;         //< Pointer to current state.
  char m_char;            //< Last char read.

  explicit Parser(std::istream& input);

  FileInfo parse();
};

#endif
