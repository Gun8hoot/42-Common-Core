
#include "BitcoinExchange.hpp"
#include <stdexcept>
#include <iostream>

int main(int argc, char **argv)
{
	try
	{
		if (argc == 1)
			throw (std::runtime_error("could not open file."));

		BitcoinExchange	btc(argv[1]);

		btc.run();
	}
	catch (std::exception &err)
	{
		std::cerr << "Error: " << err.what() << std::endl;
		return (1);
	}
	return (0);
}
