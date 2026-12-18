// Generates a test barcode of r/o/y/g/b/v letters and '?' wildcards.
//
// usage: gen LENGTH [-p PERIOD] [-s SEED] [-w WILD]
//   LENGTH     total characters (or give it with -n)
//   -p PERIOD  length of the hidden repeating pattern (default = LENGTH, i.e. no repetition)
//   -s SEED    rng seed (default = random)
//   -w WILD    fraction of positions that are '?', from 0 to 1 (default = 0.5)
//
// Each position is '?' with probability WILD, otherwise the pattern's letter.
// Output has no trailing newline.

#include <iostream>
#include <random>
#include <string>

using namespace std;

static void usage() {
	cerr << "usage: gen LENGTH [-p PERIOD] [-s SEED] [-w WILD]\n";
}

int main(int argc, char** argv) {
	size_t n = 0;
	bool have_n = false;
	size_t period = 0;
	bool have_period = false;
	unsigned seed = random_device{}();
	double wild_frac = 0.5;

	try {
		for (int i = 1; i < argc; i++) {
			string a = argv[i];
			if (a[0] != '-') { // bare number = length
				n = stoull(a);
				have_n = true;
				continue;
			}
			if (i + 1 >= argc) {
				cerr << "missing value for " << a << "\n";
				usage();
				return 1;
			}
			string val = argv[++i];
			if (a == "-n") { n = stoull(val); have_n = true; }
			else if (a == "-p") { period = stoull(val); have_period = true; }
			else if (a == "-s") seed = stoul(val);
			else if (a == "-w") wild_frac = stod(val);
			else {
				cerr << "unknown flag " << a << "\n";
				usage();
				return 1;
			}
		}
	} catch (const exception&) {
		cerr << "bad number in arguments\n";
		usage();
		return 1;
	}

	if (!have_n) {
		usage();
		return 1;
	}
	if (!have_period || period == 0) period = n > 0 ? n : 1;
	if (wild_frac < 0 || wild_frac > 1) {
		cerr << "-w must be between 0 and 1\n";
		return 1;
	}

	mt19937 rng(seed);
	const string letters = "roygbv";
	uniform_int_distribution<size_t> pick(0, letters.size() - 1);
	bernoulli_distribution wild(wild_frac); // chance each char is '?'

	string pattern;
	for (size_t i = 0; i < period; i++) pattern += letters[pick(rng)];

	string out;
	out.reserve(n);
	for (size_t i = 0; i < n; i++) {
		out += wild(rng) ? '?' : pattern[i % period];
	}

	cout << out; // no trailing newline
}
