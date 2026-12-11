/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iter.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 22:01:48 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/10 22:58:52 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#ifndef ITER_HPP
# define ITER_HPP

#include <iostream>

template <typename T, typename F>
void	iter(T *array, unsigned int length, F f)
{
	if (!array)
		return ;
	for (unsigned int i = 0; array[i] < length; i++)
	{
		f(array[i]);
	}
}

template <typename T, typename F>
void	iter(const T *array, const unsigned int length, F f)
{
	if (!array)
		return ;
	for (unsigned int i = 0; array[i] < length; i++)
	{
		f(array[i]);
	}
}

#endif
