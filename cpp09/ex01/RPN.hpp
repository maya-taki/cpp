#ifndef RPN_HPP
#define RPN_HPP

#include <string>
#include <stack>
#include <list>

class RPN
{
	private:
		// std::list as the inner container: std::deque (the default)
		// is kept for ex02, because a used container can't be reused.
		typedef std::stack<int, std::list<int> >	Stack;

		bool	isOperator(const std::string &token) const;
		int		applyOperator(char op, int left, int right) const;
		void	processOperator(Stack &numbers, char op) const;

	public:
		RPN();
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN();

		int		evaluate(const std::string &expression) const;
};

#endif
