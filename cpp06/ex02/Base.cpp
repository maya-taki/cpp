/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Base.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:31:26 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/01 22:36:44 by mtakiyos         ###   ########.fr       */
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
	std::cout << "generated: " << bases[rng] << std::endl;
	return (res);
}

void identify(Base* p)
{
	A *ba = dynamic_cast<A*>(p);
	if (ba != NULL) {
		std::cout << &p << " = * of A" << std::endl;
		return ;
	}

	B *bb = dynamic_cast<B*>(p);
	if (bb != NULL) {
		std::cout << &p << " = * of B" << std::endl;
		return ;
	}

	C *bc = dynamic_cast<C*>(p);
	if (bc != NULL) {
		std::cout << &p << " = * of B" << std::endl;
		return ;
	}
	std::cout << "-> Error" << std::endl;
	
}

void identify(Base& p)
{
	A *ba = dynamic_cast<A*>(&p);

	if (ba != NULL) {
		std::cout << &p << " = & of A" << std::endl;
		return ;
	}

	B *bb = dynamic_cast<B*>(&p);
	if (bb != NULL) {
		std::cout << &p << " = & of B" << std::endl;
		return ;
	}

	C *bc = dynamic_cast<C*>(&p);
	if (bc != NULL) {
		std::cout << &p << " = & of C" << std::endl;
		return ;
	}
	std::cout << "-> Error" << std::endl;
}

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
