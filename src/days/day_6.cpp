#include "../common/utils.hpp"
#include "../common/chrono.hpp"

#include <cstddef>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct Position{
	int x, y;
	bool is_set=false;

	Position(int x=0, int y=0) : x(x), y(y) {}

	friend Position operator+(Position lhv, const Position& rhv){
		lhv += rhv;
		return lhv;
	}
	Position& operator+=(const Position& other){
		x+= other.x;
		y+= other.y;
		return *this;
	}
	friend Position operator-(Position lhv, const Position& rhv){
		lhv -= rhv;
		return lhv;
	}
	Position& operator-=(const Position& other){
		x-= other.x;
		y-= other.y;
		return *this;
	}

	friend bool operator<(const Position& lhv, const Position& rhv){
		if( lhv.x < rhv.x )
			return true;
		else if( lhv.x == rhv.x )
			return lhv.y < rhv.y;
		else
			return false;
	}
	friend bool operator==(const Position& lhv, const Position& rhv){
		return lhv.x == rhv.x && lhv.y == rhv.y;
	}
	friend bool operator!=(const Position& lhv, const Position& rhv){
		return ! ( lhv == rhv );
	}

	friend ostream& operator<<(ostream& os, const Position& p){
		return os << "{"<<p.x<<", "<<p.y<<"}";
	}
};

struct Symmetries{
	enum Type{
		none,
		m_x,
		m_y,
		m_x_m_y,
		flip,
		flip_m_x,
		flip_m_y,
		flip_m_x_m_y,
	};

	static const vector<Type> all_types;

	static Position apply(Symmetries::Type type, Position p){
		switch (type) {
			case none:
				return p;
			case m_x:
				return {-p.x, p.y};
			case m_y:
				return {p.x, -p.y};
			case m_x_m_y:
				return {-p.x, -p.y};
			case flip:
				return {p.y, p.x};
			case flip_m_x:
				return {-p.y, p.x};
			case flip_m_y:
				return {p.y, -p.x};
			case flip_m_x_m_y:
				return {-p.y, -p.x};
			default:
				throw logic_error("Missing case in Symmetries switch");
		}
	}
};
const vector<Symmetries::Type> Symmetries::all_types = {m_x, m_y, m_x_m_y, flip, flip_m_x, flip_m_y, flip_m_x_m_y};

class WireGrid{
	const vector<Position> delta_cycle { {0,1}, {1,0}, {0,-1}, {-1,0} };

	map<int, set<int>> nodes {};
	map<int, Position> positions {};

public:
	short verbose_level;

	WireGrid(short verbose=0) : verbose_level(verbose) {}

	inline size_t size() const {
		return nodes.size();
	}
	inline map<int, set<int>>::const_iterator begin() const{
		return nodes.cbegin();
	}
	inline map<int, set<int>>::const_iterator end() const{
		return nodes.cend();
	}

	set<int> getAllNodes() const {
		set<int> ret {};
		for( const auto& n : nodes)
			ret.insert(n.first);
		return ret;
	}
	const set<int>& getConnected(int node) const {
		return nodes.at(node);
	}

	void calcPositions(int center_node){
		map<Position, int> placed_nodes {};
		set<int> next {};

		positions[center_node].is_set = true;
		placed_nodes[{0,0}] = center_node;
		next.insert(center_node);

		// Wierd loop to place first 4 nodes, clockwise
		vector<int> to_place {nodes[center_node].begin(), nodes[center_node].end()};
		int placed = 0, ref = -1;
		while( to_place.size() > 0 ) {
			if(placed > 0){
				bool isOK = false;
				// Checking if the reference and the next node have a common neighbour
				for( int j : nodes[ref] )
					for( int k : nodes[to_place.back()] )
						if( j != center_node && j==k )
							isOK = true;
				// At most 3 nodes left to place, and only one does not share a neighbour
				if( ! isOK )
					swap(to_place[0], to_place.back());
			}

			ref = to_place.back();
			positions[ref] = delta_cycle[placed];
			placed_nodes[positions[ref]] = ref;
			positions[ref].is_set = true;
			next.insert(ref);
			placed++;

			to_place.pop_back();
		}

		while(next.size() > 0){
			set<int> queue {}, to_remove {};

			for(int n : next){												// n is the placed node that is trying to place its connections
				// cout <<"\nLoop : "<< n << endl;
				// printArray(nodes[n], -1, " ");
				// cout << endl;
				vector<Position> available {};

				for( const Position& delta : delta_cycle)
					if( placed_nodes.count( positions[n] + delta ) == 0 )
						available.push_back(positions[n] + delta);

				for( Position target : available ){
					vector<int> existing_neighbours;

					for( const Position delta : delta_cycle )
						if( placed_nodes.count( target + delta ) > 0 )
							existing_neighbours.push_back(placed_nodes[target + delta]);

					if( existing_neighbours.size() < 2 && available.size() > 1 )
						continue;		// Skipping targets that do not have enough information

					for( int i : nodes[n] )									// i is a node connecto to n that is not placed yet
						if( ! positions[i].is_set ){
							bool isOK = true;
							for( int j : existing_neighbours )
								if( nodes[i].count(j) == 0 ){
									isOK = false;
									continue;		// Found incompatibility, testing next node
								}

							if( ! isOK ){
								break;
							}

							positions[i] = target;
							placed_nodes[target] = i;
							positions[i].is_set = true;

							queue.insert(i);
							// cout <<"\t"<< i << " queued" << endl;
							break;
						}
				}
				bool is_done = true;
				for( int i : nodes[n] )
					if( ! positions[i].is_set )
						is_done = false;
				if(is_done)
					to_remove.insert(n);		// Removing from next if all points are set
			}
			for(int n : to_remove){
				// cout <<"\t"<< n << " done" << endl;
				next.erase(n);
			}
			next.insert(queue.begin(), queue.end());
		}
	}

