#include "RPN.hpp"
#include <sstream>
#include <climits>
#include <cctype>
#include <stdexcept>

RPN::RPN()
{
}

RPN::RPN(const RPN &other)
{
	(void)other;
}

RPN &RPN::operator=(const RPN &other)
{
	(void)other;
	return (*this);
}

RPN::~RPN()
{
}

bool RPN::isOperator(const std::string &token) const
{
	return (token == "+" || token == "-" || token == "*" || token == "/");
}

// Computes in long, then checks that the result still fits in an int.
int RPN::applyOperator(char op, int left, int right) const
{
	long result = 0;

	if (op == '+')
		result = static_cast<long>(left) + right;
	else if (op == '-')
		result = static_cast<long>(left) - right;
	else if (op == '*')
		result = static_cast<long>(left) * right;
	else if (op == '/')
	{
		if (right == 0)
			throw std::runtime_error("division by zero");
		result = static_cast<long>(left) / right;
	}
	if (result > INT_MAX || result < INT_MIN)
		throw std::runtime_error("overflow");
	return (static_cast<int>(result));
}

// Pops two numbers, applies the operator, pushes the result back.
// The first number popped is the RIGHT operand ("5 2 -" means 5 - 2).
void RPN::processOperator(Stack &numbers, char op) const
{
	if (numbers.size() < 2)
		throw std::runtime_error("not enough numbers");
	int right = numbers.top();
	numbers.pop();
	int left = numbers.top();
	numbers.pop();
	numbers.push(applyOperator(op, left, right));
}

int RPN::evaluate(const std::string &expression) const
{
	Stack numbers;
	std::istringstream stream(expression);
	std::string token;

	while (stream >> token)		// reads one token at a time, skipping spaces
	{
		if (token.length() == 1 && std::isdigit(token[0]))
			numbers.push(token[0] - '0');
		else if (isOperator(token))
			processOperator(numbers, token[0]);
		else
			throw std::runtime_error("invalid token");
	}
	if (numbers.size() != 1)
		throw std::runtime_error("invalid expression");
	return (numbers.top());
}
