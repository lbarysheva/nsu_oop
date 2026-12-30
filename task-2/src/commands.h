#ifndef CPP_COMMANDS_H
#define CPP_COMMANDS_H

#include <string>
#include "universe.h"
#include "view.h"

class Command {
public:
    virtual ~Command() = default;
    virtual bool exec(Universe& universe, ConsoleView& view) = 0;
};

class Tick : public Command {
private:
    int count_;

public:
    Tick(int count);
    bool exec(Universe& universe, ConsoleView& view) override;
};

class Dump : public Command {
private:
    std::string filename_;

public:
    Dump(const std::string& filename);
    bool exec(Universe& universe, ConsoleView& view) override;
};

class Exit : public Command {
public:
    bool exec(Universe& universe, ConsoleView& view) override;
};

class Help : public Command {
public:
    bool exec(Universe& universe, ConsoleView& view) override;
};

class InvalidCommand : public Command {
private:
    std::string message_;

public:
    InvalidCommand(const std::string& message);
    bool exec(Universe& universe, ConsoleView& view) override;
};

class EmptyCommand : public Command {
public:
    bool exec(Universe& universe, ConsoleView& view) override;
};

Command* parseCommand(const std::string& line);

#endif

