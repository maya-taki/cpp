/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Whatever.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:51:56 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/03 21:33:46 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WHATEVER_HPP
# define WHATEVER_HPP


#include <cstring>

void	swap(size_t	a, size_t b)
{
	size_t	*temp;

	*temp = a;
	a = b;
	b = *temp;
}
// size_t	

int	main()
{
	size_t	subject1 =	1;
	size_t	subject2 =	2;
	
}

#endif