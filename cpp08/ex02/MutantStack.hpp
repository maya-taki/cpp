#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

#include <stack>
#include <deque>

// A std::stack that can also be iterated.
// std::stack keeps its elements in a protected member called "c"
// (a std::deque by default). We only expose that container's iterators.
template <typename T, typename Container = std::deque<T> >
class MutantStack : public std::stack<T, Container>
{
	public:
		typedef typename Container::iterator				iterator;
		typedef typename Container::const_iterator			const_iterator;
		typedef typename Container::reverse_iterator		reverse_iterator;
		typedef typename Container::const_reverse_iterator	const_reverse_iterator;

		MutantStack() : std::stack<T, Container>()
		{
		}

		MutantStack(const MutantStack &other) : std::stack<T, Container>(other) {}

		MutantStack &operator=(const MutantStack &other)
		{
			if (this != &other)
				std::stack<T, Container>::operator=(other);
			return *this;
		}

		~MutantStack() {}

		iterator				begin()			{ return this->c.begin(); }
		iterator				end()			{ return this->c.end(); }
		const_iterator			begin() const	{ return this->c.begin(); }
		const_iterator			end() const		{ return this->c.end(); }
		reverse_iterator		rbegin()		{ return this->c.rbegin(); }
		reverse_iterator		rend()			{ return this->c.rend(); }
		const_reverse_iterator	rbegin() const	{ return this->c.rbegin(); }
		const_reverse_iterator	rend() const	{ return this->c.rend(); }
};

#endif
