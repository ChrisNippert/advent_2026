#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>

#include <unordered_map>

#include <vector>

#include <string>

using namespace std;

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

bool equals(string wildcard, string input){
	for(size_t i{}; i < input.size(); i++) {
		if(wildcard[i] != '?' && input[i] != wildcard[i]){
			return false;
		}
	}
	return true;
}

optional<size_t> solve(string line){
	vector<char> base_letters{'r','o','y','g','b','v'};
	// cout << "Solving called on " << line << endl;
	auto map = get_occurences(line);
	vector<char> letters{};
	for(auto [k, v] : map) {
		if(find(base_letters.begin(), base_letters.end(), k) != base_letters.end()) letters.push_back(k);
	}
	if(letters.empty()) return 1; // small shortcut since if no letters, it will just be one letter (we choose r)
	string cur{};
	cur.push_back(letters[0]);
	
	while(cur.size() <= line.size()){
		if(equals(line, repeater(cur, line.size()))) {
			// cout << "Solution found: " << cur << endl;
			return cur.size();
		}
		// cout << "Evaulating " << cur << " to equal " << line << endl;

		int last = cur.size()-1; // rightmost char
		while(last >= 0){ 
			int idx = find(letters.begin(), letters.end(), cur[last]) - letters.begin(); // get the letter at `last` (the index to it in letters)
			idx++;

			if(idx < letters.size()){ // no rollover so we are chill
				cur[last] = letters[idx];
				break;
			}

			cur[last] = letters[0]; // rollover last
			last--; // go to the char to the left
		}

		if(last < 0){
			cur = cur + letters[0]; // add an 'r' at the end and repeat
		}
		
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
