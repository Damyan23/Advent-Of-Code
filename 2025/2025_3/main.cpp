
#include <iosfwd>
#include <fstream>
#include <iostream>
#include <list>
#include <set>
#include <string>
#include <vector>

int number_of_batteries = 12;

int convert_char_to_int (const char& c)
{
	return int(c) - 48;
}

int main ()
{
	std::fstream input("input.txt");

	std::string line;

	long long joltage_sum = 0;
	while (input >> line)
	{
		int biggest_joltage = INT_MIN;
		int biggest_joltage_idx = 0;

		std::vector<std::pair<int, int>> desc;

		for (int i = 0; i <= line.size() - number_of_batteries; i++)
		{
			char& c = line[i];
			int joltage = convert_char_to_int(c);

			if (joltage > biggest_joltage)
			{
				biggest_joltage = joltage;
				biggest_joltage_idx = i;
			}
		}


		desc.push_back({ biggest_joltage , biggest_joltage_idx});
		while (desc.size() < number_of_batteries)
		{
			std::pair<int, int> previous_number = desc.back();

			int current_biggeest_number = 0;
			int idx = 0;
			for (int i = previous_number.second + 1; i <= line.size() - (number_of_batteries - desc.size()); i++)
			{
				int current_number = convert_char_to_int(line[i]);

				if (current_number > current_biggeest_number)
				{
					current_biggeest_number = current_number;
					idx = i;
				}
					
			}

			desc.push_back({ current_biggeest_number, idx });
		}

		
		long long number = 0;
		for (const auto& Pairs : desc)
		{
			number = (number * 10) + Pairs.first;
		}

		joltage_sum += number;
	}
	std::cout << joltage_sum;
}
