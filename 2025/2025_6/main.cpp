#include <iosfwd>
#include <fstream>
#include <iostream>
#include <list>
#include <string>
#include <vector>

int main ()
{
	std::fstream input ("input.txt");

	std::string line;
	std::vector<long long> problem_solutions;
	std::vector<std::vector<int>> numbers;
	
	while (std::getline(input, line))
	{
		int problem_idx = 0;
		std::cout << '\n';

		for (int i = 0; i < line.size(); i++)
		{
			if (line[i] == ' ')
				continue;

			std::string current_element;
			current_element.push_back(line[i]);
			for (int j = i + 1; line[j] != ' ' && j < line.size(); j++)
			{
				current_element.push_back(line[j]);
				i = j + 1;
			}

			if (current_element[0] == '*')
			{
				long long problem_solution = 1;
				for (int n = 0; n < numbers[problem_idx].size(); n++)
				{
					problem_solution *= numbers[problem_idx][n];
					std::cout << " Numbers are " << numbers[problem_idx][n] << ' ';
				}
					

				std::cout << "Found a *" << '\n';

				problem_solutions.push_back(problem_solution);
				problem_idx++;
				continue;
			}
			
			if (current_element[0] == '+')
			{
				long long problem_solution = 0;
				for (int n = 0; n < numbers[problem_idx].size(); n++)
				{
					problem_solution += numbers[problem_idx][n]; 
					std::cout << " Numbers are " << numbers[problem_idx][n] << ' ';
				}
					

				std::cout << "Found a +" << '\n';

				problem_solutions.push_back(problem_solution);
				problem_idx++;
				continue;
			}

			std::cout << "Found a number " << current_element << '\n';

			if (problem_idx >= numbers.size())
				numbers.push_back({});

			numbers[problem_idx].push_back(std::stoi(current_element));
			problem_idx++;
		}
	}

	long long final_sum = 0;
	for (const long long& problem : problem_solutions)
		final_sum += problem;

	std::cout << final_sum;
}
