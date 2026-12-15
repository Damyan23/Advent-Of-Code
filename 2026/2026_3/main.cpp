#include <fstream>
#include <iostream>
#include <string>
#include <vector>


std::vector<std::string> grid = {};

struct entry_coordinates
{
	int x;
	int y;
};

int get_squares (const entry_coordinates origin, int square_size)
{
	int AmountOfSquares = 0;

	for (int i = 0; i < square_size - 1; i ++)
	{
		const char top_left = grid[origin.y][origin.x + i];
		const char top_right = grid[origin.y + i][origin.x + square_size - 1];
		const char bottom_left = grid[origin.y + square_size - 1 - i][origin.x];
		const char bottom_right = grid[origin.y + square_size - 1][origin.x + square_size - 1 - i];

		if (top_left == '#' && top_right == '#' && bottom_left == '#' && bottom_right == '#')
			AmountOfSquares++;
	}

	return AmountOfSquares;
}

int main ()
{
	std::ifstream Input("input.txt");
	
	if (!Input) { std::cerr << "no input\n"; return 1; }

	std::string line;
	while (std::getline(Input, line))
	{
		grid.push_back(line);
	}

	int amount_of_squares = 0;
	 
	const int h = (int)grid.size();
	const int w = (int)grid[0].size();

	for (int size = 2; size <= h; size++)
	{
		for (int y = 0; y + size - 1 < h; y++)
		{
			for (int x = 0; x + size - 1 < w; x++)
			{
				amount_of_squares += get_squares({ x, y }, size);
			}
		}
	}

	std::cout << amount_of_squares;
}
