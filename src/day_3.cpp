#include "utils.hpp"
#include <vector>


using namespace std;

static const char tree_char = '#';

int main(){
	cout << "Advent Code - Day 3 !\n" << endl;

	vector<pair<int,int>> trees {};
	vector<vector<bool>> forest;
	int size_x, size_y, n_squares, max_square_size;

	cout << "Parsing input for trees" << endl;
	size_x = size_y = 0;
	for( const string line : readAllFile(getInputName(3)) ){
		if(size_x==0)
			size_x = line.size();

		for(int i=0; i<size_x; i++)
			if( line[i] == tree_char )
				trees.emplace_back(i, size_y);
		size_y++;
	}
	max_square_size = min(size_x, size_y);

	// Creating an alternate data strucutre to have fast lookups
	forest = vector<vector<bool>>(size_x, vector<bool>(size_y, false));
	for( const pair<int,int>& t : trees )
		forest[t.first][t.second] = true;

	cout << "Parsing trees for squares" << endl;
	n_squares=0;
	for( const pair<int,int>& t : trees ){
		for( int delta=1; delta < max_square_size; delta++ ){
			if( t.first + delta >= size_x || t.second + delta >= size_y )
				break;						// OOB safeguard

			if( forest[t.first+delta][t.second] && forest[t.first][t.second+delta] && forest[t.first+delta][t.second+delta] )
				n_squares++;
		}
	}

	cout << "Found "<<n_squares<< " squares in a forest of size {"<<size_x<<","<<size_y<<"} of "<<trees.size()<<" trees." << endl;
}
