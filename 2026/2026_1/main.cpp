#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>


// Go through all the entries, you need to find the 3 most common ones
// 


int main()
{
	constexpr int NumberOfEntriesToGet = 3;


	std::ifstream Input ("input.txt");
	int Entry;

	std::unordered_map<int, int> EntriesCount;

	int BiggestEntries[NumberOfEntriesToGet] = {};
	int SmallestEntries[NumberOfEntriesToGet] = {};

	while (Input >> Entry)
	{
		EntriesCount[Entry]++;
	}
	Input.close();

	std::vector<std::pair<int, int>> KV(EntriesCount.begin(), EntriesCount.end());

	std::sort(KV.begin(), KV.end(), [](const auto &left, const auto &right)
	{
		return left.second < right.second;
	});

	for (int i = 0; i < NumberOfEntriesToGet; i++)
	{
		SmallestEntries[i] = KV[i].first;
		BiggestEntries[i] = KV[KV.size() - NumberOfEntriesToGet + i].first;
	}

	std::cout << "Multiply result of biggest occurrences:" << BiggestEntries[0] * BiggestEntries[1] * BiggestEntries[2] << '\n';
	std::cout << "Multiply result of smallest occurrences:" << SmallestEntries[0] * SmallestEntries[1] * SmallestEntries[2] << '\n';
}
