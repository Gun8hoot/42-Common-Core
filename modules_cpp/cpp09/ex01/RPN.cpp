#include "RPN.hpp"
#include <cctype>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>

Rpn::Rpn(void) :
	_argc(0),
	_argv(NULL),
	_stack()
{ ; }

Rpn::Rpn(int argc, char **argv) :
	_argc(argc),
	_argv(argv),
	_stack()
{ ; }

Rpn::Rpn(const Rpn &cpy) :
	_argc(cpy._argc),
	_argv(cpy._argv),
	_stack(cpy._stack)
{ ; }

const Rpn &Rpn::operator=(const Rpn &cpy)
{
	if (this != &cpy)
	{
		this->_argc = cpy._argc;
		this->_argv = cpy._argv;
		this->_stack = cpy._stack;
	}
	return (*this);
}

Rpn::~Rpn(void)
{ ; }

bool	Rpn::_isNumber(const std::string &token) const
{
	return (token.size() == 1
		&& std::isdigit(static_cast<unsigned char>(token[0])));
}

bool	Rpn::_isOperator(const std::string &token) const
{
	return (token == "+" || token == "-" || token == "*" || token == "/");
}

int	Rpn::_convert(const std::string &token) const
{
	return (token[0] - '0');
}

void	Rpn::_calculate(char op)
{
	if (_stack.size() < 2)
		throw std::exception();

	int	rhs = _stack.top(); _stack.pop();
	int	lhs = _stack.top(); _stack.pop();

	if (op == '+')
		_stack.push(lhs + rhs);
	else if (op == '-')
		_stack.push(lhs - rhs);
	else if (op == '*')
		_stack.push(lhs * rhs);
	else if (op == '/')
	{
		if (rhs == 0)
			throw std::exception();
		_stack.push(lhs / rhs);
	}
	else
		throw std::exception();
}

int	Rpn::run(void)
{
	try
	{
		if (_argc != 2)
			throw std::exception();

		std::stringstream	ss(_argv[1]);
		std::string			token;

		while (ss >> token)
		{
			if (_isNumber(token))
				_stack.push(_convert(token));
			else if (_isOperator(token))
				_calculate(token[0]);
			else
				throw std::exception();
		}
		if (_stack.size() != 1)
			throw std::exception();
		std::cout << _stack.top() << std::endl;
	}
	catch (const std::exception &ex)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	return (0);
}
