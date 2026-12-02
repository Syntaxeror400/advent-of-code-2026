#pragma once

#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

inline std::string getInputName(int day){
	return "inputs/day_"+std::to_string(day)+".txt";
}

inline std::vector<int> readIntList(const std::string& filename){
	std::vector<int> ret {};
	std::ifstream file {filename};
	std::string line;

	if( ! file.good() || !file.is_open() )
		throw std::runtime_error("Could not read file "+filename);

	std::getline(file, line);
	while (file.good()) {
		ret.push_back(std::stoi(line));
		std::getline(file, line);
	}

	file.close();
	return ret;
}

inline std::vector<std::string> readAllFile(const std::string& filename){
	std::vector<std::string> ret {};
	std::ifstream file {filename};
	std::string line;

	if( ! file.good() || !file.is_open() )
		throw std::runtime_error("Could not read file "+filename);

	std::getline(file, line);
	while (file.good()) {
		ret.push_back(line);
		std::getline(file, line);
	}

	file.close();
	return ret;
}

/**
 * Template generic print for an array type that supports compact for syntax
 */
template <class X> inline void printArray(const X& array, int max_lines=-1){
	if( max_lines < 0 )
		for( auto elem : array)
			std::cout << elem << std::endl;
	else
		for( auto elem : array){
			std::cout << elem << std::endl;
			if( --max_lines <= 0 )
				break;
		}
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
