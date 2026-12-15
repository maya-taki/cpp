#include "PmergeMe.hpp"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <climits>
#include <cctype>
#include <ctime>
#include <stdexcept>

PmergeMe::PmergeMe() : _vecTime(0), _deqTime(0)
{
}

PmergeMe::PmergeMe(const PmergeMe &other)
	: _vecValues(other._vecValues), _vecSorted(other._vecSorted),
	  _deqValues(other._deqValues), _deqSorted(other._deqSorted),
	  _vecTime(other._vecTime), _deqTime(other._deqTime)
{
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_vecValues = other._vecValues;
		_vecSorted = other._vecSorted;
		_deqValues = other._deqValues;
		_deqSorted = other._deqSorted;
		_vecTime = other._vecTime;
		_deqTime = other._deqTime;
	}
	return (*this);
}

PmergeMe::~PmergeMe()
{
}

/* ======================== input ======================== */

// Accepts only digits, value from 1 to INT_MAX.
bool PmergeMe::isValidNumber(const char *text)
{
	if (text[0] == '\0')
		return (false);
	long value = 0;
	for (int i = 0; text[i] != '\0'; i++)
	{
		if (!std::isdigit(text[i]))
			return (false);
		value = value * 10 + (text[i] - '0');
		if (value > INT_MAX)
			return (false);
	}
	return value > 0;
}

// Only called on text already accepted by isValidNumber.
int PmergeMe::toInt(const char *text)
{
	int value = 0;
	for (int i = 0; text[i] != '\0'; i++)
		value = value * 10 + (text[i] - '0');
	return (value);
}

void PmergeMe::validate(int count, char **numbers) const
{
	if (count < 1)
		throw std::runtime_error("no numbers");
	for (int i = 0; i < count; i++)
	{
		if (!isValidNumber(numbers[i]))
			throw (std::runtime_error("invalid number"));
	}
}

void PmergeMe::run(int count, char **numbers)
{
	sortWithVector(count, numbers);
	sortWithDeque(count, numbers);
}

void PmergeMe::printResult() const
{
	std::cout << "Before:";
	for (size_t i = 0; i < _vecValues.size(); i++)
		std::cout << " " << _vecValues[i];
	std::cout << std::endl;

	std::cout << "After:";
	for (size_t i = 0; i < _vecSorted.size(); i++)
		std::cout << " " << _vecSorted[i];
	std::cout << std::endl;

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << _vecValues.size()
			  << " elements with std::vector : " << _vecTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _deqValues.size()
			  << " elements with std::deque  : " << _deqTime << " us" << std::endl;
}

/* ======================== std::vector ======================== */

// Timed: copy from argv + sort + build the sorted list of values.
void PmergeMe::sortWithVector(int count, char **numbers)
{
	std::clock_t start = std::clock();

	_vecValues.clear();
	for (int i = 0; i < count; i++)
		_vecValues.push_back(toInt(numbers[i]));

	std::vector<int> tickets;
	for (int i = 0; i < count; i++)
		tickets.push_back(i);
	std::vector<int> sortedTickets = mergeInsertVector(tickets);

	_vecSorted.clear();
	for (size_t i = 0; i < sortedTickets.size(); i++)
		_vecSorted.push_back(_vecValues[sortedTickets[i]]);

	std::clock_t end = std::clock();
	_vecTime = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
}

std::vector<int> PmergeMe::mergeInsertVector(const std::vector<int> &tickets) const
{
	if (tickets.size() <= 1)
		return tickets;

	// 1. Make pairs and put the bigger number of each pair in "larger".
	std::vector<int> larger;
	std::vector<int> smaller;
	for (size_t i = 0; i + 1 < tickets.size(); i += 2)
	{
		int first = tickets[i];
		int second = tickets[i + 1];
		if (_vecValues[first] < _vecValues[second])
			std::swap(first, second);
		larger.push_back(first);
		smaller.push_back(second);
	}

	// 2. Sort the bigger numbers recursively, with this same algorithm.
	std::vector<int> sortedLarger = mergeInsertVector(larger);

	// 3. pend[k] = small partner of sortedLarger[k]; the odd one goes last.
	std::vector<int> partnerOf(_vecValues.size(), -1);
	for (size_t i = 0; i < larger.size(); i++)
		partnerOf[larger[i]] = smaller[i];
	std::vector<int> pend;
	for (size_t i = 0; i < sortedLarger.size(); i++)
		pend.push_back(partnerOf[sortedLarger[i]]);
	if (tickets.size() % 2 == 1)
		pend.push_back(tickets.back());

	// 4. Main chain: pend[0] is smaller than sortedLarger[0], so it goes first.
	std::vector<int> chain;
	chain.push_back(pend[0]);
	chain.insert(chain.end(), sortedLarger.begin(), sortedLarger.end());

	// 5. Insert the rest in Jacobsthal order, with a limited binary search.
	std::vector<size_t> order = jacobsthalOrderVector(pend.size());
	for (size_t i = 0; i < order.size(); i++)
	{
		size_t k = order[i] - 1;		// Jacobsthal numbers start at 1
		size_t bound = chain.size();	// the odd one has no partner
		if (k < sortedLarger.size())	// search only before its partner
			bound = std::find(chain.begin(), chain.end(), sortedLarger[k]) - chain.begin();
		size_t position = binarySearchVector(chain, pend[k], bound);
		chain.insert(chain.begin() + position, pend[k]);
	}
	return (chain);
}

