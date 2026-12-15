#include <iostream>
#include <exception>
#include "PmergeMe.hpp"

int main(int argc, char **argv)
{
	PmergeMe sorter;

	try
	{
		sorter.validate(argc - 1, argv + 1);
		sorter.run(argc - 1, argv + 1);
		sorter.printResult();
	}
	catch (std::exception &e)
	{
		std::cerr << "Error" << std::endl;
		return (1);
	}
	return (0);
}
