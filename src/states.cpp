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
  if (c == '/') {
    parser.transition(StartComment::instance());
    return;
  }

  if (not std::isspace(c))
    parser.transition(Source::instance());
};

void Source::read(Parser& parser, const char c) {
  if (c == '\n') {
    parser.transition(Newline::instance());
    return;
  }

  if (c == '/')
    parser.transition(StartComment::instance());
}

void StartComment::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(SingleComment::instance());
    return;
  }

  if (c == '*')
    parser.transition(StartMulti::instance());
}

void SingleComment::read(Parser& parser, const char c) {
  if (c == '\n')
    parser.transition(Newline::instance());
}

void StartMulti::read(Parser& parser, const char c) {
  if (c == '*' or c == '!') {
    parser.transition(MultiDoc::instance());
    return;
  }

  if (c == '\n')
    parser.info().n_comments++;

  parser.transition(MultiComment::instance());
}

void MultiComment::read(Parser& parser, const char c) {
  if (c == '\n') {
    parser.transition(MultiComment::instance());
    return;
  }

  if (c == '*')
    parser.transition(EndMultiComment::instance());
}
void MultiDoc::read(Parser& parser, const char c) {
  if (c == '\n') {
    parser.transition(MultiDoc::instance());
    return;
  }

  if (c == '*')
    parser.transition(EndMultiDoc::instance());
}

void EndMultiDoc::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(Newline::instance());
    return;
  }

  parser.soft_transition(MultiDoc::instance());
}
void EndMultiComment::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(Newline::instance());
    return;
  }

  parser.soft_transition(MultiComment::instance());
}

void Source::enter(Parser& parser) { parser.info().n_loc++; }
void SingleComment::enter(Parser& parser) { parser.info().n_comments++; }
void MultiComment::enter(Parser& parser) { parser.info().n_comments++; }
void MultiDoc::enter(Parser& parser) { parser.info().n_docblocks++; }
