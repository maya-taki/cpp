#include <iostream>
#include <string>
#include <list>
#include "MutantStack.hpp"

static void subjectTestMutantStack()
{
	std::cout << "--- subject test: MutantStack ---" << std::endl;
	MutantStack<int> mstack;
	mstack.push(5);
	mstack.push(17);
	std::cout << mstack.top() << std::endl;
	mstack.pop();
	std::cout << mstack.size() << std::endl;
	mstack.push(3);
	mstack.push(5);
	mstack.push(737);
	//[...]
	mstack.push(0);
	MutantStack<int>::iterator it = mstack.begin();
	MutantStack<int>::iterator ite = mstack.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::stack<int> s(mstack);
}

static void subjectTestList()
{
	std::cout << "--- subject test: std::list ---" << std::endl;
	std::list<int> lst;
	lst.push_back(5);
	lst.push_back(17);
	std::cout << lst.back() << std::endl;
	lst.pop_back();
	std::cout << lst.size() << std::endl;
	lst.push_back(3);
	lst.push_back(5);
	lst.push_back(737);
	//[...]
	lst.push_back(0);
	std::list<int>::iterator it = lst.begin();
	std::list<int>::iterator ite = lst.end();
	++it;
	--it;
	while (it != ite)
	{
		std::cout << *it << std::endl;
		++it;
	}
	std::list<int> l(lst);
}

static void extraTests()
{
	std::cout << "--- reverse iterator (top to bottom) ---" << std::endl;
	MutantStack<int> mstack;
	for (int i = 1; i <= 4; i++)
		mstack.push(i * 10);
	for (MutantStack<int>::reverse_iterator rit = mstack.rbegin(); rit != mstack.rend(); ++rit)
		std::cout << *rit << " ";
	std::cout << std::endl;

	std::cout << "--- modify through iterator ---" << std::endl;
	*mstack.begin() = 99;
	std::cout << "bottom is now " << *mstack.begin() << ", top is " << mstack.top() << std::endl;

	std::cout << "--- const_iterator on a const reference ---" << std::endl;
	const MutantStack<int> &constRef = mstack;
	for (MutantStack<int>::const_iterator cit = constRef.begin(); cit != constRef.end(); ++cit)
		std::cout << *cit << " ";
	std::cout << std::endl;

	std::cout << "--- copy and assignment are independent ---" << std::endl;
	MutantStack<int> copy(mstack);
	MutantStack<int> assigned;
	assigned = mstack;
	copy.push(1);
	assigned.pop();
	std::cout << "original " << mstack.size() << ", copy " << copy.size()
			  << ", assigned " << assigned.size() << std::endl;

	std::cout << "--- std::string and std::list as inner container ---" << std::endl;
	MutantStack<std::string, std::list<std::string> > words;
	words.push("hello");
	words.push("42");
	words.push("world");
	for (MutantStack<std::string, std::list<std::string> >::iterator wit = words.begin();
		 wit != words.end(); ++wit)
		std::cout << *wit << " ";
	std::cout << std::endl;

	std::cout << "--- empty stack: begin == end ---" << std::endl;
	MutantStack<int> empty;
	std::cout << (empty.begin() == empty.end() ? "empty" : "not empty") << std::endl;
}

int main()
{
	subjectTestMutantStack();
	subjectTestList();
	extraTests();
	return 0;
}
