#include <cstddef>
#include <cstdio>
#include <iostream>
#include <vector>

using namespace std;

int main() {
	vector<size_t> vals{0,0,0,0,0,0};

	char ch{};
	while (!cin.get(ch).eof() && ch != '\n') {
		switch(ch) {
			case 'r':
				vals[0]++;
				break;
			case 'o':
				vals[1]++;
				break;
			case 'y':
				vals[2]++;
				break;
			case 'g':
				vals[3]++;
				break;
			case 'b':
				vals[4]++;
				break;
			case 'v':
				vals[5]++;
				break;
		}
	}

	// println("{}", vals);

	// int sum{};
	// int next_dist = 6;
	// for (int i = 0; i < vals.size(); i++){
	// 	for (int j = 0; j < vals[i]; j++){
	// 		sum += next_dist;
	// 		next_dist = 6;
	// 	}
	// 	next_dist -= 1;
	// }

	
	int sum{};
	int next_dist = 6;
	for (int i = 0; i < vals.size(); i++){
		if(vals[i] > 1) {
			sum += (vals[i]-1) * 6;
		} 
		if (vals[i] >= 1) {
			sum += next_dist;
			next_dist = 6;
		}
		next_dist -= 1;
	}
	cout << sum << endl;

	// file.close() is called automatically when `file` goes out of scope (RAII)
	return 0;
}
