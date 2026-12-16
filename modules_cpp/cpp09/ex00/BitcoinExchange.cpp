
#include "BitcoinExchange.hpp"
#include <cctype>
#include <cstddef>
#include <exception>
#include <fstream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <iostream>
#include <cstdlib>

// -- STATIC FUNCTION --

static double		convertToDouble(const std::string &str)
{
	double	value;
	char	*ptr;
	errno = 0;

	value = std::strtod(str.c_str(), &ptr);
	if (errno == ERANGE)
		throw (std::runtime_error("too large number."));
	return (value);
}

static std::string	strtrim(const std::string &str)
{
	std::string	trimmed = str;
	std::size_t size = str.length();
	std::size_t r = size;
	std::size_t	l = 0;

	if (str.empty())
		return ("");

	// Get the number of character to remove on the left
	while (l < r && std::isspace(static_cast<char>(str[l])))
		++l;
	// Get the number of character to remove on the right
	while (r > l && std::isspace(static_cast<char>(str[r - 1])))
		--r;

	// Only erase the right side charcter if the number of character to remove
	// is not equal to the size. For case like "   \n", the left side already calculate
	// the number of character to remove
	if (r != size)
		trimmed.erase(r, size);
	// If we have some character to remove, we remove it
	if (l != 0)
		trimmed.erase(0, l);
	return (trimmed);
}
/*
 * @name  validateDate
 * @brief Check if a provided date is valid or not.
 * @param str the string with the date we want check
 * @throw std::runtime_error with the corresponding error and value if the date is invalid
 */
static std::string	validateDate(const std::string &str, const std::string &sep)
{
	std::string date;
	std::size_t	sep_pos = str.find(sep);
	int year;
	int month;
	int day;

	// If the separater is not present on the file, take the entire line
	if (sep_pos == std::string::npos)
		sep_pos = str.length();

	// Extract the date from the line and trim him to remove exterior whitespace
	date = strtrim(str.substr(0, sep_pos));

	// If the string is too small/big or did not contain digit and '-' only
	if (date.size() != 10 ||
			date.find_first_not_of("0123456789-") != std::string::npos)
		throw (std::runtime_error("bad input => " + date));

	// Convert the string into 3 int : One for year, one for the mount and one for the day
	year = ((date[0] - '0') * 1000) + ((date[1] - '0') * 100) + ((date[2] - '0') * 10) + (date[3] - '0');
	month = ((date[5] - '0') * 10) + (date[6] - '0');
	day = ((date[8] - '0') * 10) + (date[9] - '0');

	(void)year;
	(void)month;
	(void)day;
	// If the day is invalid
	if (day < 1 || day > 31 ||
			month < 1 ||month > 12)
		throw (std::runtime_error("bad input => " + date));


	// Return the parsed date
	return (date);
}
/*
 * @name  validateValue
 * @brief Take a line and check if the value contain on the line is valid
 * @param str the string who contain the value to check
 * @param sep the separator who separate the date and the value
 * @throw std::runtime_error with the corresponding error message if the value is invalid
 */
static double	validateValue(const std::string &str, const std::string &sep)
{
	std::size_t	pos = str.find(sep);
	std::string	str_value;

	if (pos == std::string::npos)
		throw (std::runtime_error("not a positive number."));

	str_value = strtrim(str.substr(pos + 1, str.size() - pos));
	if (str_value.find_first_not_of("0123456789.") != std::string::npos || str_value.empty())
		throw (std::runtime_error("not a positive number."));

	return (convertToDouble(str_value));
}

// -- DESTRUCTOR --

/*
 * @name   ~BitcoinExchange
 * @brief  Destructor of the BitcoinExchange class
 */
BitcoinExchange::~BitcoinExchange(void)
{
	if (_db_stream.is_open())
		_db_stream.close();
	if (_input_stream.is_open())
		_input_stream.close();
};

// -- CONSTRUCTOR

