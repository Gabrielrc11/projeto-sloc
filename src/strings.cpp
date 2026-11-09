/*!
 * @file strings.cpp
 * @brief Implementation of String states.
 *
 * @see states.h
 */

#include "parser.h"
#include "states.h"

void PrefixRawString::read(Parser& parser, const char c) {
  if (c == '\"') {
    parser.transition(StartRawString::instance());
    return;
  }

  parser.soft_transition(Source::instance());
}

void StartRawString::read(Parser& parser, const char c) {
  if (c == '(') {
    parser.transition(RawString::instance());
    return;
  }

  parser.soft_transition(Source::instance());
}

void RawString::read(Parser& parser, const char c) {
  if (c == ')') {
    parser.transition(EndRawString::instance());
    return;
  }

  if (c == '\n') {
    parser.info().n_loc++;
    parser.info().n_lines++;
  }
}

void EndRawString::read(Parser& parser, const char c) {
  if (c == '\"') {
    parser.soft_transition(Source::instance());
    return;
  }

  parser.transition(RawString::instance());
}

void String::read(Parser& parser, const char c) {
  if (c == '\\') {
    parser.set_previous(this->instance());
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
    parser.set_previous(this->instance());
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

  parser.transition(parser.previous());
  return;
}
