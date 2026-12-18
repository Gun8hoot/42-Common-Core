
#include "PmergeMe.hpp"
#include <exception>
#include <iostream>

int main(int argc, char **argv)
{
	try
	{
		PmergeMe m(argc, argv);

		m.run();
	}
	catch (...)
	{
		std::cerr << "Error" << std::endl;
	}
}
