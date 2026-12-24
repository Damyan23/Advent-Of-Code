#include <algorithm>
#include <iosfwd>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using Range = std::pair<long long, long long>;

size_t part_one(const std::vector<Range>& ranges, const std::vector<long long>& ingredients)
{
	std::set<long long> fresh_ingredients;

	for (const long long& ingredient : ingredients)
	{
		for (const std::pair<long long, long long>& range : ranges)
		{
			if (ingredient >= range.first && ingredient <= range.second)
				fresh_ingredients.insert(ingredient);
		}
	}

	return fresh_ingredients.size();
}

long long part_two(std::vector<Range> ranges)
{
	std::sort(ranges.begin(), ranges.end());
	long long number_of_possible_fresh_ingredients = 0;
	
	for (int i = 0; i < ranges.size(); i++)
	{
		std::pair<long long, long long>& current_range = ranges[i];
		if (i < ranges.size() - 1)
		{
			std::pair<long long, long long>& next_range = ranges[i + 1];
			if (current_range.second >= next_range.first)
			{
				next_range.second = std::max(current_range.second, next_range.second);
				current_range.second = next_range.first - 1;
			}
		}

		number_of_possible_fresh_ingredients += current_range.second - current_range.first + 1;
	}

	return number_of_possible_fresh_ingredients;
}

int main ()
{
	std::ifstream input("input.txt");

	std::vector<std::pair<long long, long long>> ranges;
	std::vector<long long> ingredients;

	std::string line;
	bool is_ingredient = false;
	while (std::getline(input, line))
	{
		if (line == "")
		{
			is_ingredient = true;
			continue;
		}

		if (!is_ingredient)
		{
			size_t dash = line.find('-');
			long long from = std::stoll(line.substr(0, dash));
			long long to = std::stoll(line.substr(dash + 1));

			std::pair<long long, long long> range = {from, to};
			ranges.push_back(range);
		}
		else
		{
			long long ingredient = std::stoll(line);
			ingredients.push_back(ingredient);
		}
	}
	
	std::cout << "Part one: " << part_one(ranges, ingredients) << "\n";
	std::cout << "Part two: " << part_two(ranges) << "\n";
}
