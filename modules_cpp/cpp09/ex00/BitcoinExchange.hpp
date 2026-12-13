
#pragma once

#include <fstream>
#include <map>
#include <string>

class BitcoinExchange
{
	private:
		std::string						_filepath;
		std::ifstream					_stream;
		std::map<std::string, double>	_map;

		void							_file2map(void);
	public:
		BitcoinExchange(void);
		BitcoinExchange(std::string filepath);
		BitcoinExchange(const BitcoinExchange &cpy);
		~BitcoinExchange(void);
		const BitcoinExchange			&operator=(const BitcoinExchange &cpy);

		void							run(void);
};
