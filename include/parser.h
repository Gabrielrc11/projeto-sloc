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
class Parser;

/*!
 * @brief State class for Parser Finite-state machine.
 */
class State {
protected:
  Parser* m_parser;  //< Back-reference to Parser.

public:
  virtual ~State() {};

  virtual void handle() = 0;
};
/*!
 * @brief Updater class for Parser Finite-state machine.
 */
class Updater : public State {
public:
  virtual ~Updater() {};

  virtual void update_info() = 0;
};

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

  void advance();
  void transition_to(State* state);
};

/// States with side effects to FileInfo
class Source : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class SingleDoc : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class MultiDoc : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class Raw : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class SingleComment : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class MultiComment : public Updater {
public:
  void handle() override;
  void update_info() override;
};

/// States with no side effects to FileInfo
class String : public State {
public:
  void handle() override;
};

class BeforeRaw : public State {
public:
  void handle() override;
};

class StartRaw : public State {
public:
  void handle() override;
};

class EndRaw : public State {
public:
  void handle() override;
};

class StartComment : public State {
public:
  void handle() override;
};

class EndMultiComment : public State {
public:
  void handle() override;
};

class EndMultiDoc : public State {
public:
  void handle() override;
};

#endif
