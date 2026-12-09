#include "../common/utils.hpp"
#include "../common/chrono.hpp"
#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class Instruction{
public:
	enum Operations{
		none,
		relative,
		average,
		mirror
	};

private:
	string name;

	bool is_resolved;
	Position position;

	vector<string> depends_on {};
	Operations operation = none;

public:
	bool is_important = false;

	Instruction() = delete;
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
	bool dependsOn(const string& dep) const {
		for( auto& d : depends_on )
			if( dep == d)
				return true;
		return false;
	}
	Operations getOperation() const {
		return operation;
	}
	void updateDeps(const string& old_dep, const string& new_dep){
		for( string& s : depends_on )
			if( s == old_dep )
				s = new_dep;
	}
	void rename( const string& new_name ){
		if( is_resolved )
			throw runtime_error("Trying to rename a resolved node");
		name = new_name;
	}

	bool operator==(const Instruction& other) const {
		if( this == &other )
			return true;

		if( is_resolved ){
			if( ! other.is_resolved )
				return false;
			return position == other.position;
		}else{
			// Special cases for mirror or average, when they overlap
			if(
				(operation == average || operation == mirror)
				&& depends_on[0] == depends_on[1]
				&& depends_on[0] == other.name
			)
				return true;

			if( operation != other.operation )
				return false;

			if(depends_on.size() != other.depends_on.size() )
				return false;
			for( size_t i=0; i<depends_on.size(); i++ )
				if( depends_on[i] != other.depends_on[i] )
					return false;

			// Relative nodes need one extra check
			if( operation == relative )
				return position == other.position;

			return true;
		}
	}
	bool operator!=(const Instruction& other) const {
		return ! (*this == other);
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
				operation = none;
				return;

			case average:
				position = depedencies[0].position + depedencies[1].position;
				position /= 2;	// Int division, rounds down
				is_resolved = true;
				operation = none;
				return;

			case mirror:
				// A is mirror of B around C
				position = 2*depedencies[1].position - depedencies[0].position;
				is_resolved = true;
				operation = none;
				return;

			default:
			case none:
				throw logic_error("Instruction with no operation is trying to resolve itself");
		}
	}

	string redefine(bool miror_average_keep_first = true){
		if( is_resolved )
			throw runtime_error("Cannot redefine a resolved Instruction");

		string old_name = name;
		size_t to_swap = miror_average_keep_first ? 1:0;
		switch (operation) {
			case relative:
				name = depends_on[0];
				depends_on = {old_name};
				position *= -1;
				return name;

			case average:
				name = depends_on[to_swap];
				depends_on[to_swap] = old_name;
				operation = mirror;
				return name;

			case mirror:
				name = depends_on[to_swap];
				depends_on[to_swap] = old_name;
				operation = average;
				return name;

			default:
			case none:
				throw logic_error("Instruction with no operation is trying to redefine itself");
		}

		return name;
	}

	friend ostream& operator<<(ostream& os, const Instruction& i){
		os << i.name << " is ";
		if(i.is_resolved)
			os << "at " << i.position;
		else{
			switch (i.operation) {
				case relative:
				os << i.position << " from ";
				if( i.depends_on.size() == 0 )
					os << "NO DEPS SET";
				else
					os << i.depends_on[0];
				break;

				case average:
				os << "between ";
				if( i.depends_on.size() == 0 )
					os << "NO DEPS SET";
				else{
					os << i.depends_on[0] << " and "<< i.depends_on[1];
				}
				break;

				case mirror:
				os << "mirror of ";
				if( i.depends_on.size() == 0 )
					os << "NO DEPS SET";
				else{
					os << i.depends_on[0] << " around " << i.depends_on[1];
				}
				break;
				break;

				case none:
				os << "UNDEFINED";
				break;
			}
		}
		return os;
	}

private :
	void setPosition(const string& text){
		vector<string> coordinates = splitString(text, ",");
		position = {stoi(coordinates[0]), stoi(coordinates[1])};
	}
};

vector<string> resolveAllNeeded(map<string, Instruction>& program, string target){
	if( program.at(target).isResolved() )
		return {};

	vector<Instruction> required {};
	vector<string> missing {}, temp;
	for( string deps : program.at(target).getDepedencies() ){
		if( program.count(deps) == 0 )
			missing.push_back(deps);
		else{
			if( ! program.at(deps).isResolved() )
				temp = resolveAllNeeded(program, deps);

			if( temp.size() == 0 )
				required.push_back(program.at(deps));
			else
				for( auto& s : temp )
					missing.push_back(s);
		}
	}

	if( missing.size() > 0)
		return missing;

	program.at(target).resolve(required);
	return {};
}

