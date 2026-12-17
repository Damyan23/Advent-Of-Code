#include <sstream>
#include <fstream>	
#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> split(const std::string& s, char delim) {
	std::vector<std::string> result;
	std::stringstream ss(s);
	std::string item;

	while (getline(ss, item, delim)) {
		result.push_back(item);
	}

	return result;
}

int main ()
{
	std::ifstream input("input.txt");

	char ch;
	std::string input_as_one_string;
	while (input >> ch)
	{
		input_as_one_string.push_back(ch);
	}

	std::vector<std::string> v = split(input_as_one_string, ',');
	std::vector<std::pair<std::string, std::string>> range_pair;

	for (auto& entry : v)
	{
		std::vector<std::string> dash_split = split(entry, '-');
		range_pair.push_back({ dash_split[0], dash_split[1] });
	}

	long long ids_sum = 0;
	for (auto& pair : range_pair)
	{
		long long from = std::stoll(pair.first);
		long long to = std::stoll(pair.second);

		for (long long id = from; id <= to; id++)
		{
			std::string id_string = std::to_string(id);

			for (int chunk_length = 1; chunk_length <= id_string.size() / 2; chunk_length++)
			{
				if (id_string.size() % chunk_length == 0)
				{

					std::vector<std::string> chunks;
					chunks.reserve(id_string.size() / chunk_length);

					for (int i = 0; i < id_string.size() / chunk_length; i++)
					{
						chunks.push_back(id_string.substr(i * chunk_length, chunk_length));
					}


					std::string& string_to_compare_against = chunks[0];
					bool is_id_valid = true;
					for (const std::string& chunk : chunks)
					{
						if (chunk != string_to_compare_against)
						{
							is_id_valid = true;
							break;
						}

						is_id_valid = false;
					}


					if (is_id_valid)
						continue;

					ids_sum += id;
					break;
				}
			}
		}
	}

	std::cout << "Number of invalid ids " << ids_sum;
}