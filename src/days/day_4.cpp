#include "../common/utils.hpp"
#include "../common/chrono.hpp"

#include <cstddef>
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

bool matches(char a, char b){
	return a == wildcard|| b == wildcard || b == a;
}

bool allMatches(string a, string b){
	size_t min_length = min(a.size(), b.size());
	for(size_t i=0; i<min_length; i++)
		if( ! matches(a[i], b[i]) )
			return false;
	return true;
}

bool canGenerate(const string& gen, const string& target){
	string to_test = gen;
	while( to_test.size() < target.size() )
		to_test += gen;
	return allMatches(to_test, target);
}

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 4 !\n" << endl;

	string components, generator;
	vector<size_t> gen_idxs;
	size_t curr_idx;
	int total_cost = 0;
	bool needs_more;

	for(string code : readAllFile(getInputName(4)) ){
		components = getComponents(code);
		generator.clear();
		gen_idxs.clear();
		needs_more = false;

		// Special cases : no info & only one symbol
		if( components.size() < 2 ){
			total_cost += 1;
			continue;
		}

		// Width first search of all possible generators
		do{
			if(needs_more){
				// Nothing found, incrementing the size
				gen_idxs.push_back(0);
				generator += components[0];
				needs_more = false;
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

		total_cost += generator.size();
	}

	cout << "Total cost of generating all codes : " << total_cost << endl;

	cout << "Done in " << chrono.getTime() << " s" << endl;
}
