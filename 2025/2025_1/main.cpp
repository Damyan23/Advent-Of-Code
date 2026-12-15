#include <fstream>
#include <iostream>
#include <string>

int main ()
{
	std::ifstream input("input.txt");

	int current_safe_number = 50;
	int occurrences_of_zeros = 0;

	std::string entry;
	while (input >> entry)
	{
		char dir = entry[0];

		int value = std::stoi(entry.substr(1));

		if (dir == 'L')
		{
			value = -value;
		}

		int safe_number_before_change = current_safe_number;
		current_safe_number += value;

		if (current_safe_number == 0)
		{
			occurrences_of_zeros++;
			continue;
		}

		if (current_safe_number < 0)
		{
			int number_of_laps = 0;
			while (current_safe_number < 0)
			{
				number_of_laps++;
				current_safe_number += 100;
			}

			occurrences_of_zeros += number_of_laps;

			if (safe_number_before_change == 0)
				occurrences_of_zeros -= 1;

			if (current_safe_number == 0)
				occurrences_of_zeros += 1;
		}
		else if (current_safe_number > 99)
		{
			while (current_safe_number > 99)
			{
				occurrences_of_zeros++;
				current_safe_number -= 100;
			}
		}
	}

	std::cout << '\n' << occurrences_of_zeros;
}
	