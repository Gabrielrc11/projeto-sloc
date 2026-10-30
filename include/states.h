/*!
 * @file states.h
 * @brief Definition of Finite-State machine for File Parser.
 */

#ifndef STATES_H
#define STATES_H

// Forward declaration of Parser to avoid cyclic dependency.
class Parser;

/*!
 * @brief State class for Parser Finite-state machine.
 */
class State {
public:
  virtual void enter([[maybe_unused]] Parser& parser) {};
  virtual void read(Parser& parser, const char c) = 0;
  virtual void exit([[maybe_unused]] Parser& parser) {};
  virtual ~State() {};
};

class Source : public State {
public:
  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
  static Source& instance();

private:
  Source() {};
};

#endif
