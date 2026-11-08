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

void Escape::read(Parser& parser, [[maybe_unused]] const char c) {
  parser.transition(parser.fallback());
  return;
}

void StartComment::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(SingleComment::instance());
    return;
  }

  if (c == '*') {
    parser.transition(StartBlock::instance());
    return;
  }
}

void SingleComment::read(Parser& parser, const char c) {
  if (c == '\n')
    parser.transition(Empty::instance());
}

void StartBlock::read(Parser& parser, const char c) {
  if (c == '*') {
    parser.transition(StartDocBlock::instance());
    return;
  }

  if (c == '!') {
    parser.transition(BlockDoc::instance());
    return;
  }

  if (c == '\n')
    parser.info().n_comments++;

  parser.transition(BlockComment::instance());
}

void StartDocBlock::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.info().n_comments++;
    parser.soft_transition(Content::instance());

    return;
  }

  parser.transition(BlockDoc::instance());
}

void BlockComment::read(Parser& parser, const char c) {
  if (c == '\n') {
    parser.info().n_lines++;
    parser.transition(BlockComment::instance());
    return;
  }

  if (c == '*')
    parser.transition(EndBlockComment::instance());
}
void BlockDoc::read(Parser& parser, const char c) {
  if (c == '\n') {
    parser.info().n_lines++;
    parser.transition(BlockDoc::instance());
    return;
  }

  if (c == '*')
    parser.transition(EndBlockDoc::instance());
}

void EndBlockDoc::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(Content::instance());
    return;
  }

  if (c == '\n') {
    parser.transition(BlockDoc::instance());
    return;
  }

  parser.soft_transition(BlockDoc::instance());
}
void EndBlockComment::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(Content::instance());
    return;
  }

  if (c == '\n') {
    parser.transition(BlockComment::instance());
    return;
  }

  parser.soft_transition(BlockComment::instance());
}

void Empty::enter(Parser& parser) { parser.info().n_lines++; }
void Source::enter(Parser& parser) { parser.info().n_loc++; }
void SingleComment::enter(Parser& parser) { parser.info().n_comments++; }
void BlockComment::enter(Parser& parser) { parser.info().n_comments++; }
void BlockDoc::enter(Parser& parser) { parser.info().n_docblocks++; }
