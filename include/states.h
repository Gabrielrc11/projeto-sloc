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
};

/*!
 * @brief Curiosly Recurring Template Pattern based Singleton implementation.
 */
template <class Derived>
class Singleton {
public:
  static Derived& instance() {
    static Derived single;
    return single;
  };

  Singleton(const Singleton&) = delete;
  Singleton& operator=(const Singleton&) = delete;

protected:
  Singleton() = default;
  ~Singleton() = default;
};

#endif
