
#include "BitcoinExchange.hpp"
#include <stdexcept>
#include <iostream>

int main(int argc, char **argv)
{
	try
	{
		BitcoinExchange	btc(argc, argv[1]);
		btc.run();
	}
	catch (std::exception &err)
	{
		std::cerr << "Error: could not open file." << std::endl;
		return (1);
	}
	return (0);
}
