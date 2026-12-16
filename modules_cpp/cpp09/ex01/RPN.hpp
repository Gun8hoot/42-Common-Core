#pragma once
#include <stack>
#include <string>

class Rpn
{
	private:
		int				_argc;
		char			**_argv;
		std::stack<int>	_stack;

		bool			_isNumber(const std::string &token) const;
		bool			_isOperator(const std::string &token) const;
		int				_convert(const std::string &token) const;
		void			_calculate(char op);

	public:
		Rpn(void);
		Rpn(int argc, char **argv);
		Rpn(const Rpn &cpy);
		const Rpn &operator=(const Rpn &cpy);
		~Rpn(void);

		int				run(void);
};
