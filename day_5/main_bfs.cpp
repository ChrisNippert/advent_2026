#include <iostream>
#include <vector>
#include <functional>

#include <ranges>
#include <string>
#include <string_view>

#include <string>

#include <queue>
#include <unordered_set>

#include <chrono>

using namespace std;

// Instead, what if we make a graph of numbers, where the edges are operations, and for every number, we try every operation on that number. and if we result at a number that exists in the graph, we don't need to go further.
// Then we wait until we have tried every operation on every number that we have found, until nothing is left to do, and we then result in every number

struct Button{
	string label;
	function<string(string)> apply;
};

int main() {
	auto start = chrono::steady_clock::now();
	vector<Button> buttons;
	
	string line{};
	while (getline(cin, line)) {
		for(auto word : views::split(line, ' ')){
			if (word.size() >= 2) {
				string_view sv(word);
				sv.remove_prefix(1); // Drops the first character
				sv.remove_suffix(1); // Drops the last character
				
				string trimmed(sv);
				if(trimmed.size() == 1) {
					// append a number
					char ch = trimmed[0];
					buttons.push_back(Button{
						string(word.begin(), word.end()),
						[ch](string s){	
							if(s == "0") return string{ch};
							s.push_back(ch);
							return s;
						}
					});
				} else if (trimmed.size() == 2) {
					// math op
					char ch = trimmed[1];
					switch(trimmed[0]){
						case '/':
							buttons.push_back(Button{
								std::string(word.begin(), word.end()),
								[ch](string s){	
									return to_string(stoi(s) / (ch - '0')); // auto rounds down because int division
								}
							});
							break;
						case '*':
							buttons.push_back(Button{
								std::string(word.begin(), word.end()),
								[ch](string s){	
									return to_string(stoi(s) * (ch - '0')); // auto rounds down because int division
								}
							});
							break;
					}
				} else if (trimmed == "oct") {
					buttons.push_back(Button{
						std::string(word.begin(), word.end()),
						[](string s){	
							return format("{:o}", stoi(s));
						}
					});
				} else if (trimmed == "bksp") {
					buttons.push_back(Button{
						std::string(word.begin(), word.end()),
						[](string s){	
							if(s.size() <= 1) return to_string(0);
							return s.substr(0, s.size()-1);
						}
					});
				} else {
					// replace
					char ch = trimmed[0];
					char rep = trimmed[trimmed.size()-1];
					buttons.push_back(Button{
						std::string(word.begin(), word.end()),
						[ch, rep](string s){	
							string ret{};
							for(auto c : s) {
								if(c == ch) ret += rep;
								else ret += c;
							}
							return ret;
						}
					});
				}
			}
		}
	}

	// cout << buttons[0]("123") << endl;
	// cout << buttons[1]("123") << endl;
	// cout << buttons[2]("123") << endl;
	// cout << buttons[3]("123") << endl;
	// cout << buttons[4]("123") << endl;
	// cout << buttons[5]("123") << endl;
	// cout << buttons[6]("123") << endl;
	// cout << buttons[7]("123") << endl;
	// cout << buttons[8]("123") << endl;
	// all the buttons work

	// cout << "Button Count: " << buttons.size() << endl;
	
	unordered_set<string> visited{};
	queue<string> todo{};

	// Make the map by starting at 0 and trying all the buttons on that
	auto [it, inserted] = visited.insert("0"); // assume we won't fail
	if(inserted) todo.push(*it);
	while(!todo.empty()){
		string s = todo.front();
		// cout << "Working on display number " << s << endl;
		todo.pop();
		for(Button b : buttons) {
			string res = b.apply(s);
			if(res.size() <= 4){
				auto [it, inserted] = visited.insert(res); // assume we won't fail
				if(inserted) {
					todo.push(res);
				}
			}
		}
	}
	
	int sum{};
	for(auto v : visited) {
		sum += stoi(v);
	}
	
	cout << sum << endl;
	return 0;
}
