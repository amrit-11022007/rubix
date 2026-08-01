#pragma once

#include <vector>
#include <iostream>

enum class TokenType
{
	WORD,
	PIPE,
	REDIRECT_OUT,
	REDIRECT_IN,
	END_OF_FILE
};

struct Token
{
	TokenType type;
	std::string value;
};

std::vector<Token> lexer(const std::string &input);