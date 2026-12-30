
#include "test_framework.hpp"

#include <iostream>
#include <string>
#include <vector>

int main()
{
	const std::vector<TestCase> &cases = testRegistry();
	std::vector<std::string> failed;

	for (std::size_t i = 0; i < cases.size(); ++i)
	{
		try
		{
			cases[i].function();
			std::cout << "ok   " << cases[i].name << "\n";
		}
		catch (const std::exception &error)
		{
			failed.push_back(cases[i].name + ": " + error.what());
			std::cout << "FAIL " << failed.back() << "\n";
		}
	}
	if (!failed.empty())
	{
		std::cout << "\nfailed tests:\n";
		for (std::size_t i = 0; i < failed.size(); ++i)
			std::cout << "  " << failed[i] << "\n";
	}
	std::cout << "unit: " << cases.size() - failed.size() << " passed, " << failed.size()
			  << " failed" << std::endl;
	return failed.empty() ? 0 : 1;
}
