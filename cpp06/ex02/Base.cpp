/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Base.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:31:26 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/10 19:04:58 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

Base::~Base() {}

Base *generate(void)
{
	int		rng = (std::rand() % 3);
	char	bases[3] = {'A', 'B', 'C'};
	Base	*res;

	switch (rng)
	{
		case 0 :
		{
			res = new A();
			break ;
		}
		case 1 :
		{
			res  = new B();
			break ;
		}
		case 2:
		{
			res = new C();
			break ;
		}
	}
	std::cout << "Generated:            " << bases[rng] << std::endl;
	return (res);
}

void identify(Base& p)
{

	try {
		(void)dynamic_cast<A &>(p);
		std::cout << &p << " = & of A" << std::endl;
		return ;
	}
	catch(std::exception &e) {}
	
	try {
		(void)dynamic_cast<B &>(p);
		std::cout << &p << " = & of B" << std::endl;
		return ;
	}
	catch(std::exception &e) {}
	
	try {
		(void)dynamic_cast<C &>(p);
		std::cout << &p << " = & of C" << std::endl;
		return ;
	}
	catch(std::exception &e) {}
	
	std::cout << "Unknown Error" << std::endl;
}

void identify(Base* p)
{
	try {
		(void)dynamic_cast<A &>(*p);
		std::cout << p << " = * of A" << std::endl;
		return ;
	}
	catch(std::exception &e) {}
	
	try {
		(void)dynamic_cast<B &>(*p);
		std::cout << p << " = * of B" << std::endl;
		return ;
	}
	catch(std::exception &e) {}
	
	try {
		(void)dynamic_cast<C &>(*p);
		std::cout << p << " = * of C" << std::endl;
		return ;
	}
	catch(std::exception &e) {}
	
	std::cout << "Unknown Error" << std::endl;	
}
