// General
#include "tests/tests.hpp"

int	main(void)
{
	std::cout << "Starting tests..." << std::endl;

	vector_tests();
	stack_tests();
	map_tests();
	set_tests();

	std::cout << "End of tests" << std::endl;
}

void	printSection(std::string sectionName, std::string color)
{
	std::cout << std::endl << CLR_WHITE_BK_BRIGHT << std::setw(6) << std::left << "####" << sectionName << std::setw(6) << std::right << "####" << CLR_RESET << color << std::endl;
}
