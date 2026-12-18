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
		string pattern(p, '\0');

		bool valid = true;
		int pattern_idx{};
		for(int c{}; c < line.size(); c++){
			if(line[c] != '?'){
				if(pattern[pattern_idx] == '\0') pattern[pattern_idx] = line[c]; // set pattern char if should
				if(pattern[pattern_idx] != line[c]){
					valid = false;
					break; // if pattern value does not match value in the line, the pattern is bad so break
				}
			}
			
			pattern_idx++;
			if(pattern_idx >= pattern.size()){
				pattern_idx = pattern_idx%p;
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
