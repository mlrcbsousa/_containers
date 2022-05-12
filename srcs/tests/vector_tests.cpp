#include "tests/tests.hpp"
#include "tests/ansi_colors.hpp"

#include "vector.hpp"
#include <vector>

void	vector_tests(void)
{
	std::cout << std::endl << "Testing: " << CLR_BLUE_BRIGHT << "Vector" << std::endl;

	// Constructors
	printSection("Constructors", CLR_BLUE_BRIGHT);

	ft::vector<int>		ftVector1;	// Default constructor
	ftVector1.push_back(1);
	ftVector1.push_back(2);
	ftVector1.push_back(3);
	std::vector<int>	stdVector1;	// Default constructor
	stdVector1.push_back(1);
	stdVector1.push_back(2);
	stdVector1.push_back(3);
	printComparison("Content ~ Default Constructor + push_back()", getVectorContentAsStr(ftVector1), getVectorContentAsStr(stdVector1), CLR_BLUE_BRIGHT);

	ft::vector<int>		ftVector2(ftVector1);	// Copy constructor
	std::vector<int>	stdVector2(stdVector1);	// Copy constructor
	printComparison("Content ~ Copy Constructor", getVectorContentAsStr(ftVector2), getVectorContentAsStr(stdVector2), CLR_BLUE_BRIGHT);

	ft::vector<int>		ftVector3(10);	// Constructor with default value inserted N times
	std::vector<int>	stdVector3(10);	// Constructor with default value inserted N times
	printComparison("Content ~ Value Constructor", getVectorContentAsStr(ftVector3), getVectorContentAsStr(stdVector3), CLR_BLUE_BRIGHT);

	ft::vector<int>		ftVector4(ftVector1.begin(), ftVector1.end());		// Range constructor
	std::vector<int>	stdVector4(stdVector1.begin(), stdVector1.end());	// Range constructor
	printComparison("Content ~ Range Constructor", getVectorContentAsStr(ftVector4), getVectorContentAsStr(stdVector4), CLR_BLUE_BRIGHT);

	// Assignment Operator
	printSection("Assignment Operator", CLR_BLUE_BRIGHT);

	ft::vector<int>		ftVector5 = ftVector1;
	std::vector<int>	stdVector5 = stdVector1;
	printComparison("Content ~ Assignment Operator", getVectorContentAsStr(ftVector5), getVectorContentAsStr(stdVector5), CLR_BLUE_BRIGHT);

	// Iterators
	printSection("Iterators", CLR_BLUE_BRIGHT);

	printComparison("begin()", *ftVector1.begin(),  *stdVector1.begin(), CLR_BLUE_BRIGHT);
	printComparison("end() - 1", *(stdVector1.end() - 1),  *(stdVector1.end() - 1), CLR_BLUE_BRIGHT);
	printComparison("rbegin()", *ftVector1.rbegin(), *stdVector1.rbegin(), CLR_BLUE_BRIGHT);
	printComparison("rend() - 1", *(stdVector1.rend() - 1),  *(stdVector1.rend() - 1), CLR_BLUE_BRIGHT);

	// Insertion
	printSection("Insertion", CLR_BLUE_BRIGHT);

	ftVector2.assign(5, 42);
	ftVector3.assign(ftVector1.begin(), ftVector1.end());

	stdVector2.assign(5, 42);
	stdVector3.assign(stdVector1.begin(), stdVector1.end());

	printComparison("at(4) ~ After copy assign()", ftVector2.at(4), stdVector2.at(4), CLR_BLUE_BRIGHT);
	printComparison("at(2) ~ After range assign()", ftVector3.at(2), stdVector3.at(2), CLR_BLUE_BRIGHT);

	ftVector1.push_back(123);
	ftVector1.push_back(456);

	stdVector1.push_back(123);
	stdVector1.push_back(456);

	printComparison("at(4) ~ After push_back()", ftVector1.at(4), stdVector1.at(4), CLR_BLUE_BRIGHT);

	printComparison("Content", getVectorContentAsStr(ftVector1), getVectorContentAsStr(stdVector1), CLR_BLUE_BRIGHT);
	ftVector1.insert(ftVector1.insert(ftVector1.begin(), 42), 3, 98);
	stdVector1.insert(stdVector1.insert(stdVector1.begin(), 42), 3, 98);
	printComparison("Content ~ After insert(insert(begin(), 42), 3, 98)", getVectorContentAsStr(ftVector1), getVectorContentAsStr(stdVector1), CLR_BLUE_BRIGHT);

	// Reserve
	printSection("Reserve", CLR_BLUE_BRIGHT);

	ft::vector<int>		ftVector6;
	std::vector<int>	stdVector6;

	printComparison("size() ~ Before reserve(198)", ftVector6.size(), stdVector6.size(), CLR_BLUE_BRIGHT);
	printComparison("capacity() ~ Before reserve(198)", ftVector6.capacity(), stdVector6.capacity(), CLR_BLUE_BRIGHT);
	printComparison("empty() ~ Before reserve(198)", ftVector6.empty(), stdVector6.empty(), CLR_BLUE_BRIGHT);

	ftVector6.reserve(198);
	stdVector6.reserve(198);

	printComparison("size() ~ After reserve(198)", ftVector6.size(), stdVector6.size(), CLR_BLUE_BRIGHT);
	printComparison("capacity() ~ After reserve(198)", ftVector6.capacity(), stdVector6.capacity(), CLR_BLUE_BRIGHT);
	printComparison("empty() ~ After reserve(198)", ftVector6.empty(), stdVector6.empty(), CLR_BLUE_BRIGHT);

	// Capacity, size, empty, front, back, max_size, data, clear
	printSection("Capacity, size, empty, front, back, max_size, data, clear", CLR_BLUE_BRIGHT);

	printComparison("front()", ftVector1.front(), stdVector1.front(), CLR_BLUE_BRIGHT);

	printComparison("back()", ftVector1.back(), stdVector1.back(), CLR_BLUE_BRIGHT);

	printComparison("max_size()", ftVector1.max_size(), stdVector1.max_size(), CLR_BLUE_BRIGHT);

	printComparison("data()[1]", ftVector1.data()[1], stdVector1.data()[1], CLR_BLUE_BRIGHT);

	printComparison("size() ~ Before clear()", ftVector4.size(), stdVector4.size(), CLR_BLUE_BRIGHT);
	ftVector4.clear();
	stdVector4.clear();
	printComparison("size() ~ After clear()", ftVector4.size(), stdVector4.size(), CLR_BLUE_BRIGHT);

	// Resize
	printSection("Resize", CLR_BLUE_BRIGHT);

	printComparison("size() ~ Before resize(5, 42)", ftVector6.size(), stdVector6.size(), CLR_BLUE_BRIGHT);
	printComparison("capacity() ~ Before resize(5, 42)", ftVector6.capacity(), stdVector6.capacity(), CLR_BLUE_BRIGHT);
	printComparison("Content ~ Before resize(5, 42)", getVectorContentAsStr(ftVector6), getVectorContentAsStr(stdVector6), CLR_BLUE_BRIGHT);

	ftVector6.resize(5, 42);
	stdVector6.resize(5, 42);

	printComparison("size() ~ After resize(5, 42) && Before resize(10)", ftVector6.size(), stdVector6.size(), CLR_BLUE_BRIGHT);
	printComparison("capacity() ~ After resize(5, 42) && Before resize(10)", ftVector6.capacity(), stdVector6.capacity(), CLR_BLUE_BRIGHT);
	printComparison("Content ~ After resize(5, 42) && Before resize(10)", getVectorContentAsStr(ftVector6), getVectorContentAsStr(stdVector6), CLR_BLUE_BRIGHT);

	ftVector6.resize(10);
	stdVector6.resize(10);

	printComparison("size() ~ After resize(10)", ftVector6.size(), stdVector6.size(), CLR_BLUE_BRIGHT);
	printComparison("capacity() ~ After resize(10)", ftVector6.capacity(), stdVector6.capacity(), CLR_BLUE_BRIGHT);
	printComparison("Content ~ After resize(10)", getVectorContentAsStr(ftVector6), getVectorContentAsStr(stdVector6), CLR_BLUE_BRIGHT);

	// Swap
	printSection("Swap", CLR_BLUE_BRIGHT);

	printComparison("Content (1)", getVectorContentAsStr(ftVector1), getVectorContentAsStr(stdVector1), CLR_BLUE_BRIGHT);
	printComparison("Content (2)", getVectorContentAsStr(ftVector2), getVectorContentAsStr(stdVector2), CLR_BLUE_BRIGHT);
	printComparison("size() (1)", ftVector1.size(), stdVector1.size(), CLR_BLUE_BRIGHT);
	printComparison("size() (2)", ftVector2.size(), stdVector2.size(), CLR_BLUE_BRIGHT);
	printComparison("capacity() (1)", ftVector1.capacity(), stdVector1.capacity(), CLR_BLUE_BRIGHT);
	printComparison("capacity() (2)", ftVector2.capacity(), stdVector2.capacity(), CLR_BLUE_BRIGHT);
	ftVector1.swap(ftVector2);
	stdVector1.swap(stdVector2);
	printComparison("Content (1) ~ After swap(2)", getVectorContentAsStr(ftVector1), getVectorContentAsStr(stdVector1), CLR_BLUE_BRIGHT);
	printComparison("Content (2) ~ After swap(1)", getVectorContentAsStr(ftVector2), getVectorContentAsStr(stdVector2), CLR_BLUE_BRIGHT);
	printComparison("size() (1) ~ After swap(2)", ftVector1.size(), stdVector1.size(), CLR_BLUE_BRIGHT);
	printComparison("size() (2) ~ After swap(1)", ftVector2.size(), stdVector2.size(), CLR_BLUE_BRIGHT);
	printComparison("capacity() (1) ~ After swap(2)", ftVector1.capacity(), stdVector1.capacity(), CLR_BLUE_BRIGHT);
	printComparison("capacity() (2) ~ After swap(1)", ftVector2.capacity(), stdVector2.capacity(), CLR_BLUE_BRIGHT);

	// Access and modification at specific index
	printSection("Access", CLR_BLUE_BRIGHT);

	printComparison("at(0)", ftVector1.at(0), stdVector1.at(0), CLR_BLUE_BRIGHT);
	ftVector1.at(0) = 101010;
	stdVector1.at(0) = 101010;
	printComparison("at(0) ~ After at(0) = 101010", ftVector1.at(0), stdVector1.at(0), CLR_BLUE_BRIGHT);

	printComparison("[0]", ftVector2[0], stdVector2[0], CLR_BLUE_BRIGHT);
	ftVector2[0] = 101010;
	stdVector2[0] = 101010;
	printComparison("[0] ~ After [0] = 101010", ftVector2[0], stdVector2[0], CLR_BLUE_BRIGHT);

	// Elements Removal
	printSection("Elements Removal", CLR_BLUE_BRIGHT);

	printComparison("size()", ftVector1.size(), stdVector1.size(), CLR_BLUE_BRIGHT);

	ftVector1.pop_back();
	stdVector1.pop_back();
	printComparison("size() ~ After pop_back()", ftVector1.size(), stdVector1.size(), CLR_BLUE_BRIGHT);

	ftVector1.erase(ftVector1.begin() + 1, ftVector1.end());
	stdVector1.erase(stdVector1.begin() + 1, stdVector1.end());
	printComparison("size() ~ After erase(begin() + 1, end())", ftVector1.size(), stdVector1.size(), CLR_BLUE_BRIGHT);

	ftVector1.erase(ftVector1.begin());
	stdVector1.erase(stdVector1.begin());
	printComparison("size() ~ After erase(begin())", ftVector1.size(), stdVector1.size(), CLR_BLUE_BRIGHT);

	// Comparison Operators
	printSection("Comparison Operators", CLR_BLUE_BRIGHT);

	ft::vector<int>		ftVector7;
	std::vector<int>	stdVector7;

	// Comment assignment for less comparison.
	// Comment push_back() for equal comparison.
	// Uncomment both for bigger comparison.

	ftVector7 = ftVector2;
	stdVector7 = stdVector2;

	ftVector7.push_back(3);
	stdVector7.push_back(3);

	printComparison("Content (lhs)", getVectorContentAsStr(ftVector7), getVectorContentAsStr(stdVector7), CLR_BLUE_BRIGHT);
	printComparison("Content (rhs)", getVectorContentAsStr(ftVector2), getVectorContentAsStr(stdVector2), CLR_BLUE_BRIGHT);

	printComparison("==", ftVector7 == ftVector2, stdVector7 == stdVector2, CLR_BLUE_BRIGHT);
	printComparison("!=", ftVector7 != ftVector2, stdVector7 != stdVector2, CLR_BLUE_BRIGHT);
	printComparison("<", ftVector7 < ftVector2, stdVector7 < stdVector2, CLR_BLUE_BRIGHT);
	printComparison(">", ftVector7 > ftVector2, stdVector7 > stdVector2, CLR_BLUE_BRIGHT);
	printComparison("<=", ftVector7 <= ftVector2, stdVector7 <= stdVector2, CLR_BLUE_BRIGHT);
	printComparison(">=", ftVector7 >= ftVector2, stdVector7 >= stdVector2, CLR_BLUE_BRIGHT);

	std::cout << std::endl << CLR_RESET << "End of tests: " << CLR_BLUE_BRIGHT << "Vector" << CLR_RESET << std::endl << std::endl;
}
