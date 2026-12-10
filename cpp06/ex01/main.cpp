/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtakiyos <mtakiyos@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 23:31:18 by mtakiyos          #+#    #+#             */
/*   Updated: 2026/12/10 19:13:36 by mtakiyos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Data.hpp"
#include "Serializer.hpp"

int	main()
{
	Data		cadet;
	cadet._id = 1;
	cadet._level = 4.6f;
	cadet._name	= "Jane Doe";

	std::cout << "              [ ORIGINAL ]" << std::endl;
	std::cout << "memory address: " << &cadet << std::endl;
	std::cout << "cadet name:     " << &cadet._name << "  "<< cadet._name << std::endl;
	std::cout << "cadet level:    " << &cadet._level << "  " << cadet._level << std::endl;
	std::cout << "cadet id:       " << &cadet._id << "  " << cadet._id << std::endl;
	std::cout << "\n";
	uintptr_t	raw = Serializer::serialize(&cadet);

	std::cout << "       [ AFTER SERIALIZATION ]" << std::endl;
	std::cout << "Raw value:      " << raw << std::endl;
	std::cout << "Address name:   " << &raw << std::endl;
	std::cout << "\n";
	Data		*back = Serializer::deserialize(raw);

	std::cout << "      [ AFTER DESERIALIZATION ]" << std::endl;
	std::cout << "Recovery value: " << back << std::endl;
	std::cout << "cadet name:     " << &back->_name << "  "<< back->_name << std::endl;
	std::cout << "cadet level:    " << &back->_level << "  " << back->_level << std::endl;
	std::cout << "cadet id:       " << &back->_id << "  " << back->_id << std::endl;

	if (&cadet == back)
		std::cout << "congratz, the serialization worked" << std::endl;
	else
		std::cout << "serialization failed. bummer." << std::endl;
	return (0);
}