void clearImportant(map<string, Instruction>& program, set<string> keep , set<string> default_keep = {"SHOVEL", "X"}){
	for(auto inst : program)
		if( keep.count(inst.first) == 0 && default_keep.count(inst.first) == 0 )
			inst.second.is_important = false;
}

void moveInstructionToProgram(map<string, Instruction>& program, vector<Instruction>& overflow, vector<Instruction>::iterator& it){
	program.insert({it->getName(), *it});
	program.at(it->getName()).is_important = true;
	clearImportant(program, {it->getName()});
	it = overflow.erase(it);
}

void consolidateProgram(map<string, Instruction>& program, vector<Instruction>& overflow, string dep){
	if( program.count(dep) > 0)
		throw runtime_error("Trying to redefine an existing node");

	if( overflow.size() > 0 ){
		// First step : Do we have a matching instruction in the overflow ?
		for( auto it = overflow.begin(); it != overflow.end(); it++)
			if( it->getName() == dep ){
				moveInstructionToProgram(program, overflow, it);
				return;
			}

		// Second step : Does a instruction in the overflow can be modified to define dep ?
		// Looking first for relative points
		for( auto it = overflow.begin(); it != overflow.end(); it++)
			if( it->dependsOn(dep) && it->getOperation() == Instruction::relative){
					it->redefine();
					moveInstructionToProgram(program, overflow, it);
					return;
				}

		// Then for averages
		for( auto it = overflow.begin(); it != overflow.end(); it++)
			if( it->dependsOn(dep) && it->getOperation() != Instruction::relative){
					it->redefine(it->getDepedencies()[0] != dep);
					moveInstructionToProgram(program, overflow, it);
					return;
				}
	}

	// Third step : Trying to change an existing instruction
	typedef map<string, Instruction>::iterator prog_it;
	prog_it it = program.begin();
	vector<prog_it> candidates {};
	while( it != program.end() ){
		if( !(it->second.isResolved() || it->second.is_important || ! it->second.dependsOn(dep)) )
			candidates.push_back(it);
		it++;
	}

	if( candidates.size() == 0 )
		throw runtime_error("Could not change program to define : "+dep);

	size_t to_use = 0;
	if( candidates.size() > 1 ){
		cout << "Multiple candidates : "<< endl;

		for( auto& it : candidates )
			cout <<"\t"<< it->second << endl;

		for(size_t i=0; i<candidates.size(); i++){
			if( candidates[i]->second.getOperation() == Instruction::relative ){
				to_use = i;
				break;
			}

			bool broke = false;
			for( const string& s : candidates[i]->second.getDepedencies() ){
				if( s != dep && program.count(s) > 0 && program.at(s).isResolved() ){
					to_use = i;
					broke = true;
					break;
				}
				if( broke )
					break;
			}
		}

		cout << "Selected : "<< endl;
		cout <<"\t"<<candidates[to_use]->second << endl;
	}

	Instruction new_line = candidates[to_use]->second;
	if( new_line.getOperation() == Instruction::relative)
		new_line.redefine();
	else
		new_line.redefine(new_line.getDepedencies()[0] != dep);
	new_line.is_important = true;

	program.erase(candidates[to_use]);
	program.insert( {new_line.getName(), new_line} );
}

void importFromOverflow(map<string, Instruction>& program, vector<Instruction>& overflow){
	// Making sure that all the direct definitions (A is at X,Y) are in the main program
	for( Instruction& inst : overflow )
		if( inst.isResolved() ){
			if( ! program.at(inst.getName()).isResolved() )
				std::swap( inst, program.at(inst.getName()) );
			else{
				cout << "Conflicting instructions, both definitions are resolved" << endl;
				cout << inst << endl;
				cout << program.at(inst.getName()) << endl;
				throw runtime_error("Conflicts must be resolved");
			}
		}
	// If a 'relative' Instruction refers to a node not defined in the program, we can inverse and add it
	vector<Instruction>::iterator vec_it = overflow.begin();
	while( vec_it != overflow.end() ){
		if(	vec_it->getOperation() == Instruction::relative && program.count(vec_it->getDepedencies()[0]) == 0 ){
			vec_it->redefine();
			program.insert({vec_it->getName(), *vec_it});
			vec_it = overflow.erase(vec_it);
		}else
			vec_it++;
	}
}

