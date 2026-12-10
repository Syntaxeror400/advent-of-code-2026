#include "../common/utils.hpp"
#include "../common/chrono.hpp"

#include <bitset>
#include <cstddef>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;


class Connection{
public :
	// up down left right as a vector of {dx, dy} pairs
	static const Connection UP, DOWN, LEFT, RIGHT;
	static const vector<Connection> cardinals;
	static const map<Connection,Connection> opposites;
	static const map<Connection, pair<int,int>> as_directions;
private:
	bitset<4> bits;

public:
	Connection() = default;
	Connection(bool up, bool down, bool left, bool right) : Connection() {
		this->up(up);
		this->down(down);
		this->left(left);
		this->right(right);
	}

	void reset(){
		bits.reset();
	}

	bool up() const {
		return bits[0];
	}
	void up(bool f){
		bits[0] = f;
	}
	bool down() const {
		return bits[1];
	}
	void down(bool f){
		bits[1] = f;
	}
	bool left() const {
		return bits[2];
	}
	void left(bool f){
		bits[2] = f;
	}
	bool right() const {
		return bits[3];
	}
	void right(bool f){
		bits[3] = f;
	}

	size_t count() const {
		return bits.count();
	}

	// Bitwise not
	Connection operator~() const {
		Connection ret = *this;
		ret.bits = ~ret.bits;
		return ret;
	}
	// // Direction wise not
	// Connection operator!() const {
	// 	Connection ret;
	// 	if( up() != down() ){
	// 		ret.up(!up());
	// 		ret.down(!down());
	// 	}
	// 	if( left() != right() ){
	// 		ret.left(!left());
	// 		ret.right(!right());
	// 	}

	// 	return ret;
	// }

	Connection& operator|=(const Connection& other){
		bits |= other.bits;
		return *this;
	}
	friend Connection operator|(Connection lhv, const Connection& rhv){
		lhv |= rhv;
		return lhv;
	}
	Connection& operator&=(const Connection& other){
		bits &= other.bits;
		return *this;
	}
	friend Connection operator&(Connection lhv, const Connection& rhv){
		lhv &= rhv;
		return lhv;
	}

	bool operator==(const Connection& other) const {
		return bits == other.bits;
	}
	bool operator!=(const Connection& other) const {
		return !( *this == other );
	}

	friend bool operator<(const Connection& lhv, const Connection& rhv){
		if( lhv.count() < rhv.count() )
			return true;

		if( rhv.up() != lhv.up() )
			return rhv.up();
		if( rhv.down() != lhv.down() )
			return rhv.down();
		if( rhv.left() != lhv.left() )
			return rhv.left();
		if( rhv.right() != lhv.right() )
			return rhv.right();

		return false;
	}

	bool contains(const Connection& other) const {
		return (*this & other) == *this;
	}

	friend ostream& operator<<(ostream& os, const Connection& conn){
		if( conn.count() == 0 )
			return os << "none";

		if( conn.up() )
			os << "UP ";
		if( conn.down() )
			os << "DOWN ";
		if( conn.left() )
			os << "LEFT ";
		if( conn.right() )
			os << "RIGHT ";
		return os;
	}
};

const Connection 	Connection::UP(true, false, false, false),
					Connection::DOWN(false, true, false, false),
					Connection::LEFT(false, false, true, false),
					Connection::RIGHT(false, false, false, true);
const vector<Connection> Connection::cardinals {Connection::UP, Connection::DOWN, Connection::LEFT, Connection::RIGHT};
const map<Connection,Connection> Connection::opposites {	{Connection::UP, Connection::DOWN},
															{Connection::DOWN, Connection::UP},
															{Connection::LEFT, Connection::RIGHT},
															{Connection::RIGHT, Connection::LEFT},
														};

const map<Connection, pair<int,int>> Connection::as_directions {	{Connection::UP,{0,-1}},
																	{Connection::DOWN,{0,1}},
																	{Connection::LEFT,{-1,0}},
																	{Connection::RIGHT,{1,0}}
																};

struct Tile{
	enum Type{
		obstruction,
		scratched,

		horizontal,
		vertical,
		bot_to_right,
		bot_to_left,
		top_to_right,
		top_to_left,
	};

	static char typeToChar(Type t){
		switch (t) {
			case obstruction:
				return '#';
			case scratched:
				return '.';
			case horizontal:
				return '-';
			case vertical:
				return '|';
			case bot_to_right:
				return 'F';
			case bot_to_left:
				return '7';
			case top_to_right:
				return 'L';
			case top_to_left:
				return 'J';
			default:
				throw logic_error("Missing case in Tile::typeToChar");
		}
	}
	static Type charToType(char c){
		if( c == '#' )
			return obstruction;
		if( c == '.' )
			return scratched;

		if( c == '-' )
			return horizontal;
		if( c == '|' )
			return vertical;
		if( c == 'F' )
			return bot_to_right;
		if( c == '7' )
			return bot_to_left;
		if( c == 'L' )
			return top_to_right;
		if( c == 'J' )
			return top_to_left;

		string e_msg {c};
		throw runtime_error("Cannot convert char "+e_msg+" to Tile::Type");
	}

	Type type;

	Tile() = delete;

	Tile(Type t) : type(t) {}
	Tile(char c) : Tile(Tile::charToType(c)) {}

	void connect(Connection conn){
		if( conn.count() != 2 )
			throw runtime_error("A tile must be connected to exactly to other tiles");

		if( conn.up() && conn.down() )
			type = vertical;
		else if( conn.left() && conn.right() )
			type = horizontal;
		else if( conn.up() && conn.right() )
			type = top_to_right;
		else if( conn.up() && conn.left() )
			type = top_to_left;
		else if( conn.down() && conn.right() )
			type = bot_to_right;
		else if( conn.down() && conn.left() )
			type = bot_to_left;
	}

