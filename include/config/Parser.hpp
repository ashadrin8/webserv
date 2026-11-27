#ifndef PARSER_HPP
#define PARSER_HPP

#include <vector>
#include <iostream>
#include "Config.hpp"
#include <optional> //for an optional token


// struct Config;
// struct LocationConfig;
// struct ServerConfig;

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

struct ListenAddress
{
	std::string host;
	int			port;
};

struct ServerDirectiveState
{
	bool		listen = false;
	bool		server_name = false;

	bool		root = false;
	bool		index = false;
	bool		client_max_body_size = false;
	bool		autoindex = false;
	bool		return_ = false;
	bool		methods = false;
	bool		cgi = false;
};

struct LocationDirectiveState
{
	bool		root = false;
	bool		index = false;
	bool		client_max_body_size = false;
	bool		autoindex = false;
	bool		return_ = false;
	bool		methods = false;
	bool		cgi = false;
	bool		upload = false;
};

struct ParsedLocation
{
	LocationConfig			config;
	LocationDirectiveState	loc_state;
	size_t					declaration_line;
};

class Parser
{
	private:
		const std::vector<Token>	_tokens;//Tokens vector from tokenize()
		std::size_t					_current;//index for lookup

		static std::vector<Token>	tokenize(std::istream& input);
		void 						advance();
		bool 						atEnd() const;
		size_t						currentLine() const;
		const Token& 				currentToken() const;
		void 						expect(const std::string& expected);
		Token						consumeWordToken();


	public:
	// Parser(const std::vector<Token>& tokens);
	Parser(std::istream& input);
	Config 			parseConfig();
		
		//move to private TODO
		// 
		// 
		ServerConfig	parseServer();
		void 			parseServerDirective(ServerConfig& server, ServerDirectiveState& state);
		std::string		parseRootDirective();
		size_t 			parseMaxBodySizeDirective();
		void			printServerDirective(ServerConfig& server);

// INDEX
		std::string 	parseIndexDirective();
		ParsedLocation	parseLocation();
		void			parseLocationDirective(LocationConfig& location, LocationDirectiveState& loc_state);

		

// LISTEN
		void			parseListenDirective(ServerConfig& server);
		ListenAddress	parseListenAddress(const Token& token);
		int 			parsePort(const std::string& portString, int line);


// SERVER_NAME
		void 			parseServerNameDirective(ServerConfig& server);
		bool 			hasServerName(const ServerConfig& server, const std::string& name)const;


// ROOT
		void			validateRoot(const std::string& path, bool autoindex, size_t line) const;

// CLIENT_MAX_BODY_SIZE

		size_t			parseNum(const std::string& value, size_t line);

// AUTOINDEX
		bool			parseAutoindexDirective();

// ERROR_PAGE
		void 				parseErrorPageDirective(std::map<int, std::string>& error_pages);
		// void 				parseErrorPageDirective(ServerConfig& server);
		std::vector<int>	parseErrorPageCodes(const std::vector<Token>& err_code_tokens) const;
		// void				validateErrorPageDuplicates(const ServerConfig& server, const std::vector<int>& codes, const std::vector<Token>& err_code_tokens) const;
		void 				validateErrorPageDuplicates(std::map<int, std::string>& error_pages, const std::vector<int>& codes, const std::vector<Token>& err_code_tokens) const;
		void				mergeErrorPages(const std::map<int, std::string>& srv_error_pages, std::map<int, std::string>& loc_error_pages);

		
// LOCATION
		std::string			validateURI(const Token& token);
		void				validateRegexURI(const Token& token, LocationConfig& location);
		
		std::vector<std::string> parseMethodsDirective();
		std::vector<std::string> parseMethods(const std::vector<Token>& method_tokens);
		bool isValidMethod(const std::string& method);
		bool isDuplicateMethod(const std::vector<std::string>& valid_methods, const std::string& method);
		void resolveLocationState(ServerConfig& server, const std::vector<ParsedLocation>& parsed_locations);
		void validateServerConfig(const ServerConfig& server, size_t server_line);
		bool isDuplicateLocation(const std::vector<ParsedLocation>& parsed_locations, const ParsedLocation& location);


// REDIRECT
		ReturnConfig	parseReturnDirective();
		int 			parseReturnCode(const Token& code_token);
		std::string		validateRedirectPath(const Token& token);	

		bool 	lookslikeIPv4(const std::string& host);
		bool 	isValidIPv6(const std::string& host);
		bool 	isValidIPv4(const std::string& host);

// CGI
		bool	parseCGIDirective();
		void	parseCgiInterpreter(ServerConfig& server);

// UPLOAD
		bool	parseUploadDirective();

		const std::vector<Token>& getTokensVec() const;
		void printTokens();
};





void printConfig(Config& config);


#endif