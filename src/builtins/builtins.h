#ifndef MINI_SHELL_BUILTINS_H
#define MINI_SHELL_BUILTINS_H

#include <string>
#include <vector>

enum class BuiltinResult {
    NotBuiltin,
    Handled,
    ExitRequested
};

bool isBuiltin(const std::string& name);

// args[0] is the command name. The caller must first check pipeline,
// redirection, and background restrictions. Runs in the calling process.
// Handled reports recognition. status receives the command result.
// An exit request preserves the previous status.
BuiltinResult dispatchBuiltin(const std::vector<std::string>& args, int& status);

#endif
