/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Array.tpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 16:53:38 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/14 17:31:55 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ARRAY_TPP
# define ARRAY_TPP

# include "Array.hpp"

template <typename T>
Array<T>::Array() : array(NULL), array_size(0) {}

template <typename T>
Array<T>::Array(unsigned int n) : array(new T[n]), array_size(n) {}

template <typename T>
Array<T>::Array(Array &other) : array(new T[other.array_size]), array_size(other.array_size)
{
	for (unsigned int i = 0; i < array_size; i++)
		array[i] = other.array[i];
}

template <typename T>
Array<T>::~Array() { delete [] array; }

template <typename T>
Array<T> &Array<T>::operator=(Array &other)
{
	if (this != other)
	{
		delete [] array;
		array_size = other.array_size;
		array = new T[array_size];
		for (unsigned int i = 0; i < array_size; i++)
			array[i] = other.array[i];
	}
	return (*this);
}

template <typename T>
T &Array<T>::operator[](unsigned int i)
{
	if (i >= array_size)
		throw OutOfBoundsException();
	return (array[i]);
}

template <typename T>
unsigned int Array<T>::size() const { return (this->array_size); }


#endif
