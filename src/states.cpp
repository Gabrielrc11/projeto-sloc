/*!
 * @file states.cpp
 * @brief Implementation of States handlers and updaters.
 *
 * @see states.h
 */

#include "states.h"
#include <cctype>
#include "parser.h"

void Newline::read(Parser& parser, const char c) {
  if (c == '/')
    parser.transition(StartComment::instance());
  if (not std::isspace(c))
    parser.transition(Source::instance());
};

void StartComment::read(Parser& parser, const char c) {}

void Source::read(Parser& parser, const char c) {
  if (c == '\n')
    parser.transition(Newline::instance());
}
void Source::enter(Parser& parser) { parser.info().n_loc++; }
