#include "../common/utils.hpp"
#include "../common/chrono.hpp"
#include <cstddef>

using namespace std;

string getNextString(string input, size_t step){
	for(size_t i=0; i<step+1; i++)
		input += input[2*step-i];

	return input;
}

string getStringOfSize(string input, size_t size){
	size_t step = 0;
	while( input.size() < size )
		input = getNextString(input, step++);

	return input;
}

string getPassword(const string& input, size_t start_base1, size_t length){
	return getStringOfSize(input,start_base1+length).substr(start_base1-1, length);
}

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 8 !\n" << endl;

	// Test input
	// Seed: abcde
	// Password start: 60
	// Password length: 8
	cout << "Test : " << getPassword("abcde", 60, 8) << endl;

	// Puzzle input
	// Seed: qwdbpkgr
	// Password start: 1614
	// Password length: 16
	cout << "Puzzle : " << getPassword("qwdbpkgr", 1614, 16) << endl;

	cout << "Done in " << chrono.getTime() << "s" << endl;
}