	Position correctPositions(pair<int, Position> A, pair<int, Position> B, pair<int, Position> C, int verif_point){
		if(
			! positions[A.first].is_set ||
			! positions[B.first].is_set ||
			! positions[C.first].is_set ||
			! positions[verif_point].is_set
		)
			throw runtime_error("Cannot correct positions if grid was not untangled");

		// Matching A with its position
		Position offset = A.second - positions[A.first];
		if( offset != Position{0,0} )
			for( auto& pos : positions )
				pos.second += offset;

		// Matching B and C
		offset = positions[A.first];
		if( B.second != positions[B.first] || C.second != positions[C.first] ){
			Position ref_AB = B.second - A.second, curr_AB = positions[B.first] - positions[A.first],
					ref_AC = C.second - A.second, curr_AC = positions[C.first] - positions[A.first];

			Symmetries::Type sym = Symmetries::none;
			for(Symmetries::Type s : Symmetries::all_types)
				if( ref_AB == Symmetries::apply(s, curr_AB) && ref_AC == Symmetries::apply(s, curr_AC) ){
					sym = s;
					break;
				}

			for( auto& pos : positions ){
				pos.second -= offset;
				pos.second = Symmetries::apply(sym, pos.second);
				pos.second += offset;
			}
		}

		return positions[verif_point];
	}

	void addNode(const string& intput){
		auto data = parseString(intput);
		addNode(data.first, data.second);
	}
	void addNode(int node, const vector<int>& connected_to){
		for(int i : connected_to)
			connect(node, i);
	}
	static pair<int, vector<int>> parseString(const string& input) {
		size_t first_sep = input.find("-"), sec_sep;
		vector<int> connections {};
		int node;

		if( first_sep == input.npos )
			throw runtime_error("Could not find '-' in input : "+input);
		node = stoi( input.substr(0,first_sep) );

		do{
			sec_sep = input.find(",", first_sep+1);

			if( sec_sep != input.npos )
				connections.push_back(stoi(input.substr(first_sep+1, sec_sep-first_sep-1)));
			else
				connections.push_back(stoi(input.substr(first_sep+1, input.size()-first_sep-1)));

			first_sep = sec_sep;
		}while(sec_sep != input.npos);

		return {node, connections};
	}

	map<int, vector<int>> countConnections() const{
		map<int, vector<int>> ret {};

		for( const auto& n : nodes){
			size_t size = n.second.size();

			if( ret.count(size) > 0 )
				ret[size].push_back(n.first);
			else
				ret[size] = {n.first};
		}

		return ret;
	}

	friend ostream& operator<<(ostream& os, const WireGrid& g){
		os << "Grid of "<<g.nodes.size()<<" nodes"<<endl;
		if( g.verbose_level > 0 ){
			auto connect_count = g.countConnections();

			cout << "Node list : "<< endl;
			for(auto& data : connect_count){
				cout << "With "<<data.first<<" connection(s) : ";
				for(auto& val : data.second)
					cout << val << " ";
				cout << endl;
			}
			cout << endl;

			if( g.verbose_level >  1 )
				for( const auto& n : g.nodes){
					os << n.first;
					if( g.positions.at(n.first).is_set )
						os << " "<<g.positions.at(n.first);
					os << " ("<< n.second.size()<<")";
					if(g.verbose_level > 2){
						cout << " : ";
						printArray(n.second, -1, " ");
					}
					os << endl;
				}
		}
		return os;
	}
private:
	void connect(int A, int B){
		if( nodes.count(A) == 0 ){
			nodes[A] = {B};
			positions[A] = {0,0};
		}else
			nodes[A].insert(B);

		if( nodes.count(B) == 0 ){
			nodes[B] = {A};
			positions[B] = {0,0};
		}else
			nodes[B].insert(A);
	}
};

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 6 !\n" << endl;

	// vector<string> connections = {"7-8", "6-9,8", "1-4,6", "5-7,6,2", "9-2,4", "3-1", "8-3"};
	vector<string> connections = readAllFile(getInputName(6));

	WireGrid grid {0};
	for(auto& s : connections)
		grid.addNode(s);
	cout << grid << endl;

	map<int, vector<int>> sorted_nodes = grid.countConnections();
	set<int>	left {sorted_nodes[4].begin(), sorted_nodes[4].end()},
				to_visit {};

	// Starting by the nodes that cannot be center
	for( int n : sorted_nodes[2] )
		to_visit.insert(n);
	for( int n : sorted_nodes[3] )
		to_visit.insert(n);

	while( left.size() > 1 ){
		set<int> new_nodes {};

		for( int n : to_visit ){
			for( int i : grid.getConnected(n) )
				if( left.count(i) > 0 )
					new_nodes.insert(i);

			left.erase(n);
		}
		to_visit.insert(new_nodes.begin(), new_nodes.end());
	}
	cout << "Center node : "<< *left.begin() <<endl;

	// Part 2
	chrono.reset();
	cout << "Untangeling grid" << endl;
	grid.calcPositions(*left.begin());

	// cout << "Correcting orientation, verification node at : "<< flush <<
	// 	grid.correctPositions({1, {11,20}}, {2, {10,22}}, {3, {12,20}}, 7)
	// << endl;
	cout << "Correcting orientation, verification node at : "<<
		grid.correctPositions({1, {47,30}}, {2, {29,59}}, {3, {56,35}}, 2026)
	<< endl;

	cout << "Done in " << chrono.getTime() << "s" << endl;
}
