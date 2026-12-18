// We want to go through sizes of p, where p is the length of the repeating sequence
// Then, we can line up the input into p sized chunks, so it would be n/p (+1) rows and p cols
// With this, we can then check each column to see if they have the same values or ?.
// If all columns match, we can fill in the wildcards as those values and we have found it,
// or skip that part and just give the count of p's size.

#include <cstdio>
#include <iostream>

#include <string>

using namespace std;

size_t solve(const string& line){
	
	for(size_t p = 1; p <= line.size(); p++) {
		// cout << "Testing p=" << p << endl;

		bool valid = true;
		for(int i{}; i < p && valid; i++){ // check every char in the pattern
			char cur = '\0';
			for(int c = i; c < line.size(); c+=p){ // against every possible pattern occurence for that char within `line`
				if(line[c] != '?'){
					if(cur == '\0') cur = line[c]; // set pattern char if empty
					if(cur != line[c]){
						valid = false;
						break; // if pattern value does not match value in the line, the pattern is bad so break
					}
				}
			}
		}
		if(valid) return p;
	}
	return line.size();
}

int main() {
	size_t instructions{};
	string line{};
	while (getline(cin, line)) {
		auto s = solve(line);
		instructions += s;
	}
	cout << instructions << endl;
	return 0;
}
