#include "lexer.h"
#include <iostream>
#include <string>

std::vector<Token> lexer(const std::string &input)
{
  std::vector<Token> tokens;
  size_t i = 0;
  while (i < input.length())
  {
    // Whitespaces
    if (std::isspace(input[i]))
    {
      i++;
      continue;
    }
    // pipes
    if (input[i] == '|')
    {
      tokens.push_back({TokenType::PIPE, "|"});
      i++;
      continue;
    }
    // Redirect out
    if (input[i] == '>' && (i + 1 >= input.length() || input[i + 1] != '>'))
    {
      tokens.push_back({TokenType::REDIRECT_OUT, ">"});
      i++;
      continue;
    }
    // Redirect in
    if (input[i] == '<' && (i + 1 >= input.length() || input[i + 1] != '<'))
    {
      tokens.push_back({TokenType::REDIRECT_IN, "<"});
      i++;
      continue;
    }
    // word
    std::string word;
    while (i < input.length() && !std::isspace(input[i]) && input[i] != '|' && input[i] != '>')
    {
      word += input[i];
      i++;
    }
    tokens.push_back({TokenType::WORD, word});
  }
  tokens.push_back({TokenType::END_OF_FILE, ""});
  return tokens;
}