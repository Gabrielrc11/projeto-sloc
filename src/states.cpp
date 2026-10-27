/*!
 * @file states.cpp
 * @brief Implementation of States handlers and updaters.
 *
 * @see states.h
 */

#include "states.h"
#include "parser.h"

void Start::handle() {
  if (m_parser->get_char() == '/')
    m_parser->transition_to(new StartComment);
  else
    m_parser->transition_to(new Source);
}