// Insertion order (1-based): 3 2, 5 4, 11 10 9 8 7 6, 21 ... 12, ...
std::vector<size_t> PmergeMe::jacobsthalOrderVector(size_t pendCount) const
{
	std::vector<size_t> order;
	size_t previous = 1;
	size_t current = 3;
	size_t lastInserted = 1;	// pend 1 is already in the chain

	while (lastInserted < pendCount)
	{
		size_t groupEnd = std::min(current, pendCount);
		for (size_t k = groupEnd; k > lastInserted; k--)
			order.push_back(k);
		lastInserted = groupEnd;
		size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}
	return (order);
}

// First position in chain[0, bound) whose value is not smaller than ticket's value.
size_t PmergeMe::binarySearchVector(const std::vector<int> &chain,
	int ticket, size_t bound) const
{
	size_t low = 0;
	size_t high = bound;
	while (low < high)
	{
		size_t middle = low + (high - low) / 2;
		if (_vecValues[chain[middle]] < _vecValues[ticket])
			low = middle + 1;
		else
			high = middle;
	}
	return (low);
}

/* ======================== std::deque ======================== */
/* Same algorithm, written again for std::deque (no generic function). */

void PmergeMe::sortWithDeque(int count, char **numbers)
{
	std::clock_t start = std::clock();

	_deqValues.clear();
	for (int i = 0; i < count; i++)
		_deqValues.push_back(toInt(numbers[i]));

	std::deque<int> tickets;
	for (int i = 0; i < count; i++)
		tickets.push_back(i);
	std::deque<int> sortedTickets = mergeInsertDeque(tickets);

	_deqSorted.clear();
	for (size_t i = 0; i < sortedTickets.size(); i++)
		_deqSorted.push_back(_deqValues[sortedTickets[i]]);

	std::clock_t end = std::clock();
	_deqTime = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
}

std::deque<int> PmergeMe::mergeInsertDeque(const std::deque<int> &tickets) const
{
	if (tickets.size() <= 1)
		return tickets;

	std::deque<int> larger;
	std::deque<int> smaller;
	for (size_t i = 0; i + 1 < tickets.size(); i += 2)
	{
		int first = tickets[i];
		int second = tickets[i + 1];
		if (_deqValues[first] < _deqValues[second])
			std::swap(first, second);
		larger.push_back(first);
		smaller.push_back(second);
	}

	std::deque<int> sortedLarger = mergeInsertDeque(larger);

	std::deque<int> partnerOf(_deqValues.size(), -1);
	for (size_t i = 0; i < larger.size(); i++)
		partnerOf[larger[i]] = smaller[i];
	std::deque<int> pend;
	for (size_t i = 0; i < sortedLarger.size(); i++)
		pend.push_back(partnerOf[sortedLarger[i]]);
	if (tickets.size() % 2 == 1)
		pend.push_back(tickets.back());

	std::deque<int> chain;
	chain.push_back(pend[0]);
	chain.insert(chain.end(), sortedLarger.begin(), sortedLarger.end());

	std::deque<size_t> order = jacobsthalOrderDeque(pend.size());
	for (size_t i = 0; i < order.size(); i++)
	{
		size_t k = order[i] - 1;
		size_t bound = chain.size();
		if (k < sortedLarger.size())
			bound = std::find(chain.begin(), chain.end(), sortedLarger[k]) - chain.begin();
		size_t position = binarySearchDeque(chain, pend[k], bound);
		chain.insert(chain.begin() + position, pend[k]);
	}
	return (chain);
}

std::deque<size_t> PmergeMe::jacobsthalOrderDeque(size_t pendCount) const
{
	std::deque<size_t> order;
	size_t previous = 1;
	size_t current = 3;
	size_t lastInserted = 1;

	while (lastInserted < pendCount)
	{
		size_t groupEnd = std::min(current, pendCount);
		for (size_t k = groupEnd; k > lastInserted; k--)
			order.push_back(k);
		lastInserted = groupEnd;
		size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}
	return (order);
}

size_t PmergeMe::binarySearchDeque(const std::deque<int> &chain,
	int ticket, size_t bound) const
{
	size_t low = 0;
	size_t high = bound;
	while (low < high)
	{
		size_t middle = low + (high - low) / 2;
		if (_deqValues[chain[middle]] < _deqValues[ticket])
			low = middle + 1;
		else
			high = middle;
	}
	return (low);
}
