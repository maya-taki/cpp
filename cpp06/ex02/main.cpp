/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 21:50:03 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/02 00:06:43 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

int	main()
{
	std::srand((unsigned int)std::time(NULL));

	for (int i = 1; i < 11; i++)
	{
		if (i < 10)
			std::cout << "[ Counter ]           " << i << std::endl;
		else
			std::cout << "[ Counter ]          " << i << std::endl;
		Base *p = generate();

		identify(*p);
		identify(p);
		std::cout << "\n";
		delete (p);
	}
	return (0);
}
