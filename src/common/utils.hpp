#pragma once

#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

// Retruns the standard path to the puzzle input
inline std::string getInputName(int day){
	return "inputs/day_"+std::to_string(day)+".txt";
}

// Reads an int list from a file (expected on one line)
std::vector<int> readIntList(const std::string &filename);

// Retruns each line of a file as an item in an array
std::vector<std::string> readAllFile(const std::string &filename);

std::vector<std::string> splitString(const std::string& input, const std::string& delim=" ");

/**
 * Template generic print for an array type that supports compact for syntax
 */
template <class X> inline void printArray(const X& array, int max_lines=-1, std::string end_char=" "){
	if( max_lines < 0 )
		for( auto elem : array)
			std::cout << elem << end_char;
	else
		for( auto elem : array){
			std::cout << elem << end_char;
			if( --max_lines <= 0 )
				break;
		}
	std::cout << std::flush;
}

template <class X, class Y> inline void printMap(const std::map<X, Y>& m, int max_lines=-1){
	if( max_lines < 0 )
		for( const std::pair<X, Y> pair : m)
			std::cout << pair.first << " : " << pair.second << std::endl;
	else
		for( const std::pair<X, Y> pair : m){
			std::cout << pair.first << " : " << pair.second << std::endl;
			if( --max_lines <= 0 )
				break;
		}
}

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

	Position& operator*=(int fact){
		x*= fact;
		y*= fact;
		return *this;
	}
	friend Position operator*(int fact, Position p){
		p *= fact;
		return p;
	}
	Position& operator/=(int fact){
		x/= fact;
		y/= fact;
		return *this;
	}
	friend Position operator/(Position p, int fact){
		p /= fact;
		return p;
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

	friend std::ostream& operator<<(std::ostream& os, const Position& p){
		return os << "{"<<p.x<<", "<<p.y<<"}";
	}
};
