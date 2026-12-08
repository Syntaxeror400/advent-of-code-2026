#include "utils.hpp"

#include <cstddef>
#include <fstream>
#include <stdexcept>

std::vector<int> readIntList(const std::string &filename) {
	std::vector<int> ret{};
	std::ifstream file{filename};
	std::string line;

	if (!file.good() || !file.is_open())
		throw std::runtime_error("Could not read file " + filename);

	std::getline(file, line);
	while (file.good()) {
		ret.push_back(std::stoi(line));
		std::getline(file, line);
	}

	file.close();
	return ret;
}
std::vector<std::string> readAllFile(const std::string &filename) {
	std::vector<std::string> ret{};
	std::ifstream file{filename};
	std::string line;

	if (!file.good() || !file.is_open())
		throw std::runtime_error("Could not read file " + filename);

	std::getline(file, line);
	while (file.good()) {
		ret.push_back(line);
		std::getline(file, line);
	}

	file.close();
	return ret;
}

std::vector<std::string> splitString(const std::string& input, const std::string& delim){
	if( delim.size() == 0 )
		throw std::runtime_error("Cannot split a string with a delimiter of size 0");

	std::vector<std::string> ret {};
	std::string temp = "";

	size_t i=0;
	while( i <= input.size() - delim.size()){
		if( input.substr(i, delim.size()) == delim ){
			ret.push_back(temp);
			temp = "";
			i += delim.size();
		}else{
			temp += input[i];
			i++;
		}
	}
	if( i < input.size() )
		temp += input.substr(i, input.size()-i);
	if( temp.size() > 0)
		ret.push_back(temp);
	return ret;
}
