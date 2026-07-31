#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <string>
#include <vector>
#include <fcntl.h>

#include "lexer/lexer.h"
#include "parser/parser.h"

int main()
{
  while (true)
  {
    std::cout << "rubix >> ";
    std::string input;
    if (!std::getline(std::cin, input))
    {
      break;
    }
    if (input.empty())
    {
      continue;
    }
    if (input == "exit")
    {
      break;
    }
    std::vector<Token> token = lexer(input);
    Commands cmd = parser(token);
    if (cmd.args.empty())
    {
      continue;
    }
    if (cmd.args[0] == "cd")
    {
      if (cmd.args.size() > 1)
      {
        if (chdir(cmd.args[1].c_str()) != 0)
        {
          perror("cd");
        }
      }
      continue;
    }

    pid_t rc = fork();
    if (rc < 0)
    {
      perror("fork failed.");
    }
    else if (rc == 0)
    {
      if (!cmd.output_redirection.empty())
      {
        int fd = open(cmd.output_redirection.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd == -1)
        {
          perror("cannot open file.");
          exit(EXIT_FAILURE);
        }
        if (dup2(fd, STDOUT_FILENO) == -1)
        {
          perror("dup2 failed.");
          close(fd);
          exit(EXIT_FAILURE);
        }
        close(fd);
      }

      std::vector<char *> exec_args;
      for (auto &arg : cmd.args)
      {
        exec_args.push_back(arg.data());
      }
      exec_args.push_back(nullptr);
      execvp(exec_args[0], exec_args.data());
      perror("execvp");
      exit(EXIT_FAILURE);
    }
    else
    {
      waitpid(rc, nullptr, 0);
    }
  }
  return 0;
}
