/*!
 * @file parser.cpp
 * @brief Implementation of Parser.
 *
 * @see parser.h
 */

#include "parser.h"
#include "file_info.h"
#include "states.h"

FileInfo Parser::from_file(std::ifstream& file) {
  Parser parser{ file };
  return parser.parse();
}

void Parser::transition(State& state) {
  m_state = &state;
  m_state->enter(*this);
}

void Parser::soft_transition(State& state) { m_state = &state; }

void Parser::set_previous(State& state) { m_previous = &state; }

State& Parser::previous() { return *m_previous; }

FileInfo& Parser::info() { return m_info; }

Parser::Parser(std::istream& input)
    : m_input{ input }, m_info{}, m_state{ &Empty::instance() }, m_previous{ &Empty::instance() } {}

FileInfo Parser::parse() {
  char last{};
  while (m_input.get(last))
    m_state->read(*this, last);

  return m_info;
}
