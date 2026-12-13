
#include "BitcoinExchange.hpp"
#include <cstddef>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <iostream>

// -- STATIC FUNCTION --
static std::string	extractDate(const std::string &str)
{
	std::string date;
	int year;
	int month;
	int day;

	date = str.substr(0, 10);
	// If the string is too small/big or did not contain digit and '-' only
	if (date.size() != 10 ||
			date.find_first_not_of("0123456789-") != std::string::npos)
		throw (std::runtime_error("bad input => " + date));

	// Convert the string into 3 int : One for year, one for the mount and one for the day
	year = (date[0] - '0' * 1000) + (date[1] - '0' * 100) + (date[2] - '0' * 10) + (date[3] - '0');
	month = (date[5] - '0' * 10) + (date[6] - '0');
	day = (date[8] - '0' * 10) + (date[9] - '0');

	// If the day is invalid
	if (day < 1 || day > 31 ||
			month < 1 ||month > 12)
		throw (std::runtime_error("bad input => " + date));
	// If the month is invalid
	return (date);
}

static double	extractValue(const std::string &str)
{
	std::size_t	pos = str.find("|");
	std::string	str_value;
	double		value;

	if (pos == std::string::npos)
		throw (std::runtime_error("not a positive number."));

	str_value = str.substr(pos, str.size() - pos);
	if (str_value.find_first_not_of("0123456789.") != std::string::npos)
	std::stringstream	ss(str_value);

	return (value);
}

// -- DESTRUCTOR --

BitcoinExchange::~BitcoinExchange(void)
{
	if (_stream.is_open())
		_stream.close();
};

// -- CONSTRUCTOR

BitcoinExchange::BitcoinExchange(void) :
	_filepath("")
{ ; };

BitcoinExchange::BitcoinExchange(std::string filepath) :
	_filepath(filepath)
{ ; }

BitcoinExchange::BitcoinExchange(const BitcoinExchange &cpy) :
	_filepath(cpy._filepath)
{ ; }

const BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange &cpy)
{
	if (&cpy != this)
		_filepath = cpy._filepath;
	return (*this);
}

// -- PRIVATE METHODE --

void	BitcoinExchange::_file2map(void)
{
	for (std::string line ; std::getline(_stream, line) ; )
	{
		try
		{
			_map[extractDate(line)] = value;
		}
		catch (std::runtime_error &ex)
		{
			std::cerr << ex.what() << std::endl;
		}
	}

}

// -- PUBLIC METHODE --

void BitcoinExchange::run(void)
{
	_stream.open(_filepath.c_str(), std::ios::in);
	if (!_stream.is_open())
		throw (std::runtime_error("could not open file."));

	for (std::string line ; std::getline(_stream, line) ; )
		{
			std::string	date;
			double		value;


			_map[date] = value;
		}
}
