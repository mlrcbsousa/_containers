#include "tests/tests.hpp"
#include "tests/ansi_colors.hpp"

#include "stack.hpp"
#include <stack>
#include <deque>
#include <list>

void	stack_tests(void)
{
	std::cout << std::endl << "Testing: " << CLR_YELLOW_BRIGHT << "Stack" << std::endl;

	// Constructors
	printSection("Constructors", CLR_YELLOW_BRIGHT);
	ft::stack<int>		ftStack1;	// Default constructor
	ftStack1.push(1);
	ftStack1.push(2);
	ftStack1.push(3);
	std::stack<int>		stdStack1;	// Default constructor
	stdStack1.push(1);
	stdStack1.push(2);
	stdStack1.push(3);
	printComparison("Content ~ Default Constructor + push()", getStackContentAsStr(ftStack1), getStackContentAsStr(stdStack1), CLR_YELLOW_BRIGHT);

	ft::stack<int>		ftStack2(ftStack1);		// Copy constructor
	std::stack<int>		stdStack2(stdStack1);	// Copy constructor
	printComparison("Content ~ Copy Constructor", getStackContentAsStr(ftStack2), getStackContentAsStr(stdStack2), CLR_YELLOW_BRIGHT);

	ft::stack<int, std::deque<int> >	ftStack3;	// Default constructor specifying the underlying container
	std::stack<int, std::deque<int> >	stdStack3;	// Default constructor specifying the underlying container
	printComparison("Content ~ Default Constructor (with 'std::deque' as underlying container)", getStackContentAsStr(ftStack3), getStackContentAsStr(stdStack3), CLR_YELLOW_BRIGHT);

	ft::stack<int, std::list<int> >		ftStack4;	// Default constructor specifying the underlying container
	std::stack<int, std::list<int> >	stdStack4;	// Default constructor specifying the underlying container
	printComparison("Content ~ Default Constructor (with 'std::list' as underlying container)", getStackContentAsStr(ftStack4), getStackContentAsStr(stdStack4), CLR_YELLOW_BRIGHT);

	// Insertion
	printSection("Insertion", CLR_YELLOW_BRIGHT);
	ftStack1.push(4);
	ftStack1.push(5);
	ftStack1.push(6);

	stdStack1.push(4);
	stdStack1.push(5);
	stdStack1.push(6);
	printComparison("size() ~ After push()", ftStack1.size(), stdStack1.size(), CLR_YELLOW_BRIGHT);
	printComparison("Content ~ After push()", getStackContentAsStr(ftStack1), getStackContentAsStr(stdStack1), CLR_YELLOW_BRIGHT);

	// Assignment Operator
	printSection("Assignment Operator", CLR_YELLOW_BRIGHT);
	ft::stack<int>	ftStack5 = ftStack1;
	std::stack<int>	stdStack5 = stdStack1;

	printComparison("size() ~ After operator=", ftStack5.size(), stdStack5.size(), CLR_YELLOW_BRIGHT);
	printComparison("Content ~ After operator=", getStackContentAsStr(ftStack5), getStackContentAsStr(stdStack5), CLR_YELLOW_BRIGHT);

	// Other underlying containers
	printSection("Other underlying containers", CLR_YELLOW_BRIGHT);
	ftStack3.push(42);
	stdStack3.push(42);

	printComparison("top() ~ Using another underlying container", ftStack1.top(), stdStack1.top(), CLR_YELLOW_BRIGHT);

	ftStack1.pop();
	stdStack1.pop();

	printComparison("top() ~ After pop() ~ Using another underlying container", ftStack1.top(), stdStack1.top(), CLR_YELLOW_BRIGHT);

	// Element access & modifiers
	printSection("Element access & modifiers", CLR_YELLOW_BRIGHT);
	printComparison("top()", ftStack1.top(), stdStack1.top(), CLR_YELLOW_BRIGHT);

	ftStack1.pop();
	stdStack1.pop();

	printComparison("top() ~ After pop()", ftStack1.top(), stdStack1.top(), CLR_YELLOW_BRIGHT);

	// Capacity
	printSection("Capacity", CLR_YELLOW_BRIGHT);
	printComparison("size()", ftStack1.size(), stdStack1.size(), CLR_YELLOW_BRIGHT);
	printComparison("empty()", ftStack1.empty(), stdStack1.empty(), CLR_YELLOW_BRIGHT);

	ftStack1.pop();
	stdStack1.pop();

	printComparison("empty() ~ After pop()", ftStack1.empty(), stdStack1.empty(), CLR_YELLOW_BRIGHT);
	printComparison("size() ~ After pop()", ftStack1.size(), stdStack1.size(), CLR_YELLOW_BRIGHT);

	// Comparison Operators
	printSection("Comparison Operators", CLR_YELLOW_BRIGHT);

	ft::stack<int>	ftStack6;
	std::stack<int>	stdStack6;

	// Comment assignment for less comparison.
	// Comment push() for equal comparison.
	// Uncomment both for bigger comparison.

	ftStack6 = ftStack2;
	stdStack6 = stdStack2;

	ftStack6.push(1);
	stdStack6.push(1);

	printComparison("Content (lhs)", getStackContentAsStr(ftStack6), getStackContentAsStr(stdStack6), CLR_YELLOW_BRIGHT);
	printComparison("Content (rhs)", getStackContentAsStr(ftStack2), getStackContentAsStr(stdStack2), CLR_YELLOW_BRIGHT);

	printComparison("==", ftStack6 == ftStack2, stdStack6 == stdStack2, CLR_YELLOW_BRIGHT);
	printComparison("!=", ftStack6 != ftStack2, stdStack6 != stdStack2, CLR_YELLOW_BRIGHT);
	printComparison("<", ftStack6 < ftStack2, stdStack6 < stdStack2, CLR_YELLOW_BRIGHT);
	printComparison(">", ftStack6 > ftStack2, stdStack6 > stdStack2, CLR_YELLOW_BRIGHT);
	printComparison("<=", ftStack6 <= ftStack2, stdStack6 <= stdStack2, CLR_YELLOW_BRIGHT);
	printComparison(">=", ftStack6 >= ftStack2, stdStack6 >= stdStack2, CLR_YELLOW_BRIGHT);

	std::cout << std::endl << CLR_RESET << "End of tests: " << CLR_YELLOW_BRIGHT << "Stack" << CLR_RESET << std::endl << std::endl;
}
