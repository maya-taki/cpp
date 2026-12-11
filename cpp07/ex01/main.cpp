/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 22:12:39 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/10 22:54:24 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "iter.hpp"

void	printInt(int &n)
{
	for (int i = 0; i < n; i++)
		std::cout << n << std::endl;
}

int	main(void)
{
	size_t arr[] = {0, 1, 2, 3, 4};

	::iter(arr, 5, printInt);

	return (0);
}
