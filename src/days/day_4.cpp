#include "../common/utils.hpp"
#include "../common/chrono.hpp"

#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

using namespace std;

const static char wildcard = '?';

string getComponents(string source){
	string ret {};
	for( char c : source )
		if( c != wildcard && ret.find(c) == ret.npos )
			ret += c;
	return ret;
}

bool strictMatches(char a, char b){
	return a !=wildcard && (b == wildcard || b == a);
}


bool canGenerate(const string& gen, const string& target){
	size_t gen_i = 0;
	for(size_t i=0; i<target.size(); i++){
		if( gen_i >= gen.size() )
			gen_i = 0;

		if( ! strictMatches(gen[gen_i], target[i]) )
			return false;

		gen_i++;
	}
	return true;
}

int bruteForceCode(const string& code, bool print = false){
	string components, generator;
	vector<size_t> gen_idxs {};
	size_t curr_idx;
	bool needs_more = false;

	components = getComponents(code);

	// Special cases : no info & only one symbol
	if( components.size() < 2 )
		return 1;

	// Width first search of all possible generators
	do{
		if(needs_more){
			gen_idxs.push_back(0);
			generator += components[0];
			needs_more = false;

			if( print )
				cout << "\t" << generator.size() << endl;
		}

		for(curr_idx=0; curr_idx<gen_idxs.size(); curr_idx++){
			if( gen_idxs[curr_idx]+1 < components.size() ){
				gen_idxs[curr_idx]++;
				generator[curr_idx] = components[gen_idxs[curr_idx]];
				break;
			}else{
				gen_idxs[curr_idx] = 0;
				generator[curr_idx] = components[0];
			}
		}
		if( curr_idx == gen_idxs.size() ){
			needs_more = true;
			continue;	// For loop reached end, all char looped, need to add more chars
		}
		if( canGenerate(generator, code) )
			break;
	}while( generator.size() < code.size() );

	if( print ){
		cout << "Code : " << code << endl;
		cout << "\t" << generator << endl;
	}
	return generator.size();
}

int smartBreak(const string& code, bool print_code = false, bool print_details=false){
	map<char, vector<int>> positions, bases;
	string generator;
	bool failed = true;
	int length;

	string components = getComponents(code);

	// Special cases : no info & only one symbol
	if( components.size() < 2 )
		return 1;

	for( char c : components){
		positions[c] = {};
		bases[c] = {};
	}

	for(size_t i=0; i<code.size(); i++)
		if( code[i] != wildcard )
			positions[code[i]].push_back(i);

	if(print_details){
		cout << "Code breakdown" << endl;
		for( auto& e : positions ){
			cout << e.first << " : ";
			printArray(e.second, -1, ",");
			cout << endl;
		}
	}

	length = components.size();
	bases = positions;
	while(failed){
		failed = false;

		// Reducing all positions to where there would be if the generator were of the given length
		for( char c : components)
			for(size_t i=0; i<positions[c].size(); i++ )
				bases[c][i] = positions[c][i] % length;

		// Looing for conflicts
		for( char c_a : components ){
			if(failed)
				break;
			for( char c_b : components ){
				if(failed)
					break;
				if( c_a != c_b )
					for( int pos_a : bases[c_a] ){
						if(failed)
							break;
						for( int pos_b : bases[c_b] ){
							if(pos_a == pos_b){
								failed = true;
								break;
							}
						}
					}
			}
		}

		if(failed)
			length++;
	}

	if(print_details){
		cout << "Generator, length = "<<length<< endl;
		for( auto& e : bases ){
			cout << e.first << " : ";
			printArray(e.second, -1, ",");
			cout << endl;
		}
	}

	for(int i=0; i<length; i++)
		generator += "?";
	for(char c : components)
		for(int pos : bases[c])
			generator[pos] = c;

	if(print_code)
		cout << generator << endl;

	return length;
}

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 4 !\n" << endl;

	vector<string> code_fragments = readAllFile(getInputName(4));	// Part 1

	// Part 1
	cout << "Code fragments : brute force" << endl;
	int total_cost = 0;
	for(string code : code_fragments )
		total_cost += bruteForceCode(code);
	cout << "Total cost of generating all codes fragments : " << total_cost << endl;
	cout << "\t->Done in " << chrono.getTime() << " s" << endl;

	chrono.reset();
	cout << "Code fragments : smart break force" << endl;
	total_cost = 0;
	for(string code : code_fragments )
		total_cost += smartBreak(code);
	cout << "Total cost of generating all codes fragments : " << total_cost << endl;
	cout << "\t->Done in " << chrono.getTime() << " s" << endl;

	// Part 2
	chrono.reset();
	string full_code;
	for(string code : code_fragments )
		full_code+=code;

	// cout << "Cost of generating test code : " << smartBreak("rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r", true) << endl;
	// cout << "\t->Done in " << chrono.getTime() << " s" << endl;

	cout << "Cost of generating full code : " << smartBreak(full_code) << endl;
	cout << "\t->Done in " << chrono.getTime() << " s" << endl;
}
