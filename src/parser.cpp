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

char Parser::get_char() const { return m_char; }

void Parser::transition_to(State* state) {
  if (m_state)
    delete m_state;

  m_state = state;
  m_state->set_parser(this);
}

Parser::~Parser() { delete m_state; }

Parser::Parser(std::istream& input) : m_input{ input }, m_info{}, m_state{ new Start }, m_char{} {
  m_state->set_parser(this);
}

FileInfo Parser::parse() {
  while (m_input.get(m_char))
    m_state->handle();

  return m_info;
}
