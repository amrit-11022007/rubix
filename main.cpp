#include <iostream>
#include "executor/executor.h"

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
    Executor::execute(cmd);
  }
  return 0;
}
