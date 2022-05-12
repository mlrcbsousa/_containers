#ifndef TESTS_HPP
#define TESTS_HPP

#include <iostream>
#include <iomanip>
#include <sstream>
#include "ansi_colors.hpp"

void	vector_tests(void);
void	stack_tests(void);
void	map_tests(void);
void	set_tests(void);
void	printSection(std::string sectionName, std::string color);

// General
template <typename T>
void	printComparison(std::string title, T f, T s, std::string color)
{
	std::cout << std::endl << title << std::endl;

	std::cout << CLR_WHITE << std::setw(5) << "ft: " << CLR_WHITE_UNDERLINED << f << color << std::endl;
	std::cout << CLR_WHITE << std::setw(5) << "std: " << CLR_WHITE_UNDERLINED << s << color << std::endl;

	if (f == s)
	{
		std::cout << CLR_GREEN_BOLD << CLR_GREEN_UNDERLINED << "OK" << color << std::endl;
	}
	else
	{
		std::cout << CLR_RED_BOLD << CLR_RED_UNDERLINED << "KO" << color << std::endl;
	}
}

// Stack
template <typename StackT>
std::string	getStackContentAsStr(StackT stack)
{
	std::stringstream	ss;

	ss << "[";
	for (typename StackT::size_type i = 0; i < stack.size(); ++i)
	{
		ss << stack.top();
		if (i != stack.size() - 1)
		{
			ss << ", ";
		}
		stack.pop();
	}
	ss << "]";
	return (ss.str());
}

// Vector
template <typename VectorT>
std::string	getVectorContentAsStr(VectorT vector)
{
	std::stringstream	ss;

	ss << "[";
	for (typename VectorT::iterator it = vector.begin(); it != vector.end(); ++it)
	{
		ss << *it;
		if (it != vector.end() - 1)
		{
			ss << ", ";
		}
	}
	ss << "]";
	return (ss.str());
}

// Map
template <typename MapT>
std::string	getMapContentAsStr(MapT map)
{
	std::stringstream	ss;

	typename MapT::size_type	i = 0;

	ss << "[";
	for (typename MapT::iterator it = map.begin(); it != map.end(); ++it)
	{
		ss << "<\"" << it->first << "\" : " << it->second << ">";
		if (i++ != map.size() - 1)
		{
			ss << ", ";
		}
	}
	ss << "]";
	return (ss.str());
}

// Set
template <typename SetT>
std::string	getSetContentAsStr(SetT set)
{
	std::stringstream	ss;

	typename SetT::size_type	i = 0;

	ss << "[";
	for (typename SetT::iterator it = set.begin(); it != set.end(); ++it)
	{
		ss << *it;
		if (i++ != set.size() - 1)
		{
			ss << ", ";
		}
	}
	ss << "]";
	return (ss.str());
}

#endif
