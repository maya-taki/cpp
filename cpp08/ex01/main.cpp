/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 20:36:39 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/14 20:36:59 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <vector>
#include <list>
#include <climits>
#include <cstdlib>
#include <ctime>
#include "Span.hpp"

static void printSpans(const Span &sp)
{
	try
	{
		long shortest = sp.shortestSpan();
		long longest = sp.longestSpan();
		std::cout << "shortest: " << shortest << std::endl;
		std::cout << "longest:  " << longest << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
}

static void subjectTest()
{
	std::cout << "--- subject test ---" << std::endl;
	Span sp = Span(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;
}

static void errorTests()
{
	std::cout << "--- errors ---" << std::endl;
	Span empty(5);
	printSpans(empty);

	Span one(5);
	one.addNumber(42);
	printSpans(one);

	Span full(2);
	try
	{
		full.addNumber(1);
		full.addNumber(2);
		full.addNumber(3);
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
}

static void limitTests()
{
	std::cout << "--- limits attempt 1 ---" << std::endl;
	Span extremes(2);
	extremes.addNumber(INT_MIN);
	extremes.addNumber(INT_MAX);
	printSpans(extremes);

	std::cout << "--- limits attempt 2 ---" << std::endl;
	Span same(3);
	same.addNumber(5);
	same.addNumber(5);
	same.addNumber(-3);
	printSpans(same);
}

static void bigTests()
{

	std::cout << "--- 10000 random numbers  ---" << std::endl;
	std::srand(std::time(NULL));
	std::list<int> randomList;
	for (int i = 0; i < 10000; i++)
		randomList.push_back(std::rand());
	Span spRandom(10000);
	spRandom.addRange(randomList.begin(), randomList.end());
	printSpans(spRandom);
}

int main()
{
	subjectTest();
	std::cout << "\n";
	errorTests();
	std::cout << "\n";
	limitTests();
	std::cout << "\n";
	bigTests();
	std::cout << "\n";
	return (0);
}
