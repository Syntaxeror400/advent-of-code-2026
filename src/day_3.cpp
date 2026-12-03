#include "utils.hpp"
#include <vector>


using namespace std;

static const char tree_char = '#';

typedef pair<int,int> point;
typedef vector<vector<point>> point_list;

// Creates a vector containing each set of points making a valid square, packaged as a vector of pair
point_list getSquareList(int delta){
	point_list ret;
	vector<point> temp;
	int x,y;

	// Rotating the square, i==0 corresponds to grid aligned
	for( int i=0; i<delta; i++ ){
		x = y = 0;
		temp.clear();

		x += delta - i;
		y += i;
		temp.emplace_back(x,y);
		x -= i;
		y += delta - i;
		temp.emplace_back(x,y);
		x -= delta - i;
		y -= i;
		temp.emplace_back(x,y);

		ret.emplace_back(temp);	// Ensures copy
	}

	return ret;
}

void removeOOBSquares(point_list& squares, point start, point bounds){
	bool to_remove;
	point_list::const_iterator sq_it = squares.cbegin();

	do{
		to_remove = false;
		for( const auto& corners : *sq_it )
			if(	start.first + corners.first < 0 || start.second + corners.second < 0 ||
				start.first + corners.first >= bounds.first || start.second + corners.second >= bounds.second
			){
				to_remove = true;
				break;
			}

		// Update iterator to next value
		if( to_remove )
			sq_it = squares.erase(sq_it);
		else
			sq_it++;
	}while( sq_it < squares.cend() );
}

int main(){
	cout << "Advent Code - Day 3 !\n" << endl;

	vector<point> all_trees {};
	vector<vector<bool>> forest;
	point_list squares;
	int size_x, size_y, n_squares, max_square_size;
	bool found_square;

	cout << "Parsing input for trees" << endl;
	size_x = size_y = 0;
	for( const string line : readAllFile(getInputName(3)) ){
		if(size_x==0)
			size_x = line.size();

		for(int i=0; i<size_x; i++)
			if( line[i] == tree_char )
				all_trees.emplace_back(i, size_y);
		size_y++;
	}
	max_square_size = min(size_x, size_y);

	cout << "Forest of size {"<<size_x<<","<<size_y<<"} with "<<all_trees.size()<<" trees." << endl;

	// Creating an alternate data strucutre to have fast lookups
	forest = vector<vector<bool>>(size_x, vector<bool>(size_y, false));
	for( const point& t : all_trees )
		forest[t.first][t.second] = true;

	cout << "Parsing trees for squares" << endl;
	n_squares=0;
	for( const point& tree : all_trees ){
		for( int delta=1; delta < max_square_size; delta++ ){
			squares = getSquareList(delta);
			removeOOBSquares(squares, tree, {size_x,size_y});

			if( squares.size() == 0 )
				break;		// No orientation leads to valid squares for this delta or above

			for( const vector<point>& sq : squares ){
				found_square = true;
				for( const point& corners : sq )
					if( ! forest[tree.first + corners.first][tree.second+corners.second] ){
						found_square = false;
						break;
					}
				if(found_square)
					n_squares++;
			}
		}
	}

	cout << "Found "<<n_squares<< " squares."<< endl;
}
