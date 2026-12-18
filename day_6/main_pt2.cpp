// find the corners (they have 2 connecting lights)
// find two opposing sides (like center bottom and center top)
// Then we can find the shortest path with a breadth first search and because its orthoginal, it will be the center.
// 
// If we can't get two opposing sides, then try all center side configurations and look for the shortest path. I believe the center would be the shortest path?
// This might be harder than I suspected since there is no way to tell just from like, distance if two sides are opposite or adjacent...

// we can follow three light paths to one corner (adjacent) and then three light paths down to the center, then we can do a shortest path like bfs or dijkstra
// 
// 
// OK so part 2, we can outline our outer square, then remove all the points in that square and do it again with the smaller square, and then at the end have concentric squares we can then orient.
// 
// OR we can do the minecraft water fill in where we know a corner 3, we can assign a direction to them, and then now we have other pairs of 3 because we have all the walls too, so we can fill it in that way.
// This method i think I like better
// 
// Then at the end we can orient and change the positions to match the three coordinates: 
// The light with ID 1 goes at coordinates 47,30.
// The light with ID 2 goes at coordinates 29,59.
// The light with ID 3 goes at coordinates 56,35.

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <set>
#include <queue>

#include <ranges>
#include <string>
#include <string_view>
#include <print>

#include <algorithm>
#include <cmath>

using namespace std;

int main(){
	
	unordered_map<int,set<int>> map{};
	
	string line{};
	while (getline(cin, line)) {
		// cout << "Cur input line: " << line << endl;
		string_view sv = line;
		
		if (auto pos = sv.find('-'); pos != std::string_view::npos) {
			string_view left  = sv.substr(0, pos); // Safe: views into `line`
			string_view right = sv.substr(pos + 1); // Safe: views into `line`
	
			int from = stoi(string(left));
	
			for (auto r : views::split(right, ',')) {
				string_view p(r);
				int to = stoi(string(p));

				// insert a vector if not already there, and push the value to the vector. i think they are unique and not bidirectional in their input. otherwise we could do a set instead of a vector.
				map.try_emplace(from).first->second.insert(to);

				// do the opposite now
				map.try_emplace(to).first->second.insert(from);
			}
		}
	}

	vector<int> corners{};
	vector<int> sides{};
	vector<int> filler{};
	

	int count = map.size();
	int side_length = sqrt(count);
	for(auto [k,v] : map) {
		switch (v.size()) {
			case 2:
				corners.push_back(k);
				break;
			case 3:
				sides.push_back(k);
				break;
			default:
				filler.push_back(k);
				break;
		}
		
		// cout << "{" << k << ":";
		// print("{}", v);
		// cout << "}" << endl;
	}

	int corner_1 = corners[0]; // our base corner
	int corner_2{};

	int mid{}; // middle from corner 1 in one of the directions
	int mid_opp{}; // middle opposing the mid above.
	
	int cur_idx{};
	
	int cur_node = corner_1;
	int prev_node = corner_1;

	bool done{false};
	
	while(!done) {
		// cout << "Cur: " << cur_node << ", Prev: " << prev_node << endl;
		set<int> s = map.at(cur_node);
		vector<int> next_nodes = vector<int>(s.begin(), s.end());
		sort(next_nodes.begin(), next_nodes.end());
		// println("Cur's neighbors: {}", next_nodes);
		for(int next : next_nodes){ // from smallest to largest
			if (next == prev_node) continue; // skip going backwards
	
			// check if cur is one of the middle points
			if(cur_idx == side_length/2) {
				// cout << "Set mid to " << cur_node << endl;
				mid = cur_node;
			}
			if (cur_idx == (side_length-1)*2 + side_length/2) {
				// cout << "Set opp to " << cur_node << endl;
				mid_opp = cur_node;
				done = true;
				break;
			}
			
			auto next_neighbors = map.at(next);
			// for each adjacent node (there will be one in the list)
			if (next_neighbors.size() <= 3) {	
				// follow the edge
				prev_node = cur_node;
				cur_node = next;
				cur_idx++;
				break;
			}
		}
	}

	// Then we do a breadth first search with a closed list
	set<int> closed{};
	set<int> closed_opp{};

	
	queue<int> open{}; // open list for side 1 
	open.push(mid);
	closed.insert(mid);
	
	queue<int> open_opp{}; // open list for side 2
	open_opp.push(mid_opp);
	closed_opp.insert(mid_opp);

	bool work_opp = false;
	int cmp = -1;

	int center{};
	
	while (!open.empty() && !open_opp.empty()){
		int cur{};
		println("Open    : {}", open);
		println("Open-opp: {}", open_opp);
		println("closed       : {}", closed);
		println("closed-opp   : {}", closed_opp);
		
		if(work_opp) {
			cur = open_opp.front();
			open_opp.pop();
			cmp = open.front();
		} else {
			cur = open.front();
			open.pop();
			cmp = open_opp.front();
		}

		cout << "cur: " << cur << endl;
		
		// Solution Found
		println("cur: {}, cmp: {}", cur, cmp);
		if (work_opp && closed.contains(cur)) {
			center = cur;
			break;
		}
		if (!work_opp && closed_opp.contains(cur)) {
			center = cur;
			break;
		}

		// Add all neighbors to the list
		auto next_neighbors = map.at(cur);
		for(int i : next_neighbors) {
			if(work_opp){
				if(!closed_opp.contains(i)) {
					closed_opp.insert(i);
					open_opp.push(i);
				} 
			}else {
				if(!closed.contains(i)) {
					closed.insert(i);
					open.push(i);
				}
			}
		}
		work_opp = !work_opp;
	}

	cout << "mid: " << mid << ", opp: " << mid_opp << endl;
	cout << "center: " << center << endl;
}
