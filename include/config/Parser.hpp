#include <vector>


struct Token;

class Parser
{
	private:
		const std::vector<Token>& _tokens;//Tokens vector from tokenize()
		std::size_t			_current;//index for lookup, _current +1, current -1, gets next and previous?

	public:
		Parser(const std::vector<Token>& tokens)
		: _tokens(tokens), _current(0)
		{} 
			// look_at_next()??
			// get_current();??


};
