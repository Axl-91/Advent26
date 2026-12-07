#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::ifstream open_input_file() {
  std::ifstream inputFile("input_test");

  if (!inputFile) {
    throw std::runtime_error("Could not open the input file.");
  }
  return inputFile;
}

std::vector<std::string> get_input_matrix() {
  std::ifstream inputFile = open_input_file();
  std::vector<std::string> matrix;
  std::string line;

  while (getline(inputFile, line)) {
    if (!line.empty()) {
      matrix.push_back(line);
    }
  }

  if (matrix.empty()) {
    throw std::runtime_error("The input file contains no rows.");
  }

  const size_t rows = matrix.size();
  const size_t columns = matrix[0].size();

  for (const std::string &row : matrix) {
    if (row.size() != columns) {
      throw std::runtime_error("Error: all rows must have the same length.");
    }
  }
  return matrix;
}

int amount_squares(const std::vector<std::string> &matrix, size_t topRow,
                   size_t leftCol) {
  const size_t rowCount = matrix.size();
  const size_t colCount = matrix[0].size();

  int squareCount = 0;

  for (size_t topRightCol = leftCol + 1; topRightCol < colCount;
       topRightCol++) {
    if (matrix[topRow][topRightCol] == '#') {
      const size_t sideLength = topRightCol - leftCol;
      const size_t bottomRow = topRow + sideLength;

      if (bottomRow < rowCount && matrix[bottomRow][leftCol] == '#' &&
          matrix[bottomRow][topRightCol] == '#') {
        squareCount++;
      }
    }
  }
  return squareCount;
}

int get_amount_squares(const std::vector<std::string> &matrix) {
  if (matrix.empty()) {
    return 0;
  }
  const size_t rows = matrix.size();
  const size_t columns = matrix[0].size();

  int total_squares = 0;

  for (size_t i = 0; i < rows - 1; i++) {
    for (size_t j = 0; j < columns; j++) {
      if (matrix[i][j] == '#') {
        total_squares += amount_squares(matrix, i, j);
      }
    }
  }
  return total_squares;
}

int main() {
  std::vector<std::string> matrix = get_input_matrix();
  int squares_quantity = get_amount_squares(matrix);

  printf("Part 1: We found %i squares\n", squares_quantity);

  return 0;
}
