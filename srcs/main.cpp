#include "vector.hpp"
#include <vector>
#include "red_black_tree.hpp"
#include "pair.hpp"
#include "map.hpp"
#include <iostream>

int main(void)
{
	ft::vector<char> v;

	v.push_back('b');
	v.push_back('c');
	v.push_back('d');
	v.push_back('e');

	v.insert(v.end() - 2, 'a');

	for (int i = 0; i < (int)v.size(); i++)
	{
		std::cout << v[i] << std::endl;
	}
}
