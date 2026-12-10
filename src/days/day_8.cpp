#include "../common/chrono.hpp"

#include <cstddef>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <string>

using namespace std;

string getNextString(string input, long step){
	for(long i=0; i<step+1; i++)
		input += input[2*step-i];
	return input;
}

string getStringOfSize(string input, size_t size){
	long step = 0;
	while( input.size() < size )
		input = getNextString(input, step++);
	return input;
}

string getPassword(const string& input, size_t start_base1, long length){
	if(length < 0)
		throw domain_error("Cannot generate password of negative length");
	return getStringOfSize(input,start_base1+length).substr(start_base1-1, length);
}

long newCharsStartsAt(size_t base, long step){
	return base + step*(step-1)/2 + 1;
}
long newCharsEndssAt(size_t base, long step){
	return base + step*(step-1)/2 + step;
}

long calcPositionInSource(size_t base, size_t position_base_1, long step){
	// position_base_1 				: base + N(N-1)/2 + i
	// Oiginal position (base 1) 	: k = 2*N - i
	return 2*step - (position_base_1 - base - step*(step-1)/2);
}

string generateLargePassword(const string& input, size_t base1_start_with_offset, long length){
	if(length < 0)
		throw domain_error("Cannot generate large password of negative length");
	/*
		Maths is done base 1

		Size of string after N steps :
			base + Sum_i i = base + N(N+1)/2

		Characters used to generate the Nth step :
			[N to 2*N - 1]
				=> string indexes [N-1 to 2*N-2], ie : substr(N-1, N)

		Characters of the Nth step are placed :
			[base + N(N-1)/2 + 1 to base + N(N-1)/2 + N]
				=> getPassword :	start = base + N(N-1)/2 + 1
									length = N

		At the Nth step, a character at position k will be copied to :
			k = 2*N - i    i in [1, N]			// k corresponds to the position of the char in the string
			i = 2*N - k    k in [N, 2*N-1]		// i describes position at which the char arrives at the end of the string

			base + N(N-1)/2 + i
	*/

	// Recursion exit, password small enough to generate in one go
	if( base1_start_with_offset + length < 50 )
		return getPassword(input, base1_start_with_offset, length);

	size_t step_for_start=1, step_for_end;
	string password = "";

	while( newCharsStartsAt(input.size(), step_for_start) < base1_start_with_offset )
		step_for_start++;
	step_for_start--;	// overshot

	step_for_end = step_for_start;
	while( newCharsEndssAt(input.size(), step_for_end) < base1_start_with_offset+length )
		step_for_end++;

	string required_chars;
	for(long step=step_for_start; step <= step_for_end; step++){
		// Computing the needed range in the source material
		long 	source_end = calcPositionInSource(input.size(), base1_start_with_offset, step),
				source_start = calcPositionInSource(input.size(), base1_start_with_offset+length-1, step);

		if( source_start < step )
			source_start = step;
		if( source_end > 2*step-1 )
			source_end = 2*step-1;

		required_chars = generateLargePassword(input, source_start, source_end-source_start+1);

		for( size_t i=0; i<required_chars.size(); i++ )
			password += required_chars[ required_chars.size()-1 - i ];
	}

	return password;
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

	// Part 2
	chrono.reset();
	size_t offset = 100000000000000;	// 1e16

	cout << "Test (new algo) : " << generateLargePassword("abcde", 60, 8) << endl;
	cout << "Puzzle (new algo) : " << generateLargePassword("qwdbpkgr", 1614, 16) << endl;

	cout << "\nTest with offset : " << generateLargePassword("abcde", offset + 60, 8) << endl;
	cout << "Puzzle with offset : " << generateLargePassword("qwdbpkgr", offset + 1614, 16) << endl;

	cout << "Done in " << chrono.getTime() << "s" << endl;
}
