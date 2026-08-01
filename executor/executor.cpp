#include <filesystem>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <iostream>
#include <string>

#include "executor.h"
#include "../lexer/lexer.h"
#include "../parser/parser.h"
#include "../utils/utils.h"

bool Executor::execute(const Commands &cmd)
{
  if (cmd.args.empty())
  {
    return true;
  }
  if (handle_builtin(cmd))
  {
    return true;
  }
  execute_external(cmd);
  return true;
}

bool Executor::handle_builtin(const Commands &cmd)
{
  if (cmd.args[0] == "cd")
  {
    try
    {
      if (cmd.args.size() > 1)
      {
        if (chdir(cmd.args[1].c_str()) != 0)
        {
          perror("cd");
        }
      }
      else
        Utils::emptycd();
    }
    catch (const std::filesystem::filesystem_error &e)
    {
      std::cerr << "cd: " << e.code().message() << '\n';
    }
    return true;
  }
  return false;
}

void Executor::execute_external(const Commands &cmd)
{
  pid_t rc = fork();
  if (rc < 0)
  {
    perror("fork failed.");
  }
  else if (rc == 0)
  {
    if (!cmd.output_redirection.empty())
    {
      FileDescriptor fd(open(cmd.output_redirection.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644));
      fd.outputRedirectionFunction();
    }
    if (!cmd.input_redirection.empty())
    {
      FileDescriptor fd(open(cmd.input_redirection.c_str(), O_RDONLY));
      fd.inputRedirectionFunction();
    }

    std::vector<const char *> exec_args = Utils::to_c_string(cmd.args);
    execvp(exec_args[0], const_cast<char **>(exec_args.data()));
    perror("execvp");
    exit(EXIT_FAILURE);
  }
  else
  {
    waitpid(rc, nullptr, 0);
  }
}