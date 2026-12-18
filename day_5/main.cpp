#include <iostream>
#include <vector>
#include <functional>

#include <ranges>
#include <string>
#include <string_view>

#include <string>

#include <unordered_map>

using namespace std;

template<typename T>
vector<vector<T>> odometer(vector<T> v, size_t max_length){
	if(v.empty()) return {};
	vector<size_t> idx{0};
	vector<vector<T>> values{};
	
	while(idx.size() <= max_length){
		vector<T> cur;
		for(size_t i : idx) cur.push_back(v[i]);
		values.push_back(cur);

		int last = idx.size() - 1;
		while(last >= 0){
			if(++idx[last] < v.size()) break;  // no rollover
			idx[last] = 0;                     // rollover
			last--;
		}
		if(last < 0) idx.push_back(0);         // grow
	}
	return values;
}

template <typename T>
unordered_map<T, size_t> get_occurences(vector<T> v){
	unordered_map<T, size_t> map{};
	for(T k : v) {
		auto [it, inserted] = map.try_emplace(k, 0);
		it->second++;
	}
	return map;
}

struct Button{
	string label;
	function<string(string)> apply;
};

int main() {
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

	vector<int> vals{};
	for(auto func_vec : odometer<Button>(buttons, 3)) {
		string disp = "0";
		for (auto func : func_vec) {
			disp = func.apply(disp);
			// if(disp != "0") cout << disp << " ";
		}
		// cout << endl;
		// if(disp != "0") {
		// 	cout << disp << ": ";
		// 	for (auto func : func_vec) {
		// 		cout << func.label << " ";
		// 	}
		// 	cout << endl;
		// }
		vals.push_back(stoi(disp));
	}

	auto map = get_occurences(vals);
	
	int sum{};
	for(auto [k, v] : map) {
		sum += k;
	}
	
	cout << sum << endl;
	return 0;
}
