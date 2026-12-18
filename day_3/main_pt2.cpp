#include <cstddef>
#include <cstdio>
#include <iostream>
#include <optional>
#include <tuple>

#include <string>

#include <vector>
#include <ranges>

using namespace std;

// With two coordinate pairs, we can get the adjacent and opposite lengths between them to calculate the size and rotation of the whole square
optional<vector<tuple<size_t, size_t>>> get_square_coords(tuple<size_t, size_t> rcl, tuple<size_t, size_t> rct) {
	size_t r_movement{}, u_movement{};
	auto [lr, lc] = rcl;
	auto [tr, tc] = rct;
	u_movement = -((int)tr-(int)lr);
	r_movement = tc - lc;
	// if(r_movement > tr) return nullopt;
	// if(r_movement > lr) return nullopt;
	// cout << "Umovement,Rmovement: " << u_movement << "," << r_movement << endl;
	// cout << "tc,tr,lc,lr: " << tr << "," << tc << "," << lr << "," << lc << endl;
	tuple<size_t, size_t> rcr = {tr + r_movement, tc + u_movement};
	tuple<size_t, size_t> rcb = {lr + r_movement, lc + u_movement};
	return {{rcl, rct, rcr, rcb}};
}

vector<tuple<size_t, size_t>> get_all_coords_up_right(const vector<vector<char>>& map_lines, tuple<size_t, size_t> rc, size_t rows, size_t cols) {
	// returns points up and to the right of the source coord
	auto [cur_r, cur_c] = rc;
	vector<tuple<size_t, size_t>> coords{};

	auto cur_r_but_an_int = ((int)cur_r)-1;
	
	while(cur_r_but_an_int >= 0) {
		while(cur_c < cols) {
			// cout << "Checking " << cur_r_but_an_int << ", " << cur_c << " = " << map_lines[cur_r_but_an_int][cur_c] << endl;
			if(auto [compr,compc] = rc; compr == cur_r_but_an_int && compc == cur_c) {}
			else if(map_lines[cur_r_but_an_int][cur_c] == '#') {
				coords.push_back({cur_r_but_an_int, cur_c});
			}
			cur_c++;
		}
		cur_c = get<1>(rc);
		cur_r_but_an_int--;
	}
	return coords;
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

	cout << rows << ", " << cols << endl;

	size_t squares{};

	for (auto [r, rc]: std::views::enumerate(map_lines)){
		for (auto [c, cc] : std::views::enumerate(rc)){
			if(cc == '#') {
				// cout << "Checking " << r << ", " << c << endl;
				auto possible_tops = get_all_coords_up_right(map_lines, {r,c}, rows, cols);
				// find all boxes that fit our map from this point
				// cout << "Got " << possible_tops.size() << " tops for " << r << ", " << c << endl;
				for(auto top : possible_tops){
					if (auto coords = get_square_coords({r,c}, top)) {
						bool square = true;
						// cout << "Coords: ";
						// println("{}", *coords);
						for(auto [coord_r, coord_c] : *coords){
							// bound check
							if(coord_r >= rows) {
								square = false;
								break;
							}
							if(coord_c >= cols){
								square = false;
								break;
							}
							// cout << "Within bounds: " << coord_r << ", " << coord_c << endl;
							 
							if(map_lines[coord_r][coord_c] != '#') {
								// cout << "NOT A SQUARE: " << coord_r << ", " << coord_c << endl;
								square = false;
								break;
							}
						}
						if(square){
							
							// cout << "Square at: ";
							// println("{}", *coords);
							squares++;
						}
					}
				}
			}
		}
	}
	cout << squares << endl;
	return 0;
}
