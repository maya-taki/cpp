#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <cstddef>

// Sorts with the Ford-Johnson algorithm (merge-insertion sort).
// The algorithm works on "tickets": the position of each number in the
// input. Two equal numbers have different tickets, so we always know
// exactly which small number was paired with which big number.
class PmergeMe
{
	private:
		std::vector<int>	_vecValues;		// input order
		std::vector<int>	_vecSorted;
		std::deque<int>		_deqValues;		// input order
		std::deque<int>		_deqSorted;
		double				_vecTime;		// microseconds
		double				_deqTime;		// microseconds

		static bool		isValidNumber(const char *text);
		static int		toInt(const char *text);

		void				sortWithVector(int count, char **numbers);
		std::vector<int>	mergeInsertVector(const std::vector<int> &tickets) const;
		std::vector<size_t>	jacobsthalOrderVector(size_t pendCount) const;
		size_t				binarySearchVector(const std::vector<int> &chain,
								int ticket, size_t bound) const;

		void				sortWithDeque(int count, char **numbers);
		std::deque<int>		mergeInsertDeque(const std::deque<int> &tickets) const;
		std::deque<size_t>	jacobsthalOrderDeque(size_t pendCount) const;
		size_t				binarySearchDeque(const std::deque<int> &chain,
								int ticket, size_t bound) const;

	public:
		PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();

		void	validate(int count, char **numbers) const;
		void	run(int count, char **numbers);
		void	printResult() const;
};

#endif
