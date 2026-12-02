/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 21:50:03 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/01 22:02:27 by mtakiyos         ###   ########.fr       */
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

	for (int i = 0; i < 5; i++)
	{
		Base *p = generate();

		identify(*p);
		identify(p);
		std::cout << "\n";
		delete (p);
	}
	return (0);
}
