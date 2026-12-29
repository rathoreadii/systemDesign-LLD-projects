#pragma once

// Command Interface for Undo/Redo operations
class Command
{
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};