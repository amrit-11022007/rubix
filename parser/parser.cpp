#include "parser.h"

Commands parser(const std::vector<Token>& tokens) {
	Commands cmd;
	for (const auto& token: tokens) {
		if (token.type == TokenType::END_OF_FILE) {
			break;
		}
		if (token.type == TokenType::WORD) {
			cmd.args.push_back(token.value);
		}
	}
	return cmd;
}