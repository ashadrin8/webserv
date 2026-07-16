#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>


enum TokenType
{
	WORD,
	OPEN_BRACE,
	CLOSED_BRACE,
	SEMICOLON
};

struct Token
{
	TokenType	type;
	std::string value;
	std::size_t	line;

	Token(TokenType token_type, const std::string token_value, std::size_t token_line)
	: type(token_type), value(token_value), line(token_line)
	{}
};

std::vector<Token> tokenize(char* input)
{
	std::ifstream file(input);
	if(!file)
		throw std::runtime_error("Couldnt open file");
	
	std::vector<Token> tokens;
	// std::stringstream ss;
	// ss << file.rdbuf();
	// std::string file_contents = ss.str();

	std::string file_contents{std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}};//read the whole file without sstream

	for (std::size_t i = 0; i < file_contents.size(); i++)
	{
		char c = file_contents[i];
		std::cout << c << "	ind:	" << i << std::endl;

		//CREATE TOKENS
		//PUSH TOKEN
	}
	return tokens;	
}





int main(int ac, char** av)
{
	if (ac != 2)
	{
		std::cerr << "Missing config" << std::endl;
	}

	try
	{
		std::vector<Token> token_vec = tokenize(av[1]);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
	





	// std::ifstream file(av[1]);

	// std::stringstream ss;
	// ss << file.rdbuf();

	// std::string token;
	// while (ss >> token)
	// {
	// 	std::cout << token << std::endl;
	// }

	return 0;
}