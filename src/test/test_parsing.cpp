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

//char by char?
std::vector<Token> tokenize(char* input)
{
	std::ifstream file(input);
	if(!file)
		throw std::runtime_error("Couldnt open file");
	
	std::vector<Token> tokens;
	// std::size_t line = 1;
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

void print_tokens(std::vector<Token>& tokens)
{
	for(auto i = tokens.begin(); i != tokens.end(); ++i)
	{
		std::cout << i->value << std::endl;
	}
}

std::vector<Token> tokenize_3(std::istream& input)
{
	std::string line;
	std::vector<Token> tokens;
	std::size_t line_num = 0;

	while (std::getline(input, line))
	{
		++line_num;
		std::string processed;

		for (std::size_t i = 0; i < line.size(); i++)
		{
			char c = line[i];
			
			//if comment skip line
			if (c == '#')
				break;

			// std::cout << "DEBUG: AFTER COMMENT" << std::endl;

			//if this add spaces
			if (c == '{' || c == '}' || c == ';')
			{
				processed += ' ';
				processed += c;
				processed += ' ';
			}
			else
				processed += c;
			//printitout	
		}
		//do something with processed
		std::stringstream ss(processed);//splits on whitespace
		std::string word;

		//TODO: REFACTOR INTO PICK TYPE
		while (ss >> word)
		{
			TokenType type = WORD;
			if (word == "{")
				type = OPEN_BRACE;
			else if(word == "}")
				type = CLOSED_BRACE;
			else if (word == ";")
				type = SEMICOLON;
				
			tokens.push_back(Token(type, word, line_num));
			// std::cout << word << std::endl;
		}
	}
	return tokens;
}

std::vector<Token> tokenize_2(std::istream& input)
{
	std::vector<Token>	token_vec;
	std::string			line;
	std::size_t			line_num = 0;

	// add_spaces(input);

	while (std::getline(input, line))
	{
		std::cout << "line_num: " <<  line_num << std::endl;
		++line_num;
	}


	return token_vec;
}





int main(int ac, char** av)
{
	if (ac != 2)
	{
		std::cerr << "Missing config" << std::endl;
	}


	// TEMPORARY
	// 
	// 
		std::ifstream file(av[1]);
		if(!file)
			throw std::runtime_error("Couldnt open file");

	// std::string file_contents{std::istreambuf_iterator<char>{file}, std::istreambuf_iterator<char>{}};//read the whole file without sstream

	// 
	// 
	// 

	try
	{
		// tokenize_3(file);
		std::vector<Token> token_vec = tokenize_3(file);
		print_tokens(token_vec);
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