#include "../common/utils.hpp"
#include "../common/chrono.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

class Instruction{
public:
	enum Operations{
		none,
		relative,
		average
	};

private:
	string name;

	bool is_resolved;
	Position position;

	vector<string> depends_on {};
	Operations operation = none;

public:
	static string parseName(const string& input){
		return splitString(input, " ")[0];
	}

	Instruction(){
		name = "NONE";
		is_resolved = false;
	}

	Instruction(const string& input){
		vector<string> words = splitString(input, " ");
		name = words[0];

		if( words[1] != "is")
			throw runtime_error("Expected 'is' as second word but got : "+words[1]);

		if( words[2] == "at"){														// Giving position directly
			is_resolved = true;
			setPosition(words[3]);

		}else if( words[2] == "between"){											// Node is between two other
			is_resolved = false;
			operation = average;
			depends_on.push_back(words[3]);
			// word[4] = "and"
			depends_on.push_back(words[5]);

		}else if( words[3] == "from" ){												// Relative position
			is_resolved = false;
			operation = relative;
			depends_on.push_back(words[4]);
			setPosition(words[2]);	// Using position as delta

		}else
			throw runtime_error("Could not parse instruction : "+input);
	}

	bool isResolved() const {
		return is_resolved;
	}
	const string& getName() const {
		return name;
	}
	const Position& getPosition() const {
		return position;
	}
	const vector<string>& getDepedencies() const {
		return depends_on;
	}

	void resolve(const vector<Instruction>& depedencies){
		if( is_resolved )
			return;

		if(depedencies.size() < depends_on.size())
			throw runtime_error("Cannot resolve depedencies, too few Instructions given");

		for( size_t i=0; i<depends_on.size(); i++ ){
			if( depedencies[i].name != depends_on[i] )
				throw runtime_error("Depedency "+depedencies[i].name+" does not match required "+depends_on[i]+" on index "+to_string(i));
			if( ! depedencies[i].is_resolved )
				throw runtime_error("Depedency "+depedencies[i].name+" is not resolved");
		}

		switch(operation){
			case relative:
				position += depedencies[0].position;
				is_resolved = true;
				return;

			case average:
				position = depedencies[0].position + depedencies[1].position;
				position /= 2;	// Int division, rounds down
				is_resolved = true;
				return;

			default:
			case none:
				throw logic_error("Instruction with no operation is trying to resolve itself");
		}
	}

private :
	void setPosition(const string& text){
		vector<string> coordinates = splitString(text, ",");
		position = {stoi(coordinates[0]), stoi(coordinates[1])};
	}
};

void resolveAllNeeded(map<string, Instruction>& program, string target){
	if( program[target].isResolved() )
		return;

	vector<Instruction> required {};
	for( string deps : program[target].getDepedencies() ){
		if( ! program[deps].isResolved() )
			resolveAllNeeded(program, deps);
		required.push_back(program[deps]);
	}

	program[target].resolve(required);
}

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 7 !\n" << endl;

	// Part 1
	vector<string> test_input = {
		"A is at 10606,13707",
		"B is +17,-161 from A",
		"C is -91,+60 from D",
		"E is at 10379,13888",
		"G is +0,-0 from H",
		"SHOVEL is between F and C",
		"F is at 9960,13817",
		"D is between E and B"
	};
	vector<string> full_input = readAllFile(getInputName(7));

	// const vector<string>& to_process = test_input;
	const vector<string>& to_process = full_input;

	cout << "Compiling program" << endl;

	map<string, Instruction> program {};
	for( const string& line : to_process )
		program[Instruction::parseName(line)] = Instruction(line);

	cout << "Computing SHOVEL coordinates : ";
	resolveAllNeeded(program, "SHOVEL");
	cout << program["SHOVEL"].getPosition() << endl;

	cout << "Done in " << chrono.getTime() << "s" << endl;
}
