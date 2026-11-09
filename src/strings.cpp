/*!
 * @file strings.cpp
 * @brief Implementation of String states.
 *
 * @see states.h
 */

#include "parser.h"
#include "states.h"

void String::read(Parser& parser, const char c) {
  if (c == '\\') {
    parser.set_fallback(this->instance());
    parser.transition(Escape::instance());
    return;
  }

  if (c == '\"') {
    parser.soft_transition(Source::instance());
    return;
  }
}

void Char::read(Parser& parser, const char c) {
  if (c == '\\') {
    parser.set_fallback(this->instance());
    parser.transition(Escape::instance());
    return;
  }

  if (c == '\'') {
    parser.soft_transition(Source::instance());
    return;
  }
}

void Escape::read(Parser& parser, const char c) {
  if (c == '\n') {
    parser.info().n_loc++;
    parser.info().n_lines++;
  }

  parser.transition(parser.fallback());
  return;
}
