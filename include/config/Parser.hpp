#ifndef PARSER_HPP
#define PARSER_HPP

#include <vector>
#include <iostream>


struct Config;
struct LocationConfig;
struct ServerConfig;

enum TokenType
{
	WORD,
	OPEN_BRACE,
	CLOSED_BRACE,
	SEMICOLON
};

struct Token
{
	TokenType	_type;
	std::string _value;
	std::size_t	_line;

	Token(TokenType token_type, const std::string token_value, std::size_t token_line)
	: _type(token_type), _value(token_value), _line(token_line)
	{}
	std::string print_type() const
	{
		if(_type == SEMICOLON)
			return "SEMICOLON";
		if(_type == CLOSED_BRACE)
			return "CLOSED_BRACE";
		if(_type == OPEN_BRACE)
			return "OPEN_BRACE";
		return("WORD");
	}
};

class Parser
{
	private:
		const std::vector<Token>&	_tokens;//Tokens vector from tokenize()
		std::size_t					_current;//index for lookup, _current +1, current -1, gets next and previous?

		void 			advance();
		bool 			atEnd() const;
		const Token& 	currentToken() const;
		void 			expect(const std::string& expected);
		std::string 	consumeWord();


	public:
		Parser(const std::vector<Token>& tokens);
		Config 			parseConfig();
		
		//move to private TODO
		// 
		// 
		ServerConfig	parseServer();
		void 			parseDirective(ServerConfig& server);
		void			printDirective(ServerConfig& server);


		LocationConfig	parseLocation();
		void			parseLocationDirective(LocationConfig& location);


		// 
		int parsePort(std::string port);
		int parseHost(std::string host);


		const std::vector<Token>& getTokensVec() const;
		void printTokens();

			// look_at_next()??
			// get_current();??
};


#endif