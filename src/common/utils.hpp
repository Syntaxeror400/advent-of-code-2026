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
