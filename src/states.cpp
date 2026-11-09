/*!
 * @file states.cpp
 * @brief Implementation of States handlers and updaters.
 *
 * @see states.h
 */

#include "states.h"
#include <cctype>
#include "parser.h"

void Empty::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(StartComment::instance());
    return;
  }

  if (c == '\"') {
    parser.info().n_loc++;
    parser.transition(String::instance());
    return;
  }

  if (c == '\n') {
    parser.info().n_blank++;
    parser.transition(Empty::instance());
    return;
  }

  if (not std::isspace(c))
    parser.transition(Source::instance());
};

void Content::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(StartComment::instance());
    return;
  }

  if (c == '\n') {
    parser.transition(Empty::instance());
    return;
  }

  if (not std::isspace(c))
    parser.transition(Source::instance());
};

void Source::read(Parser& parser, const char c) {
  if (c == '\n') {
    parser.transition(Empty::instance());
    return;
  }

  if (c == 'R') {
    parser.transition(PrefixRawString::instance());
    return;
  }

  if (c == '\"') {
    parser.transition(String::instance());
    return;
  }

  if (c == '\'') {
    parser.transition(Char::instance());
    return;
  }

  if (c == '/')
    parser.transition(StartComment::instance());
}

void Empty::enter(Parser& parser) { parser.info().n_lines++; }
void Source::enter(Parser& parser) { parser.info().n_loc++; }
