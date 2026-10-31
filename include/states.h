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

class Newline : public State, public Singleton<Newline> {
  friend class Singleton<Newline>;

  void read(Parser& parser, const char c) override;
};
class StartComment : public State, public Singleton<StartComment> {
  friend class Singleton<StartComment>;

  void read(Parser& parser, const char c) override;
};
class Source : public State, public Singleton<Source> {
  friend class Singleton<Source>;

  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
};
class SingleComment : public State, public Singleton<SingleComment> {
  friend class Singleton<SingleComment>;

  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
};
class StartMulti : public State, public Singleton<StartMulti> {
  friend class Singleton<StartMulti>;

  void read(Parser& parser, const char c) override;
};
class MultiComment : public State, public Singleton<MultiComment> {
  friend class Singleton<MultiComment>;

  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
};
class MultiDoc : public State, public Singleton<MultiDoc> {
  friend class Singleton<MultiDoc>;

  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
};
class EndMultiComment : public State, public Singleton<EndMultiComment> {
  friend class Singleton<EndMultiComment>;

  void read(Parser& parser, const char c) override;
};
class EndMultiDoc : public State, public Singleton<EndMultiDoc> {
  friend class Singleton<EndMultiDoc>;

  void read(Parser& parser, const char c) override;
};

#endif
