#include <iosfwd>
#include <fstream>
#include <iostream>
#include <list>
#include <vector>

struct position
{
	position(int x = 0, int y = 0) : x(x), y(y)
	{
		
	}

	int x;
	int y;

	position operator+(const position& b) const
	{
		return { x + b.x, y + b.y };
	}
};



position directions[]
{
	{-1, -1}, // UP LEFT
	{0, -1},  // UP
	{+1, -1}, // UP RIGHT
	{+1, 0},  // RIGHT
	{+1, +1}, // DOWN RIGHT
	{0, +1},  // DOWN
	{-1, +1}, // DOWN LEFT
	{-1, 0},  // LEFT
};

std::vector<std::string> grid;

std::vector<position> get_removable_rolls ()
{
	std::vector<position> removable_rolls;

	for (int y = 0; y < grid.size(); y++)
	{
		std::string& current_line = grid[y];

		for (int x = 0; x < current_line.size(); x++)
		{
			char& current_element = current_line[x];
			if (current_element == '.') continue;
			std::vector<char> neighbours;

			for (const position& direction : directions)
			{
				position neighbour_position = position{ x, y } + direction;
				if (neighbour_position.y < 0 || neighbour_position.y > grid.size() - 1 || neighbour_position.x < 0) continue;
				std::string& neighbour_line = grid[neighbour_position.y];
				if (neighbour_position.x >= neighbour_line.size()) continue;

				char& neighbour = neighbour_line[neighbour_position.x];
				if (neighbour == '@')
					neighbours.push_back(neighbour);
			}

			if (neighbours.size() < 4)
				removable_rolls.push_back(position{ x, y });
		}
	}

	return removable_rolls;
}

int main ()
{
	std::ifstream input ("input.txt");


	std::string line;
	while (input >> line)
		grid.push_back(line);

	int removed_rolls = 0;

	std::vector<position> removable_rolls = get_removable_rolls();
	while (get_removable_rolls().size() > 0)
	{
		for (position& pos : removable_rolls)
		{
			char& current_element = grid[pos.y][pos.x];
			current_element = '.';
			removed_rolls++;
		}

		removable_rolls = get_removable_rolls();
	}
	
	std::cout << removed_rolls;
}
