#include "tests/tests.hpp"
#include "tests/ansi_colors.hpp"

#include "map.hpp"
#include <map>
#include "pair.hpp"
#include <utility>
#include <string>
#include <stdexcept>

void	map_tests(void)
{
	std::cout << std::endl << "Testing: " << CLR_GREEN_BRIGHT << "Map" << std::endl;

	// Constructors
	printSection("Constructors", CLR_GREEN_BRIGHT);

	ft::map<std::string, int>	ftMap1;		// Default constructor
	ftMap1.insert(ft::pair<std::string, int>("a", 97));
	ftMap1.insert(ft::pair<std::string, int>("b", 98));
	ftMap1.insert(ft::pair<std::string, int>("c", 99));
	std::map<std::string, int>	stdMap1;	// Default constructor
	stdMap1.insert(std::pair<std::string, int>("a", 97));
	stdMap1.insert(std::pair<std::string, int>("b", 98));
	stdMap1.insert(std::pair<std::string, int>("c", 99));
	printComparison("Content ~ Default Constructor + insert(value)", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);

	ft::map<std::string, int>	ftMap2(ftMap1);	// Copy constructor
	std::map<std::string, int>	stdMap2(stdMap1);	// Copy constructor
	printComparison("Content ~ Copy Constructor", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);

	ft::map<std::string, int>	ftMap3(ftMap1.begin(), ftMap1.end());
	std::map<std::string, int>	stdMap3(stdMap1.begin(), stdMap1.end());
	printComparison("Content ~ Range Constructor", getMapContentAsStr(ftMap3), getMapContentAsStr(stdMap3), CLR_GREEN_BRIGHT);

	// Assignment operator
	printSection("Assignment operator", CLR_GREEN_BRIGHT);

	ft::map<std::string, int>	ftMap4 = ftMap3;
	std::map<std::string, int>	stdMap4 = stdMap3;
	printComparison("Content ~ Assignment Operator", getMapContentAsStr(ftMap4), getMapContentAsStr(stdMap4), CLR_GREEN_BRIGHT);

	// Iterators
	printSection("Iterators", CLR_GREEN_BRIGHT);

	printComparison("begin()", ftMap1.begin()->second,	stdMap1.begin()->second, CLR_GREEN_BRIGHT);
	printComparison("rbegin()", ftMap1.rbegin()->second,stdMap1.rbegin()->second, CLR_GREEN_BRIGHT);

	// Clear
	printSection("Clear", CLR_GREEN_BRIGHT);

	printComparison("Content ~ Before Clear", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);
	ftMap1.clear();
	stdMap1.clear();
	printComparison("Content ~ After Clear", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);

	// Insertion
	printSection("Insertion", CLR_GREEN_BRIGHT);

	ftMap1.insert(ft::pair<std::string, int>("*", 42));
	ftMap1.insert(ft::pair<std::string, int>("+", 43));
	ftMap1.insert(ft::pair<std::string, int>("-", 45));
	stdMap1.insert(std::pair<std::string, int>("*", 42));
	stdMap1.insert(std::pair<std::string, int>("+", 43));
	stdMap1.insert(std::pair<std::string, int>("-", 45));
	printComparison("Content ~ After insert(value)", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);

	ftMap2.clear();
	stdMap2.clear();

	ftMap2.insert<ft::map<std::string, int>::iterator>(ftMap1.begin(), ftMap1.end());
	stdMap2.insert<std::map<std::string, int>::iterator>(stdMap1.begin(), stdMap1.end());
	printComparison("Content ~ After insert(iterator, iterator)", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);

	ftMap2.insert(ftMap2.begin(), ft::pair<std::string, int>("#", 35));
	stdMap2.insert(stdMap2.begin(), std::pair<std::string, int>("#", 35));
	printComparison("Content ~ After insert(hint, value)", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);

	// Erase
	printSection("Erase", CLR_GREEN_BRIGHT);

	printComparison("size() ~ Before erase(begin())", ftMap2.size(), stdMap2.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ Before erase(begin())", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);
	ftMap2.erase(ftMap2.begin());
	stdMap2.erase(stdMap2.begin());
	printComparison("size() ~ After erase(begin())", ftMap2.size(), stdMap2.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ After erase(begin())", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);

	printComparison("size() ~ Before erase(begin(), end())", ftMap2.size(), stdMap2.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ Before erase(begin(), end())", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);
	ftMap2.erase(ftMap2.begin(), ftMap2.end());
	stdMap2.erase(stdMap2.begin(), stdMap2.end());
	printComparison("size() ~ After erase(begin(), end())", ftMap2.size(), stdMap2.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ After erase(begin(), end())", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);

	printComparison("size() ~ Before erase(\"b\")", ftMap3.size(), stdMap3.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ Before erase(\"b\")", getMapContentAsStr(ftMap3), getMapContentAsStr(stdMap3), CLR_GREEN_BRIGHT);
	ftMap3.erase("b");
	stdMap3.erase("b");
	printComparison("size() ~ After erase(\"b\")", ftMap3.size(), stdMap3.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ After erase(\"b\")", getMapContentAsStr(ftMap3), getMapContentAsStr(stdMap3), CLR_GREEN_BRIGHT);

	printComparison("size() ~ Before erase(\"z\")", ftMap3.size(), stdMap3.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ Before erase(\"z\")", getMapContentAsStr(ftMap3), getMapContentAsStr(stdMap3), CLR_GREEN_BRIGHT);
	ftMap3.erase("z");
	stdMap3.erase("z");
	printComparison("size() ~ After erase(\"z\")", ftMap3.size(), stdMap3.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ After erase(\"z\")", getMapContentAsStr(ftMap3), getMapContentAsStr(stdMap3), CLR_GREEN_BRIGHT);

	// Clear, empty, size
	printSection("Clear, empty, size", CLR_GREEN_BRIGHT);

	printComparison("empty()", ftMap4.empty(), stdMap4.empty(), CLR_GREEN_BRIGHT);
	printComparison("size()", ftMap4.size(), stdMap4.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ Before clear()", getMapContentAsStr(ftMap4), getMapContentAsStr(stdMap4), CLR_GREEN_BRIGHT);
	ftMap4.clear();
	stdMap4.clear();
	printComparison("empty()", ftMap4.empty(), stdMap4.empty(), CLR_GREEN_BRIGHT);
	printComparison("size()", ftMap4.size(), stdMap4.size(), CLR_GREEN_BRIGHT);
	printComparison("Content ~ After clear()", getMapContentAsStr(ftMap4), getMapContentAsStr(stdMap4), CLR_GREEN_BRIGHT);

	// Find
	printSection("Find", CLR_GREEN_BRIGHT);

	printComparison("Content", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);
	printComparison("find(\"*\")", ftMap1.find("*")->second, stdMap1.find("*")->second, CLR_GREEN_BRIGHT);
	printComparison("find(\"z\") == end()", ftMap1.find("z") == ftMap1.end(), stdMap1.find("z") == stdMap1.end(), CLR_GREEN_BRIGHT);

	// Element Access
	printSection("Element Access", CLR_GREEN_BRIGHT);

	printComparison("Content", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);

	printComparison("at(\"-\")", ftMap1.at("-"), stdMap1.at("-"), CLR_GREEN_BRIGHT);
	std::cout << std::endl << "at(\"z\")" << std::endl;
	std::string	except = "";
	bool		ok = false;
	try
	{
		std::cout << CLR_WHITE << std::setw(5) << "ft: " << CLR_WHITE_UNDERLINED << ftMap1.at("z") << CLR_GREEN_BRIGHT << std::endl;
	}
	catch (const std::out_of_range &e)
	{
		std::cout << CLR_WHITE << std::setw(5) << CLR_WHITE_UNDERLINED << e.what() << CLR_GREEN_BRIGHT << std::endl;
		except = e.what();
	}
	try
	{
		std::cout << CLR_WHITE << std::setw(5) << "std: " << CLR_WHITE_UNDERLINED << stdMap1.at("z") << CLR_GREEN_BRIGHT << std::endl;
	}
	catch (const std::out_of_range &e)
	{
		std::cout << CLR_WHITE << std::setw(5) << CLR_WHITE_UNDERLINED << e.what() << CLR_GREEN_BRIGHT << std::endl;
		if (except == e.what())
		{
			ok = true;
		}
	}
	if (ok)
	{
		std::cout << CLR_GREEN_BOLD << CLR_GREEN_UNDERLINED << "OK" << CLR_GREEN_BRIGHT << std::endl;
	}
	else
	{
		std::cout << CLR_RED_BOLD << CLR_RED_UNDERLINED << "KO" << CLR_GREEN_BRIGHT << std::endl;
	}
	printComparison("[\"-\"]", ftMap1["-"], stdMap1["-"], CLR_GREEN_BRIGHT);
	printComparison("Content ~ Before operator[] on non-existing key", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);
	printComparison("[\"z\"]", ftMap1["z"], stdMap1["z"], CLR_GREEN_BRIGHT);
	printComparison("Content ~ After operator[] on non-existing key", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);

	// Swap
	printSection("Swap", CLR_GREEN_BRIGHT);

	printComparison("Content (1) ~ Before swap()", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);
	printComparison("Content (2) ~ Before swap()", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);
	ftMap1.swap(ftMap2);
	stdMap1.swap(stdMap2);
	printComparison("Content (1) ~ After swap()", getMapContentAsStr(ftMap1), getMapContentAsStr(stdMap1), CLR_GREEN_BRIGHT);
	printComparison("Content (2) ~ After swap()", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);

	// max_size
	printSection("max_size", CLR_GREEN_BRIGHT);

	std::cout << std::endl << "max_size" << std::endl;
	std::cout << CLR_WHITE << "max_size() will differ since it is related to the RBT nodes size, which is not identical for all implementations." << CLR_GREEN_BRIGHT << std::endl;
	std::cout << CLR_WHITE << std::setw(5) << "ft: " << CLR_WHITE_UNDERLINED << ftMap2.max_size() << CLR_GREEN_BRIGHT << std::endl;
	std::cout << CLR_WHITE << std::setw(5) << "std: " << CLR_WHITE_UNDERLINED << stdMap2.max_size() << CLR_GREEN_BRIGHT << std::endl;

	// Bounds
	printSection("Bounds", CLR_GREEN_BRIGHT);

	printComparison("lower_bound(\"-\")", ftMap2.lower_bound("-")->second, stdMap2.lower_bound("-")->second, CLR_GREEN_BRIGHT);
	printComparison("upper_bound(\"-\")", ftMap2.upper_bound("-")->second, stdMap2.upper_bound("-")->second, CLR_GREEN_BRIGHT);
	printComparison("equal_range(\"-\")->first", ftMap2.equal_range("-").first->second, stdMap2.equal_range("-").first->second, CLR_GREEN_BRIGHT);
	printComparison("equal_range(\"-\")->second", ftMap2.equal_range("-").second->second, stdMap2.equal_range("-").second->second, CLR_GREEN_BRIGHT);

	// Comparison Operators
	printSection("Comparison Operators", CLR_GREEN_BRIGHT);

	ft::map<std::string, int>	ftMap5;
	std::map<std::string, int>	stdMap5;

	// Comment assignment for less comparison.
	// Comment insert() for equal comparison.
	// Uncomment both for bigger comparison.

	ftMap5 = ftMap2;
	stdMap5 = stdMap2;

	ftMap5.insert(ft::make_pair<std::string, int>("abc", 98));
	stdMap5.insert(std::make_pair<std::string, int>("abc", 98));

	printComparison("Content (lhs)", getMapContentAsStr(ftMap5), getMapContentAsStr(stdMap5), CLR_GREEN_BRIGHT);
	printComparison("Content (rhs)", getMapContentAsStr(ftMap2), getMapContentAsStr(stdMap2), CLR_GREEN_BRIGHT);

	printComparison("==", ftMap5 == ftMap2, stdMap5 == stdMap2, CLR_GREEN_BRIGHT);
	printComparison("!=", ftMap5 != ftMap2, stdMap5 != stdMap2, CLR_GREEN_BRIGHT);
	printComparison("<", ftMap5 < ftMap2, stdMap5 < stdMap2, CLR_GREEN_BRIGHT);
	printComparison(">", ftMap5 > ftMap2, stdMap5 > stdMap2, CLR_GREEN_BRIGHT);
	printComparison("<=", ftMap5 <= ftMap2, stdMap5 <= stdMap2, CLR_GREEN_BRIGHT);
	printComparison(">=", ftMap5 >= ftMap2, stdMap5 >= stdMap2, CLR_GREEN_BRIGHT);

	std::cout << std::endl << CLR_RESET << "End of tests: " << CLR_GREEN_BRIGHT << "Map" << CLR_RESET << std::endl << std::endl;
}
