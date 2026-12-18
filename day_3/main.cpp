#include <cstddef>
#include <cstdio>
#include <iostream>
#include <tuple>

#include <string>

#include <vector>
#include <ranges>

using namespace std;

vector<tuple<size_t, size_t>> get_square_coords(size_t r, size_t c, size_t size) {
	return {{r, c}, {r+size, c}, {r, c+size}, {r+size, c+size}};
}

int main() {
	size_t rows{}, cols{};
	vector<vector<char>> map_lines{};
	string map_line{};
	while (getline(cin, map_line)) {
		map_lines.push_back({map_line.begin(), map_line.end()}); // lvalues so push_back does a move constructor
	}
	cols = map_lines[0].size();
	rows = map_lines.size();

	size_t squares{};

	for (auto [r, rc]: std::views::enumerate(map_lines)){
		for (auto [c, cc] : std::views::enumerate(rc)){
			if(cc == '#') {
				// find all boxes that fit our map from this point
				for(size_t s = 1; s+c < cols && s+r < rows; s++){
					auto coords = get_square_coords(r, c, s);
					bool square = true;
					for(auto [coord_r, coord_c] : coords){
						if(map_lines[coord_r][coord_c] != '#') {
							square = false;
							break;
						}
					}
					if(square){
						squares++;
					}
				}
			}
		}
	}
	cout << squares << endl;
	return 0;
}
