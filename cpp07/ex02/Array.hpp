/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:53:38 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/14 17:30:19 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_HPP
# define ARRAY_HPP

#include <iostream>
#include <exception>

template <typename T>
class Array
{
	public:
		Array();
		Array(unsigned int n);
		Array(Array &other);
		Array&operator=(Array &other);
		~Array();

		T &operator[](unsigned int i);
		T const &operator[](unsigned int i) const;

		unsigned int size() const;

		class OutOfBoundsException: public std::exception
		{
			public:
				virtual const char *what() const throw() { return ("Index ouf of bounds!"); }
		};
	private:
		T				*array;
		unsigned int	array_size;
};

#include "Array.tpp"

#endif
