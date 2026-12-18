
#include "PmergeMe.hpp"
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <chrono>

// --- STATIC FUNCTION ---

/*
 * @name   isInt
 * @brief  Check if our provided C-string arguments is a int
 * @param  The arguments
 * @return True if the argument is an int, if not it return false
 */
static bool	isInt(const std::string &argument)
{
	std::size_t	i = 0;

	for (
		;
		argument[i];
		i++
		)
	{
		if (!std::isdigit(argument[i]))
			return (false);
	}
	errno = 0;
	if (i > 10 || std::strtol(argument.c_str(), NULL, 10) > INT_MAX || errno == ERANGE)
		return (false);
	return (true);
}

// --- CONSTRUCTOR ---

/*
 * @name  PmergeMe
 * @brief PmergeMe class default constructor
 */
PmergeMe::PmergeMe(void) :
	_vec(),
	_deq()
{ ; }

/*
 * @name  PmergeMe
 * @brief PmergeMe class constructor
 * @param argc the number of arguments provided to our program
 * @param argv pointer who contain every arguments
 * @throw std::exception if something goes wrong during the construction, like if an
 *        invalid argument was provided
 */
PmergeMe::PmergeMe(const int &argc, char **argv) :
	_vec(),
	_deq()
{
	if (argc == 1)
		throw (std::exception());
	for (
		std::size_t i = 1;
		argv[i];
		i++
		)
	{
		std::stringstream	ss(argv[i]);
		std::string			token;

		while (ss >> token)
		{
			if (!isInt(token))
				throw (std::exception());
			_vec.push_back(std::atoi(token.c_str()));
		}
	}
}

// --- PUBLIC METHODES ---


#include <iostream>
void	PmergeMe::run()
{
	std::time
}
