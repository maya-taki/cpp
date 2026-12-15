#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <iterator>
#include <stdexcept>

class Span
{
	private:
		std::vector<int>	_numbers;
		unsigned int		_maxSize;

	public:
		Span();
		Span(unsigned int n);
		Span(const Span &other);
		Span &operator=(const Span &other);
		~Span();

		void	addNumber(int number);
		long	shortestSpan() const;
		long	longestSpan() const;

		template <typename Iterator>
		void	addRange(Iterator begin, Iterator end)
		{
			unsigned long count = std::distance(begin, end);

			if (count > _maxSize - _numbers.size())
				throw std::runtime_error("not enough space for this range");
			_numbers.insert(_numbers.end(), begin, end);
		}
};

#endif