	int getCost() const {
		switch (type) {
			case obstruction:
			case scratched:
				return 0;
			case horizontal:
				return 3;
			case vertical:
				return 2;
			case bot_to_right:
				return 5;
			case bot_to_left:
				return 7;
			case top_to_right:
				return 11;
			case top_to_left:
				return 13;
			default:
				throw logic_error("Missing case in Tile::getCost");
		}
	}

	bool canConnectTo(Connection conn) const {
		if(conn.count() == 0)
			return false;

		switch (type) {
			case scratched:
				return true;

			case horizontal:
				return conn.contains(Connection::LEFT) || conn.contains(Connection::RIGHT);
			case vertical:
				return conn.contains(Connection::UP) || conn.contains(Connection::DOWN);

			case bot_to_right:
				return conn.contains(Connection::DOWN) || conn.contains(Connection::RIGHT);
			case bot_to_left:
				return conn.contains(Connection::DOWN) || conn.contains(Connection::LEFT);
			case top_to_right:
				return conn.contains(Connection::UP) || conn.contains(Connection::RIGHT);
			case top_to_left:
				return conn.contains(Connection::UP) || conn.contains(Connection::LEFT);

			default:
			case obstruction:
				return false;
		}
	}

	friend ostream& operator<<(ostream& os, const Tile& t){
		return os << typeToChar(t.type);
	}
};

class Board{
	vector<vector<Tile>> tiles;
	size_t size_x, size_y;

public:
	Board(const vector<string>& input){
		size_y = input.size();
		size_x = input[0].size();

		tiles = vector<vector<Tile>>(size_y, vector<Tile>());

		size_t x = 0, y = 0;
		for(const string& line : input){
			for( const char& c : line ){
				if( x++ == 0 )
					tiles[y].reserve(size_x);
				tiles[y].emplace_back(c);
			}
			x = 0;
			y++;
		}
	}

	void fillMissingTiles(){
		Connection free_slots;
		bool modified = false;

		do{
			modified = false;
			for( size_t y=0; y<size_y; y++ )		// y is lines
				for( size_t x=0; x<size_x; x++ )	// x is columns
					if( tiles[y][x].type == Tile::scratched ){
						free_slots = countFreeConnections(x, y, true);
						if( free_slots.count() == 2 ){
							tiles[y][x].connect(free_slots);
							modified = true;
							continue;
						}

						free_slots = countFreeConnections(x, y);
						if( free_slots.count() == 2 ){
							tiles[y][x].connect(free_slots);
							modified = true;
						}
					}
		}while(modified);
	}

	long getCost() const {
		long total_cost = 0;
		for( size_t y=0; y<size_y; y++ )		// y is lines
			for( size_t x=0; x<size_x; x++ ){	// x is columns
				int multiplier = 1 + 1000*x + y;
				total_cost += multiplier * tiles[y][x].getCost();
			}
		return total_cost;
	}

	friend ostream& operator<<(ostream& os, const Board& b){
		for( size_t y=0; y<b.size_y; y++ ){			// y is lines
			for( size_t x=0; x<b.size_x; x++ )		// x is columns
				os << b.tiles[y][x];
			os << endl;
		}
		return os;
	}

private:
	Connection countFreeConnections(int x, int y, bool ignore_scratched = false){
		Connection ret;

		for(Connection conn : Connection::cardinals){
			pair<int,int> delta = Connection::as_directions.at(conn);
			if(
				x + delta.first >= 0 && x + delta.first < size_x &&
				y + delta.second >= 0 && y + delta.second < size_y &&
				( ! ignore_scratched || tiles[y + delta.second][x + delta.first].type != Tile::scratched ) &&
				tiles[y + delta.second][x + delta.first].canConnectTo( Connection::opposites.at(conn) )
			)
				ret |= conn;
		}

		return ret;
	}
};

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 9 !\n" << endl;

	vector<string> full_input = readAllFile(getInputName(9)),
		tiny_test = {"F-7","|#|", "L-J"},
		small_test = {	"...#..",
						"......",
						"F...F.",
						"L..7..",
						"......",
						"...#.."},
		big_test = {"..........",
					".|.F..|...",
					"..|....-..",
					"...L.F-..J",
					"L...#...-.",
					".....-...|",
					"..7#L..|..",
					"|.........",
					"..||..-.-.",
					".........."};

	Board tiny_board (tiny_test);
	cout << "Import of tiny test :" << endl;
	cout << tiny_board;
	cout << "Tiny test partial print time : "<< tiny_board.getCost() << endl;

	Board small_board (small_test);
	cout << "\nImport of small test :" << endl;
	cout << small_board;
	cout << "Partial resolution of small test :" << endl;
	small_board.fillMissingTiles();
	cout << small_board;
	cout << "Small test partial print time : "<< small_board.getCost() << endl;

	Board big_board (big_test);
	cout << "\nImport of big test :" << endl;
	cout << big_board;
	cout << "Partial resolution of big test :" << endl;
	big_board.fillMissingTiles();
	cout << big_board;
	cout << "Big test partial print time : "<< big_board.getCost() << endl;

	Board full_board (full_input);
	cout << "\nImport of puzzle :" << endl;
	// cout << full_board;
	cout << "Partial resolution of puzzle :" << endl;
	full_board.fillMissingTiles();
	// cout << full_board;
	cout << "Puzzle partial print time : "<< full_board.getCost() << endl;

	cout << "Done in " << chrono.getTime() << "s" << endl;
}
