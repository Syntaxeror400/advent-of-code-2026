#include "../common/utils.hpp"
#include "../common/chrono.hpp"

#include <cstddef>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

class WireGrid{
	map<int, set<int>> nodes {};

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
					os << n.first << " ("<< n.second.size()<<")";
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
		if( nodes.count(A) == 0 )
			nodes[A] = {B};
		else
			nodes[A].insert(B);

		if( nodes.count(B) == 0 )
			nodes[B] = {A};
		else
			nodes[B].insert(A);
	}

	void remove(int A){
		for(int i : nodes[A])
			nodes[i].erase(A);
		nodes.erase(A);
	}
};

int main(){
	Chrono chrono;
	cout << "Advent Code - Day 6 !\n" << endl;

	vector<string> connections = {"7-8", "6-9,8", "1-4,6", "5-7,6,2", "9-2,4", "3-1", "8-3"};
	// vector<string> connections = readAllFile(getInputName(6));

	WireGrid grid {4};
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

	cout << "Done in " << chrono.getTime() << "s" << endl;
}
