#include "parser.h"

Commands parser(const std::vector<Token> &tokens)
{
	Commands cmd;
	for (size_t i = 0; i < tokens.size(); ++i)
	{
		if (tokens[i].type == TokenType::END_OF_FILE)
			break;
		if (tokens[i].type == TokenType::REDIRECT_OUT)
		{
			if (i + 1 < tokens.size() && tokens[i + 1].type == TokenType::WORD)
			{
				cmd.output_redirection = tokens[i + 1].value;
				i++;
			}
		}
		else if (tokens[i].type == TokenType::REDIRECT_IN)
		{
			if (i + 1 < tokens.size() && tokens[i + 1].type == TokenType::WORD)
			{
				cmd.input_redirection = tokens[i + 1].value;
				i++;
			}
		}
		else if (tokens[i].type == TokenType::WORD)
		{
			cmd.args.push_back(tokens[i].value);
		}
	}
	return cmd;
}