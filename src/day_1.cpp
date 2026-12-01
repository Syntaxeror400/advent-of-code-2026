#include "utils.hpp"
#include <ostream>
#include <set>

using namespace std;

int main(){
	cout << "Advent Code - Day 1 !\n" << endl;

	vector<int> id_list = readIntList(getInputName(1));
	map<int, int> id_count {};
	set<int> top_list {};
	const int top_size = 3;
	int running_mult;

	cout << "Searching int array for the "<<top_size<<" most common entries" << endl;

	for(int  id : id_list ){
		// Updating inventory
		if( id_count.count(id) > 0 )
			id_count[id] ++;
		else
			id_count[id] = 1;

		// Parsing for top N
		if( top_list.size() < top_size)
			top_list.insert(id);		// Only inserts if not already in set
		else if( top_list.count(id) == 0 )
			for( int top_id : top_list)
				if( id_count[top_id] < id_count[id] ){
					top_list.erase(top_id);
					top_list.insert(id);
					break;
				}
	}

	for( int top : top_list )
		cout << top<<" : "<< id_count[top] << endl;

	running_mult = 1;
	for( int i : top_list )
		running_mult*=i;

	cout << "Multiplication of the top "<<top_size<<" entries in the inventory : "<<running_mult << endl;
}
