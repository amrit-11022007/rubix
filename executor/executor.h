#pragma once

#include "../parser/parser.h"

class Executor
{
public:
  static bool execute(const Commands &cmd);

private:
  static bool handle_builtin(const Commands &cmd);
  static void execute_external(const Commands &cmd);
};