/*
 * @name  BitcoinExchange
 * @brief Default constructor of the BitcoinExchange class
 */
BitcoinExchange::BitcoinExchange(void) :
	_input_filepath(),
	_input_stream(),
	_db_stream(),
	_input(),
	_db()
{ _open(); };

/*
 * @name  BitcoinExchange
 * @brief Constructor of the BitcoinExchange class
 * @param argc the number of argument provided by the user to the program
 * @param filepath the string who contain the location of where the input file is
 * @throw std::exception if one of the file failed to be opened
 */
BitcoinExchange::BitcoinExchange(int argc, std::string filepath) :
	_input_filepath(filepath),
	_input_stream(),
	_db_stream(),
	_input(),
	_db()
{
	if (argc == 1)
		throw (std::exception());
	_open();
};

/*
 * @name   BitcoinExchange
 * @brief Copy constructor of the BitcoinExchange class
 * @param cpy the class we want copy
 * @throw std::exception if one of the failed to be opened
 */
BitcoinExchange::BitcoinExchange(const BitcoinExchange &cpy) :
	_input_filepath(cpy._input_filepath),
	_input_stream(),
	_db_stream(),
	_input(cpy._input),
	_db(cpy._db)
{ _open(); };

/*
 * @name  BitcoinExchange
 * @brief Copy assignement constructor for the BitcoinExchange class
 * @param cpy the class to copy
 * @throw std::exception if one of the file failed to be opened
 */
const BitcoinExchange	&BitcoinExchange::operator=(const BitcoinExchange &cpy)
{
	if (&cpy != this)
	{
		this->_input_filepath = cpy._input_filepath;
		this->_input = cpy._input;
		this->_db = cpy._db;
		_open();
	}
	return (*this);
}

// -- PRIVATE METHODE --

/*
 * @name   _extractData
 * @brief  Extract the date and the value from the stream put in parameter and put everything on map
 * @param stream the stream where to get teh data
 * @param sep the separator who separate the date and the value
 * @param map the map where the date and the value will be stored
 */
void	BitcoinExchange::_extractData(std::ifstream &stream, const std::string &sep, std::map<std::string, double> &map)
{
	std::string	line;

	std::getline(stream, line);
	while ( std::getline(stream, line) )
	{
		try
		{
			map[validateDate(line, sep)] = validateValue(line, sep);
		}
		catch (std::exception &ex)
		{
			std::cerr << "Error: " << ex.what() << std::endl;
		}
	}
}

/*
 * @name   _open
 * @brief  Open every usefull file safely
 * @throw  exception() if on of the file failed to be open
 */
void	BitcoinExchange::_open()
{
	// Open the database file
	_db_stream.open("./data.csv");
	if (_db_stream.fail())
		throw (std::exception());
	_extractData(_db_stream, ",", _db);

	// Open the input file
	_input_stream.open(_input_filepath.c_str());
	if (_input_stream.fail())
		throw (std::exception());
}

// -- PUBLIC METHODE --

/*
 * @name   run
 * @brief  The main function who launch the Bitcoin Exchanger program
 */
void BitcoinExchange::run(void)
{
	std::string line;

	std::getline(_input_stream, line);
	while ( std::getline(_input_stream, line) )
	{
		try
		{
			line = strtrim(line);
			if (line.empty())
				continue;
			std::string	date = validateDate(line, "|");
			double		value = validateValue(line, "|");

			std::map<std::string, double>::iterator it = _db.upper_bound(date);
			if (it == _db.begin())
				throw (std::exception());
			double		exchange_rate = (--it)->second;

			if (value < 0)
				throw (std::runtime_error("not a positive number."));
			else if (value > 1000)
				throw (std::runtime_error("too large a number."));
			std::cout << date << " => " << value << " = " << value * exchange_rate << std::endl;
		}
		catch (std::exception &ex)
		{
			std::cerr << "Error: " << ex.what() << std::endl;
		}
	}
}
