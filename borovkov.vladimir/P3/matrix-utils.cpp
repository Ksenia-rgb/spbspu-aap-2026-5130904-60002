#include "matrix-utils.hpp"

namespace borovkov
{
  void deleteMatrix(int** matrix, int rows)
  {
    for (int i = 0; i < rows; i++)
    {
      delete[] matrix[i];
    }
    delete[] matrix;
  }

  int** createMatrix(int rows, int cols)
  {
    int** const matrix = new int*[rows]();
    try
    {
      for (int i = 0; i < rows; i++)
      {
        matrix[i] = new int[cols]();
      }
      return matrix;
    }
    catch (...)
    {
      deleteMatrix(matrix, rows);
      throw;
    }
  }
}
