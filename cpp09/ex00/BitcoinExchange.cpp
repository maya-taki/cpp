#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cctype>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _rates(other._rates) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_rates = other._rates;
	return (*this);
}

BitcoinExchange::~BitcoinExchange() {}

// Checks the format YYYY-MM-DD and that the day exists (leap years included).
bool BitcoinExchange::isValidDate(const std::string &date) const
{
	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		return (false);
	for (size_t i = 0; i < date.length(); i++)
	{
		if (i != 4 && i != 7 && !std::isdigit(date[i]))
			return (false);
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12 || day < 1)
		return (false);

	int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	bool isLeap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
	if (isLeap)
		daysInMonth[1] = 29;
	return (day <= daysInMonth[month - 1]);
}

// Converts the whole text to a float. Fails on empty text or extra characters.
bool BitcoinExchange::parseFloat(const std::string &text, float &result) const
{
	std::istringstream stream(text);

	stream >> result;
	return !stream.fail() && stream.eof();
}

void BitcoinExchange::loadDatabase(const std::string &filename)
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
		throw (std::runtime_error("Error: could not open database."));

	std::string line;
	std::getline(file, line);	// skip the header "date,exchange_rate"
	while (std::getline(file, line))
	{
		size_t comma = line.find(',');
		float rate;
		if (comma == std::string::npos || !isValidDate(line.substr(0, comma))
			|| !parseFloat(line.substr(comma + 1), rate) || rate < 0)
			throw (std::runtime_error("Error: invalid database line => " + line));
		_rates[line.substr(0, comma)] = rate;
	}
	if (_rates.empty())
		throw (std::runtime_error("Error: empty database."));
}

void BitcoinExchange::processInput(const std::string &filename) const
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("Error: could not open file.");

	std::string line;
	bool firstLine = true;
	while (std::getline(file, line))
	{
		if (firstLine && line == "date | value")	// skip the header
		{
			firstLine = false;
			continue;
		}
		firstLine = false;
		processLine(line);
	}
}

void BitcoinExchange::processLine(const std::string &line) const
{
	size_t separator = line.find(" | ");
	if (separator == std::string::npos)
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}

	std::string date = line.substr(0, separator);
	std::string valueText = line.substr(separator + 3);
	float value;

	if (!isValidDate(date) || !parseFloat(valueText, value))
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}
	if (value < 0)
	{
		std::cout << "Error: not a positive number." << std::endl;
		return;
	}
	if (value > 1000)
	{
		std::cout << "Error: too large a number." << std::endl;
		return;
	}

	// upper_bound = first date AFTER the input date.
	// One step back = same date or the closest LOWER date.
	std::map<std::string, float>::const_iterator it = _rates.upper_bound(date);
	if (it == _rates.begin())
	{
		std::cout << "Error: no data before this date => " << date << std::endl;
		return;
	}
	--it;
	std::cout << date << " => " << value << " = " << value * it->second << std::endl;
}
