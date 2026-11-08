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
   * @brief Transitions parser into another state.
   *
   * @param state Pointer to new state.
   */
  void transition(State& state);

  /*!
   * @brief Transitions parser into another state, without side-effects.
   *
   * @param state Pointer to new state.
   */
  void soft_transition(State& state);

  /*!
   * @brief Set parser's fallback state.
   *
   * @param state Pointer to new fallback state.
   */
  void set_fallback(State& state);

  /*!
   * @brief Returns reference to current fallback state.
   *
   * @param Reference to fallback state.
   */
  State& fallback();

  /*!
   * @brief Returns reference to underlying FileInfo.
   *
   * @param Reference to underlying FileInfo.
   */
  FileInfo& info();

private:
  std::istream& m_input;  //< Input stream reference.
  FileInfo m_info;        //< Collected File Info.
  State* m_state;         //< Pointer to current state.
  State* m_fallback;      //< Pointer to fallback state.

  explicit Parser(std::istream& input);

  FileInfo parse();
};

#endif
