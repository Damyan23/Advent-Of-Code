#include <vector>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <unordered_map>

namespace 
{
	std::vector<char> WaypointPattern = { 'r', 'o', 'y', 'g', 'b', 'v' };

	std::vector<char> SeparatedInstructions = {};
	std::unordered_map<char, int> InstructionOccurrences;
	std::vector<char> OrderedInstructions = {};

	int StartPointIndex = 0;

	int DistanceBetween(int from, int to)
	{
		return (from - to + WaypointPattern.size()) % WaypointPattern.size();
	}

	int main()
	{
		char content;

		std::ifstream Input("input.txt");

		while (Input >> content)
			SeparatedInstructions.push_back(content);

		for (const auto& Instruction : SeparatedInstructions)
			InstructionOccurrences[Instruction]++;

		int CurrentWaypointIndex = StartPointIndex;
		while (OrderedInstructions.size() < SeparatedInstructions.size())
		{
			int BiggestDistanceToWaypoint = 0;
			int FarthestWaypointIndex = 0;
			for (auto& KV : InstructionOccurrences)
			{
				if (KV.second > 0)
				{
					auto CurrentValue = std::find(WaypointPattern.begin(), WaypointPattern.end(), KV.first);
					int IndexOfCurrentValue = CurrentValue - WaypointPattern.begin();

					if (KV.first == WaypointPattern[CurrentWaypointIndex])
					{
						FarthestWaypointIndex = IndexOfCurrentValue;
						break;
					}

					int DistanceToWaypoint = DistanceBetween(CurrentWaypointIndex, IndexOfCurrentValue);
					if (DistanceToWaypoint > BiggestDistanceToWaypoint)
					{
						BiggestDistanceToWaypoint = DistanceToWaypoint;
						FarthestWaypointIndex = IndexOfCurrentValue;
					}
				}
			}

			OrderedInstructions.push_back(WaypointPattern[FarthestWaypointIndex]);
			InstructionOccurrences[WaypointPattern[FarthestWaypointIndex]]--;
			CurrentWaypointIndex = FarthestWaypointIndex;
		}

		int InstructionIndex = 0;
		int Distance = 0;
		CurrentWaypointIndex = 0;
		while (InstructionIndex < OrderedInstructions.size())
		{
			char NextInstruction = OrderedInstructions[InstructionIndex];
			int InstructionIndexInPattern = std::find(WaypointPattern.begin(), WaypointPattern.end(), NextInstruction) - WaypointPattern.begin();

			if (NextInstruction == WaypointPattern[CurrentWaypointIndex])
				Distance += WaypointPattern.size();
			else
				Distance += DistanceBetween(CurrentWaypointIndex, InstructionIndexInPattern);

			CurrentWaypointIndex = InstructionIndexInPattern;
			InstructionIndex++;
		}


		std::cout << Distance;
	}

}