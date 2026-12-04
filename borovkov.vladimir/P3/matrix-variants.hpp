#ifndef MATRIX_VARIANTS_HPP
#define MATRIX_VARIANTS_HPP

namespace borovkov
{
  const int max_rows = 100;
  const int max_cols = 100;

  void stack(int matrix[max_rows][max_cols], int rows, int cols);

  void heap(int** matrix, int rows, int cols);
}

#endif
