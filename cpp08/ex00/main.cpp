/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 19:41:50 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/14 19:55:19 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <iterator>
#include <vector>
#include <list>
#include <deque>
#include "easyfind.hpp"

template <typename T>
void testFind(T &container, int value)
{
	try
	{
		typename T::iterator it = easyfind(container, value);
		std::cout << "Found " << *it << " at position "
					<< std::distance(container.begin(), it) << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Error: " << e.what() << " (" << value << ")" << std::endl;
	}
}

int main()
{
	std::cout << "--- std::vector ---" << std::endl;
	std::vector<int> vec;
	for (int i = 0; i < 5; i++)
		vec.push_back(i * 10);
	testFind(vec, 0);
	testFind(vec, 40);
	testFind(vec, 25);

	std::cout << "--- std::list ---" << std::endl;
	std::list<int> lst;
	lst.push_back(-5);
	lst.push_back(7);
	lst.push_back(7);
	lst.push_back(42);
	testFind(lst, 7);
	testFind(lst, -5);
	testFind(lst, 100);			// not found

	std::cout << "--- std::deque ---" << std::endl;
	std::deque<int> deq;
	deq.push_back(1);
	deq.push_front(2);			// 2 1
	testFind(deq, 1);
	testFind(deq, 3);			// not found

	std::cout << "--- empty std::vector ---" << std::endl;
	std::vector<int> empty;
	testFind(empty, 0);			//begin == end (error)

	std::cout << "--- modify through the returned iterator ---" << std::endl;
	std::vector<int>::iterator it = easyfind(vec, 20);
	*it = 99;
	testFind(vec, 99);
	return (0);
}
