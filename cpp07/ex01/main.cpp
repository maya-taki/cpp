/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 22:12:39 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/14 03:53:12 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "iter.hpp"

template <typename T>
void	print(T &n) { std::cout << n << std::endl; }


void	multiply_by_ten(int &n) { n *= 10; }

void	capitalize(char &c) { c = toupper(c); }

void	add_exclamation(std::string &s) { s += "!"; }

int	main(void)
{
	int arr[] = {0, 1, 2, 3, 4};

	iter(arr, 5, print<int>);
	
	std::cout << "\n" << std::endl;
	iter(arr, 5, multiply_by_ten);
	iter(arr, 5, print<int>);

	std::cout << "\n" << std::endl;
	char letters[] = {'a', 'b', 'c', 'd', 'e'};

	iter(letters, 5, print<char>);

	std::cout << "\n" << std::endl;
	iter(letters, 5, capitalize);
	iter(letters, 5, print<char>);
	

	std::cout << "\n" << std::endl;
	std::string	names[] =	{"Albert", 
							"Bruce",
							"Clark",
							"Duncan",
							"Elliot"};

	iter(names, 5, print<std::string>);

	std::cout << "\n" << std::endl;
	iter(names, 5, add_exclamation);
	iter(names, 5, print<std::string>);	

	return (0);
}
