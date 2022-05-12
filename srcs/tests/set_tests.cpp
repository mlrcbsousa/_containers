#include "tests/tests.hpp"
#include "tests/ansi_colors.hpp"

#include "set.hpp"
#include <set>

void	set_tests(void)
{
	std::cout << std::endl << "Testing: " << CLR_PURPLE_BRIGHT << "Set" << std::endl;

	// Constructors
	printSection("Constructors", CLR_PURPLE_BRIGHT);

	ft::set<int>	ftSet1;		// Default constructor
	ftSet1.insert(97);
	ftSet1.insert(98);
	ftSet1.insert(99);
	std::set<int>	stdSet1;	// Default constructor
	stdSet1.insert(97);
	stdSet1.insert(98);
	stdSet1.insert(99);
	printComparison("Content ~ Default Constructor + insert(value)", getSetContentAsStr(ftSet1), getSetContentAsStr(stdSet1), CLR_PURPLE_BRIGHT);

	ft::set<int>	ftSet2(ftSet1);	// Copy constructor
	std::set<int>	stdSet2(stdSet1);	// Copy constructor
	printComparison("Content ~ Copy Constructor", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);

	ft::set<int>	ftSet3(ftSet1.begin(), ftSet1.end());
	std::set<int>	stdSet3(stdSet1.begin(), stdSet1.end());
	printComparison("Content ~ Range Constructor", getSetContentAsStr(ftSet3), getSetContentAsStr(stdSet3), CLR_PURPLE_BRIGHT);

	// Assignment operator
	printSection("Assignment operator", CLR_PURPLE_BRIGHT);

	ft::set<int>	ftSet4 = ftSet3;
	std::set<int>	stdSet4 = stdSet3;
	printComparison("Content ~ Assignment Operator", getSetContentAsStr(ftSet4), getSetContentAsStr(stdSet4), CLR_PURPLE_BRIGHT);

	// Iterators
	printSection("Iterators", CLR_PURPLE_BRIGHT);

	printComparison("begin()", *ftSet1.begin(), *stdSet1.begin(), CLR_PURPLE_BRIGHT);
	printComparison("rbegin()", *ftSet1.rbegin(), *stdSet1.rbegin(), CLR_PURPLE_BRIGHT);

	// Clear
	printSection("Clear", CLR_PURPLE_BRIGHT);

	printComparison("Content ~ Before Clear", getSetContentAsStr(ftSet1), getSetContentAsStr(stdSet1), CLR_PURPLE_BRIGHT);
	ftSet1.clear();
	stdSet1.clear();
	printComparison("Content ~ After Clear", getSetContentAsStr(ftSet1), getSetContentAsStr(stdSet1), CLR_PURPLE_BRIGHT);

	// Insertion
	printSection("Insertion", CLR_PURPLE_BRIGHT);

	ftSet1.insert(42);
	ftSet1.insert(43);
	ftSet1.insert(45);
	stdSet1.insert(42);
	stdSet1.insert(43);
	stdSet1.insert(45);
	printComparison("Content ~ After insert(value)", getSetContentAsStr(ftSet1), getSetContentAsStr(stdSet1), CLR_PURPLE_BRIGHT);

	ftSet2.clear();
	stdSet2.clear();

	ftSet2.insert<ft::set<int>::iterator>(ftSet1.begin(), ftSet1.end());
	stdSet2.insert<std::set<int>::iterator>(stdSet1.begin(), stdSet1.end());
	printComparison("Content ~ After insert(iterator, iterator)", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);

	ftSet2.insert(ftSet2.begin(), 35);
	stdSet2.insert(stdSet2.begin(), 35);
	printComparison("Content ~ After insert(hint, value)", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);

	// Erase
	printSection("Erase", CLR_PURPLE_BRIGHT);

	printComparison("size() ~ Before erase(begin())", ftSet2.size(), stdSet2.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ Before erase(begin())", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);
	ftSet2.erase(ftSet2.begin());
	stdSet2.erase(stdSet2.begin());
	printComparison("size() ~ After erase(begin())", ftSet2.size(), stdSet2.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ After erase(begin())", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);

	printComparison("size() ~ Before erase(begin(), end())", ftSet2.size(), stdSet2.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ Before erase(begin(), end())", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);
	ftSet2.erase(ftSet2.begin(), ftSet2.end());
	stdSet2.erase(stdSet2.begin(), stdSet2.end());
	printComparison("size() ~ After erase(begin(), end())", ftSet2.size(), stdSet2.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ After erase(begin(), end())", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);

	printComparison("size() ~ Before erase(98)", ftSet3.size(), stdSet3.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ Before erase(98)", getSetContentAsStr(ftSet3), getSetContentAsStr(stdSet3), CLR_PURPLE_BRIGHT);
	ftSet3.erase(98);
	stdSet3.erase(98);
	printComparison("size() ~ After erase(98)", ftSet3.size(), stdSet3.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ After erase(98)", getSetContentAsStr(ftSet3), getSetContentAsStr(stdSet3), CLR_PURPLE_BRIGHT);

	printComparison("size() ~ Before erase(-1)", ftSet3.size(), stdSet3.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ Before erase(-1)", getSetContentAsStr(ftSet3), getSetContentAsStr(stdSet3), CLR_PURPLE_BRIGHT);
	ftSet3.erase(-1);
	stdSet3.erase(-1);
	printComparison("size() ~ After erase(-1)", ftSet3.size(), stdSet3.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ After erase(-1)", getSetContentAsStr(ftSet3), getSetContentAsStr(stdSet3), CLR_PURPLE_BRIGHT);

	// Clear, empty, size
	printSection("Clear, empty, size", CLR_PURPLE_BRIGHT);

	printComparison("empty()", ftSet4.empty(), stdSet4.empty(), CLR_PURPLE_BRIGHT);
	printComparison("size()", ftSet4.size(), stdSet4.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ Before clear()", getSetContentAsStr(ftSet4), getSetContentAsStr(stdSet4), CLR_PURPLE_BRIGHT);
	ftSet4.clear();
	stdSet4.clear();
	printComparison("empty()", ftSet4.empty(), stdSet4.empty(), CLR_PURPLE_BRIGHT);
	printComparison("size()", ftSet4.size(), stdSet4.size(), CLR_PURPLE_BRIGHT);
	printComparison("Content ~ After clear()", getSetContentAsStr(ftSet4), getSetContentAsStr(stdSet4), CLR_PURPLE_BRIGHT);

	// Find
	printSection("Find", CLR_PURPLE_BRIGHT);

	printComparison("Content", getSetContentAsStr(ftSet1), getSetContentAsStr(stdSet1), CLR_PURPLE_BRIGHT);
	printComparison("find(42)", *ftSet1.find(42), *stdSet1.find(42), CLR_PURPLE_BRIGHT);
	printComparison("find(-1) == end()", ftSet1.find(-1) == ftSet1.end(), stdSet1.find(-1) == stdSet1.end(), CLR_PURPLE_BRIGHT);

	// Swap
	printSection("Swap", CLR_PURPLE_BRIGHT);

	printComparison("Content (1) ~ Before swap()", getSetContentAsStr(ftSet1), getSetContentAsStr(stdSet1), CLR_PURPLE_BRIGHT);
	printComparison("Content (2) ~ Before swap()", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);
	ftSet1.swap(ftSet2);
	stdSet1.swap(stdSet2);
	printComparison("Content (1) ~ After swap()", getSetContentAsStr(ftSet1), getSetContentAsStr(stdSet1), CLR_PURPLE_BRIGHT);
	printComparison("Content (2) ~ After swap()", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);

	// max_size
	printSection("max_size", CLR_PURPLE_BRIGHT);

	std::cout << std::endl << "max_size" << std::endl;
	std::cout << CLR_WHITE << "max_size() will differ since it is related to the RBT nodes size, which is not identical for all implementations." << CLR_PURPLE_BRIGHT << std::endl;
	std::cout << CLR_WHITE << std::setw(5) << "ft: " << CLR_WHITE_UNDERLINED << ftSet2.max_size() << CLR_PURPLE_BRIGHT << std::endl;
	std::cout << CLR_WHITE << std::setw(5) << "std: " << CLR_WHITE_UNDERLINED << stdSet2.max_size() << CLR_PURPLE_BRIGHT << std::endl;

	// Bounds
	printSection("Bounds", CLR_PURPLE_BRIGHT);

	printComparison("lower_bound(43)", *ftSet2.lower_bound(43), *stdSet2.lower_bound(43), CLR_PURPLE_BRIGHT);
	printComparison("upper_bound(43)", *ftSet2.upper_bound(43), *stdSet2.upper_bound(43), CLR_PURPLE_BRIGHT);
	printComparison("equal_range(43)->first", *ftSet2.equal_range(43).first, *stdSet2.equal_range(43).first, CLR_PURPLE_BRIGHT);
	printComparison("equal_range(43)->second", *ftSet2.equal_range(43).second, *stdSet2.equal_range(43).second, CLR_PURPLE_BRIGHT);

	// Comparison Operators
	printSection("Comparison Operators", CLR_PURPLE_BRIGHT);

	ft::set<int>	ftSet5;
	std::set<int>	stdSet5;

	// Comment assignment for less comparison.
	// Comment insert() for equal comparison.
	// Uncomment both for bigger comparison.

	ftSet5 = ftSet2;
	stdSet5 = stdSet2;

	ftSet5.insert(98);
	stdSet5.insert(98);

	printComparison("Content (lhs)", getSetContentAsStr(ftSet5), getSetContentAsStr(stdSet5), CLR_PURPLE_BRIGHT);
	printComparison("Content (rhs)", getSetContentAsStr(ftSet2), getSetContentAsStr(stdSet2), CLR_PURPLE_BRIGHT);

	printComparison("==", ftSet5 == ftSet2, stdSet5 == stdSet2, CLR_PURPLE_BRIGHT);
	printComparison("!=", ftSet5 != ftSet2, stdSet5 != stdSet2, CLR_PURPLE_BRIGHT);
	printComparison("<", ftSet5 < ftSet2, stdSet5 < stdSet2, CLR_PURPLE_BRIGHT);
	printComparison(">", ftSet5 > ftSet2, stdSet5 > stdSet2, CLR_PURPLE_BRIGHT);
	printComparison("<=", ftSet5 <= ftSet2, stdSet5 <= stdSet2, CLR_PURPLE_BRIGHT);
	printComparison(">=", ftSet5 >= ftSet2, stdSet5 >= stdSet2, CLR_PURPLE_BRIGHT);

	std::cout << std::endl << CLR_RESET << "End of tests: " << CLR_PURPLE_BRIGHT << "Set" << CLR_RESET << std::endl << std::endl;
}
