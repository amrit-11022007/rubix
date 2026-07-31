#pragma once

#include <vector>
#include <iostream>
#include "../lexer/lexer.h"

struct Commands 
{
  std::vector<std::string> args;
	std::string input_redirection;
	std::string output_redirection;
};

Commands parser(const std::vector<Token>& tokens);