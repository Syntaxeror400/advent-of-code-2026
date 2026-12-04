#include "../common/utils.hpp"
#include "../common/chrono.hpp"

#include <ostream>
#include <set>

using namespace std;

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 1 !\n" << endl;

	vector<int> id_list = readIntList(getInputName(1));
	map<int, int> id_count {};
	set<int> top_list {};
	const int N = 3;
	int running_mult;

	cout << "Searching int array for the "<<N<<" most common entries" << endl;

	for(int  id : id_list ){
		// Updating inventory
		if( id_count.count(id) > 0 )
			id_count[id] ++;
		else
			id_count[id] = 1;

		// Parsing for top N
		if( top_list.size() < N)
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
	cout << "Multiplication of the top "<<N<<" entries in the inventory : "<<running_mult << endl;

	// ===== Part 2 =====
	cout << "Searching int array for the "<<N<<" least common entries" << endl;

	top_list.clear();
	for(pair<int,int> inventory : id_count){
		if( top_list.size() < N)
			top_list.insert(inventory.first);		// Only inserts if not already in set
		else if( top_list.count(inventory.first) == 0 )
			for( int top_id : top_list)
				if( id_count[top_id] > inventory.second ){
					top_list.erase(top_id);
					top_list.insert(inventory.first);
					break;
				}
	}

	for( int top : top_list )
		cout << top<<" : "<< id_count[top] << endl;

	running_mult = 1;
	for( int i : top_list )
		running_mult*=i;
	cout << "Multiplication of the bottom "<<N<<" entries in the inventory : "<<running_mult << endl;
	cout << "Done in " << chrono.getTime() << " s" << endl;
}
