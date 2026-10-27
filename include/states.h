/*!
 * @file states.h
 * @brief Definition of Finite-State machine for File Parser.
 */

#ifndef STATES_H
#define STATES_H

class Parser;

/*!
 * @brief State class for Parser Finite-state machine.
 */
class State {
protected:
  Parser* m_parser;  //< Back-reference to Parser.

public:
  virtual ~State() {};

  void set_parser(Parser* parser) { m_parser = parser; }

  virtual void handle() = 0;
};
/*!
 * @brief Updater class for Parser Finite-state machine.
 */
class Updater : public State {
public:
  virtual ~Updater() {};

  virtual void update_info() = 0;
};

/// States with side effects to FileInfo
class Source : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class SingleDoc : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class MultiDoc : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class Raw : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class SingleComment : public Updater {
public:
  void handle() override;
  void update_info() override;
};
class MultiComment : public Updater {
public:
  void handle() override;
  void update_info() override;
};

/// States with no side effects to FileInfo
class Start : public State {
public:
  void handle() override;
};
class String : public State {
public:
  void handle() override;
};

class BeforeRaw : public State {
public:
  void handle() override;
};

class StartRaw : public State {
public:
  void handle() override;
};

class EndRaw : public State {
public:
  void handle() override;
};

class StartComment : public State {
public:
  void handle() override;
};

class EndMultiComment : public State {
public:
  void handle() override;
};

class EndMultiDoc : public State {
public:
  void handle() override;
};

#endif
