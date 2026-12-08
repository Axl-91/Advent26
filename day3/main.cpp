#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::ifstream open_input_file() {
  std::ifstream inputFile("input");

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

bool is_hash(const std::vector<std::string> &matrix, int row, int col) {
  return row >= 0 && row < static_cast<int>(matrix.size()) && col >= 0 &&
         col < static_cast<int>(matrix[row].size()) && matrix[row][col] == '#';
}

int amount_squares(const std::vector<std::string> &matrix, size_t topRow,
                   size_t leftCol, bool includeRotations) {
  const int rowCount = static_cast<int>(matrix.size());
  const int colCount = static_cast<int>(matrix[0].size());

  const int startRow = static_cast<int>(topRow);
  const int startCol = static_cast<int>(leftCol);

  int detections = 0;

  for (int otherRow = 0; otherRow < rowCount; otherRow++) {
    for (int otherCol = 0; otherCol < colCount; otherCol++) {
      if (matrix[otherRow][otherCol] != '#' ||
          (otherRow == startRow && otherCol == startCol)) {
        continue;
      }
      const int rowDiff = otherRow - startRow;
      const int colDiff = otherCol - startCol;

      if (!includeRotations && rowDiff != 0 && colDiff != 0) {
        continue;
      }

      for (int direction : {-1, 1}) {
        const int rotatedRow = direction * -colDiff;
        const int rotatedCol = direction * rowDiff;

        const int thirdRow = otherRow + rotatedRow;
        const int thirdCol = otherCol + rotatedCol;

        const int fourthRow = startRow + rotatedRow;
        const int fourthCol = startCol + rotatedCol;

        if (is_hash(matrix, thirdRow, thirdCol) &&
            is_hash(matrix, fourthRow, fourthCol)) {
          detections++;
        }
      }
    }
  }
  return detections;
}

int get_amount_squares(const std::vector<std::string> &matrix,
                       bool includeRotations) {
  if (matrix.empty() || matrix[0].empty()) {
    return 0;
  }

  const size_t rows = matrix.size();
  const size_t columns = matrix[0].size();

  int totalDetections = 0;

  for (size_t row = 0; row < rows; row++) {
    for (size_t col = 0; col < columns; col++) {
      if (matrix[row][col] == '#') {
        totalDetections += amount_squares(matrix, row, col, includeRotations);
      }
    }
  }
  return totalDetections / 8;
}

int main() {
  std::vector<std::string> matrix = get_input_matrix();

  int squares_quantity = get_amount_squares(matrix, false);
  printf("Part 1: We found %i squares\n", squares_quantity);

  int squares_quantity_with_rotations = get_amount_squares(matrix, true);
  printf("Part 2: We found %i squares\n", squares_quantity_with_rotations);

  return 0;
}
