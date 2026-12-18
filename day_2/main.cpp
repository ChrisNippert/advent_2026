#include <cstddef>
#include <cstdio>
#include <iostream>

#include <unordered_map>
#include <chrono>

using namespace std;


int main() {
	unordered_map<char, size_t> r =
	{
		{'r', 6},
		{'o', 1},
		{'y', 2},
		{'g', 3},
		{'b', 4},
		{'v', 5}
	};
	unordered_map<char, size_t> o =
	{
		{'r', 5},
		{'o', 6},
		{'y', 1},
		{'g', 2},
		{'b', 3},
		{'v', 4}
	};
	unordered_map<char, size_t> y =
	{
		{'r', 4},
		{'o', 5},
		{'y', 6},
		{'g', 1},
		{'b', 2},
		{'v', 3}
	};
	unordered_map<char, size_t> g =
	{
		{'r', 3},
		{'o', 4},
		{'y', 5},
		{'g', 6},
		{'b', 1},
		{'v', 2}
	};
	unordered_map<char, size_t> b =
	{
		{'r', 2},
		{'o', 3},
		{'y', 4},
		{'g', 5},
		{'b', 6},
		{'v', 1}
	};
	unordered_map<char, size_t> v =
	{
		{'r', 1},
		{'o', 2},
		{'y', 3},
		{'g', 4},
		{'b', 5},
		{'v', 6}
	};

	char ch = 0;
	char prev_char = 'r';
	size_t sum_of_moves = 0;
	while (!cin.get(ch).eof() && ch != '\n') {
		switch(prev_char) {
			case 'r':
				sum_of_moves += r[ch];
				break;
			case 'o':
				sum_of_moves += o[ch];
				break;
			case 'y':
				sum_of_moves += y[ch];
				break;
			case 'g':
				sum_of_moves += g[ch];
				break;
			case 'b':
				sum_of_moves += b[ch];
				break;
			case 'v':
				sum_of_moves += v[ch];
				break;
		}
	   prev_char = ch;

	}
	cout << sum_of_moves << endl;

	// file.close() is called automatically when `file` goes out of scope (RAII)
	return 0;
}
