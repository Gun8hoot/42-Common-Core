
#pragma once

#include <fstream>
#include <map>
#include <string>

class BitcoinExchange
{
	private:
		// The path to the file with every input file
		std::string						_input_filepath;
		// The stream who point the input file
		std::ifstream					_input_stream;
		// The stream who point the database file
		std::ifstream					_db_stream;
		// The hashmap who contain every input information about every line of the input file
		std::map<std::string, double>	_input;
		// The hashmap who contain every database information about every line of the database file
		std::map<std::string, double>	_db;

		void							_extractInput(void);
		void							_extractData(std::ifstream &stream, const std::string &sep, std::map<std::string, double> &map);
		void							_checkDate(const std::string &date);
		void							_checkValue(const double &value);
		void							_open(void);
	public:
		BitcoinExchange(void);
		BitcoinExchange(int argc, std::string filepath);
		BitcoinExchange(const BitcoinExchange &cpy);
		~BitcoinExchange(void);
		const BitcoinExchange			&operator=(const BitcoinExchange &cpy);

		void							run(void);
};
