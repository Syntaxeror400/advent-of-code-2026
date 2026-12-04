#include "utils.hpp"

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
