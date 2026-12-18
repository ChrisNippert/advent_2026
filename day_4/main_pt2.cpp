#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>

#include <unordered_map>

#include <vector>

#include <string>

using namespace std;

// We want to go through sizes of p, where p is the length of the repeating sequence
// Then, we can line up the input into p sized chunks, so it would be n/p (+1) rows and p cols
// With this, we can then check each column to see if they have the same values or ?.
// If all columns match, we can fill in the wildcards as those values and we have found it,
// or skip that part and just give the count of p's size.

unordered_map<char, size_t> get_occurences(string s){
	unordered_map<char, size_t> map{};
	for(char c : s) {
		auto [it, inserted] = map.try_emplace(c, 0);
		it->second++;
	}
	return map;
}

// repeat all chars in s until seq_len is reached
string repeater(string s, size_t seq_len) {
	string ret{};
	while(ret.length() <= seq_len){
		for(char c : s){
			ret += c;
			if(ret.size() >= seq_len) return ret;
		}
	}
	return s;
}

optional<size_t> solve(string line){
	for(size_t p = 1; p <= line.size(); p++) {
		// cout << "Testing p=" << p << endl;
		vector<vector<char>> letters{};

		vector<char> row{};
		size_t idx{};
		while (idx < line.size()){
			while (row.size() < p && idx < line.size()){
				row.push_back(line[idx++]);
			}
			// cout << "row=";
			// println("{}", row);
			letters.push_back(row);
			row.clear();
		}

		// cout << "Created configuration" << endl;

		// check if its a valid configuration
		bool valid = true;
		for(int c{}; c < letters[0].size() && valid; c++){
			char ch = '\0';
			for(int r{}; r < letters.size(); r++){
				if(c >= letters[r].size()) continue; // letters[r][c] doesn't exist
				if(auto l = letters[r][c]; l != '?'){
					if(ch == '\0') {
						ch = l;
					}
					if(l != ch) {
						valid = false;
						break; // invalid configuration
					}
				}
			}
		}
		if(valid) return p;
	}
	return nullopt;
}

int main() {
	size_t instructions{};
	string line{};
	while (getline(cin, line)) {
		if(auto s = solve(line)){
			instructions += *s;
			// cout << *s << " for " << line << endl;
		} else {
			cout << "FAILED AT " << line << endl;
			return 0;
		}
	}

	cout << instructions << endl;
	return 0;
}
