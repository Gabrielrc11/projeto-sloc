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

class Empty : public State, public Singleton<Empty> {
  friend class Singleton<Empty>;

  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
};
class Content : public State, public Singleton<Content> {
  friend class Singleton<Content>;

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
class String : public State, public Singleton<String> {
  friend class Singleton<String>;

  void read(Parser& parser, const char c) override;
};
class PrefixRawString : public State, public Singleton<PrefixRawString> {
  friend class Singleton<PrefixRawString>;

  void read(Parser& parser, const char c) override;
};
class StartRawString : public State, public Singleton<StartRawString> {
  friend class Singleton<StartRawString>;

  void read(Parser& parser, const char c) override;
};
class RawString : public State, public Singleton<RawString> {
  friend class Singleton<RawString>;

  void read(Parser& parser, const char c) override;
};
class EndRawString : public State, public Singleton<EndRawString> {
  friend class Singleton<EndRawString>;

  void read(Parser& parser, const char c) override;
};
class Char : public State, public Singleton<Char> {
  friend class Singleton<Char>;

  void read(Parser& parser, const char c) override;
};
class Escape : public State, public Singleton<Escape> {
  friend class Singleton<Escape>;

  void read(Parser& parser, const char c) override;
};

class SingleComment : public State, public Singleton<SingleComment> {
  friend class Singleton<SingleComment>;

  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
};
class StartBlock : public State, public Singleton<StartBlock> {
  friend class Singleton<StartBlock>;

  void read(Parser& parser, const char c) override;
};
class BlockComment : public State, public Singleton<BlockComment> {
  friend class Singleton<BlockComment>;

  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
};
class StartDocBlock : public State, public Singleton<StartDocBlock> {
  friend class Singleton<StartDocBlock>;

  void read(Parser& parser, const char c) override;
};
class BlockDoc : public State, public Singleton<BlockDoc> {
  friend class Singleton<BlockDoc>;

  void enter(Parser& parser) override;
  void read(Parser& parser, const char c) override;
};
class EndBlock : public State, public Singleton<EndBlock> {
  friend class Singleton<EndBlock>;

  void read(Parser& parser, const char c) override;
};

#endif
