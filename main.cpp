#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <string>
#include <vector>
#include <sstream>

std::vector<std::string> lexer(const std::string& input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string word;
    while (ss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}

int main() {
  while (true) {
    std::cout << "rubix >>";
    std::string input;
    if (!std::getline(std::cin, input)) {
      break;
    }
    if (input.empty()) {
      continue;
    }
    if (input == "exit") {
      break;
    }
    pid_t rc = fork();
    if (rc < 0) {
      std::cerr << "Some error occured, try again." << '\n';
      exit(1);
    } else if (rc == 0) {
      std::vector<std::string> getTokens = lexer(input);
      if (getTokens[0] == "cd") {
        if (getTokens.size() > 1) {
          if (chdir(getTokens[1].c_str()) != 0) {
            perror("cd");
          }
        }
        continue;
      }
      std::vector<char*> args;
      for (auto& arg: getTokens) {
        args.push_back(arg.data());
      }
      args.push_back(nullptr);
      execvp(args[0], args.data());
      perror("execvp");
      exit(1);
    } else {
      waitpid(rc, nullptr, 0);
    }
  }
  return 0;
}
