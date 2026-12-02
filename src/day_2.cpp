#include "utils.hpp"

#include <cstddef>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

static const string ref_sequence = "roygbv";

int countStepsToNext(char current, char target){
	if( current == target )
		return ref_sequence.size();		// Going all the way around

	size_t 	curr_pos = ref_sequence.find(current),
			target_pos = ref_sequence.find(target);

	if( curr_pos == ref_sequence.npos || target_pos == ref_sequence.npos )
		return -1;					// Either not in ref sequence

	if( target_pos > curr_pos )
		return target_pos - curr_pos;
	else
		return ref_sequence.size() + target_pos - curr_pos;
}

int main(){
	cout << "Advent Code - Day 2 !\n" << endl;

	string robot_program = readAllFile(getInputName(2))[0];
	char current_state = 'r';
	int step, total_distance = 0;

	cout << "Computing total distance for program : " << robot_program << endl;
	cout << "Using reference layout : "<< ref_sequence <<"\n"<< endl;

	for( char c : robot_program ){
		step = countStepsToNext(current_state, c);

		if( step <= 0 )
			throw runtime_error("Invalid distance "+to_string(step));

		total_distance += step;
		current_state = c;
	}

	cout << "Total distance : "<< total_distance<<endl;
}
