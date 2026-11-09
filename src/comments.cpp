/*!
 * @file comments.cpp
 * @brief Implementation of Comment states.
 *
 * @see states.h
 */

#include "states.h"
#include "parser.h"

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

  if (c == '*') {
    parser.set_previous(this->instance());
    parser.transition(EndBlock::instance());
    return;
  }
}

void BlockDoc::read(Parser& parser, const char c) {
  if (c == '\n') {
    parser.info().n_lines++;
    parser.transition(BlockDoc::instance());
    return;
  }

  if (c == '*') {
    parser.set_previous(this->instance());
    parser.transition(EndBlock::instance());
    return;
  }
}

void EndBlock::read(Parser& parser, const char c) {
  if (c == '/') {
    parser.transition(Content::instance());
    return;
  }

  if (c == '\n') {
    parser.info().n_lines++;
    parser.transition(parser.previous());
    return;
  }

  parser.soft_transition(parser.previous());
}

void SingleComment::enter(Parser& parser) { parser.info().n_comments++; }
void BlockComment::enter(Parser& parser) { parser.info().n_comments++; }
void BlockDoc::enter(Parser& parser) { parser.info().n_docblocks++; }
