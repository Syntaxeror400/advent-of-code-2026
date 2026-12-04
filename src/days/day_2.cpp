#include "../common/utils.hpp"
#include "../common/chrono.hpp"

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

void parseRobotProgram(const string& program){
	char current_state = 'r';
	int step, total_distance = 0;

	cout << "Computing total distance for program : " << program << endl;
	cout << "Using reference layout : "<< ref_sequence <<"\n"<< endl;

	for( char c : program ){
		step = countStepsToNext(current_state, c);

		if( step <= 0 )
			throw runtime_error("Invalid distance "+to_string(step));

		total_distance += step;
		current_state = c;
	}

	cout << "Total distance : "<< total_distance<<endl;
}

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 2 !\n" << endl;

	string original_program = readAllFile(getInputName(2))[0];
	parseRobotProgram(original_program);

	// Part 2
	string max_sequence, new_program = "";
	map<char, int> instruction_count {};

	max_sequence = ref_sequence[0];
	for(size_t i=ref_sequence.size()-1; i>0; i--)
		max_sequence += ref_sequence[i];
	cout << "Instruction order to maximize distance : "<<max_sequence<<endl;

	for(char c : ref_sequence)
		instruction_count[c] = 0;

	for(char c : original_program)
		instruction_count[c]++;

	for(char c : max_sequence)
		new_program.append(instruction_count[c], c);

	parseRobotProgram(new_program);
	cout << "Done in " << chrono.getTime() << " s" << endl;
}