bool cleanupEqualities(map<string, Instruction>& program, vector<Instruction>& overflow){
	string name_A, name_B;
	bool needs_cleaning, overflow_deletion, did_someting = false;

	do{
		needs_cleaning = false;
		overflow_deletion = false;

		// Cleaning the program first
		for( const auto& A : program){
			for( const auto& B : program)
				if( A.first != B.first && A.second == B.second && ! A.second.is_important ){
					name_A = A.first;
					name_B = B.first;
					needs_cleaning = true;
					break;
				}
			if( needs_cleaning )
				break;
		}

		if( ! needs_cleaning ){
			for( const Instruction& A : overflow){
				for( const Instruction& B : overflow)
					if( A.getName() != B.getName() && A == B ){
						name_A = A.getName();
						name_B = B.getName();
						overflow_deletion = true;
						needs_cleaning = true;
						break;
					}
				if( needs_cleaning )
					break;
			}
		}

		if( needs_cleaning ){
			did_someting = true;

			cout << "Removing : " << name_A <<" and keeping "<<name_B << endl;
			cout << "Program :" << endl;
			cout <<"\t"<< program.at(name_A) << endl;
			cout <<"\t"<< program.at(name_B) << endl;
			cout << "Overflow :" << endl;
			for(string s : {name_A, name_B})
				for(const Instruction& inst : overflow)
					if( inst.getName() == s )
						cout <<"\t"<< inst << endl;

			if( !overflow_deletion )
				program.erase(name_A);
			else{
				if( program.count(name_A) > 0 && program.count(name_B) > 0 ){
					if( program.at(name_A).isResolved() || program.at(name_A).is_important ){
						if( program.at(name_B).isResolved() || program.at(name_B).is_important )
							throw runtime_error("Cannont decide which entry to remove");

						swap(name_A, name_B);
						cout << "Swapped A and B \n" << endl;
					}

					overflow.push_back(program.at(name_A));
					program.erase(name_A);
				}else{
					throw logic_error("Missing case");
				}
			}

			// Updating deps of program
			for( auto& inst : program )
				inst.second.updateDeps(name_A, name_B);

			// Updating names and deps of overflow
			for( Instruction& inst : overflow){
				if( inst.getName() == name_A )
					inst.rename(name_B);
				inst.updateDeps(name_A, name_B);
			}

			// Cleaning up overflow true duplicates (same name and same definition)
			vector<Instruction>::iterator it_a = overflow.begin(), it_b;
			while( it_a != overflow.end() ){
				for( it_b = overflow.begin(); it_b != overflow.end(); it_b++)
					if( it_a != it_b && it_b->getName() == it_a->getName() && *it_b == *it_a ){
						it_a = overflow.erase(it_a);
						break;
					}
				if( it_b == overflow.end() )
					it_a++;
			}
		}

	}while(needs_cleaning);

	return did_someting;
}

void printDeps(map<string, Instruction>& program, const string& target){
	if(program.count(target) == 0){
		cout << target << " = unknown" << endl;
		return;
	}

	cout << program.at(target) << endl;

	if( program.at(target).isResolved() )
		return;

	for( const string& dep : program.at(target).getDepedencies() )
		printDeps(program, dep);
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
	vector<Instruction> overflow {};
	for( const string& line : to_process ){
		Instruction to_add = Instruction(line);

		if( ! program.insert({to_add.getName(),to_add}).second )
			overflow.push_back(to_add);
	}

	cout << "\nComputing SHOVEL coordinates : " << flush;
	resolveAllNeeded(program, "SHOVEL");
	cout << program.at("SHOVEL").getPosition() << endl;
	cout << "Done in " << chrono.getTime() << "s" << endl;

	// Part 2
	chrono.reset();
	cout << "\nConsolidating program"<< endl;
	cout << "Size before : "<<program.size()<<" + "<<overflow.size()<< endl;
	importFromOverflow(program, overflow);
	// Preventing redefinition of certain instructions
	program.at("SHOVEL").is_important = true;
	program.at("X").is_important = true;
	cleanupEqualities(program, overflow);
	importFromOverflow(program, overflow);
	cout << "Size after : "<<program.size()<<" + "<<overflow.size()<< endl;

	cout << "\nComputing X coordinates : " << endl;
	bool failed = true;
	vector<string> missing = {};
	int failed_updates;

	while( failed ){
		missing = resolveAllNeeded(program, "X");

		if( missing.size() > 0 ){
			failed_updates = 0;

			for(const string& dep : missing){
				try{
					consolidateProgram(program, overflow, dep);
					if( cleanupEqualities(program, overflow) )
						clearImportant(program, {});
				}catch(runtime_error& e){
					cout << e.what() << endl;
					failed_updates++;
				}
			}
			if( failed_updates == missing.size() ){
				failed = true;
				break;
			}
			continue;
		}

		failed = false;
	}

	if(failed){
		cout << "\nBest I can do :" << endl;
		printDeps(program, "X");

		// cout << "\n\nProgram : \n" << endl;
		// for( auto& inst : program )
		// 	cout << inst.second << endl;
		// cout << "\n\nOverflow : \n" << endl;
		// printArray(overflow, -1, "\n");

		return -1;
	}

	cout << program.at("X").getPosition() << endl;

	cout << "Done in " << chrono.getTime() << "s" << endl;
}
