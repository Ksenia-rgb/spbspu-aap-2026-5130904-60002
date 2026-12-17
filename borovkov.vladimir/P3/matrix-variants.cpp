#include "matrix-variants.hpp"
#include "matrix-utils.hpp"

namespace borovkov
{
  void stack(int matrix[max_rows][max_cols], int rows, int cols)
  {
    int rows_start = 0;
    int rows_end = rows - 1;
    int cols_start = 0;
    int cols_end = cols - 1;
    int increment = 1;
    while (rows_start <= rows_end && cols_start <= cols_end)
    {
      for (int i = cols_start; i <= cols_end; i++)
      {
        matrix[rows_end][i] += increment;
        increment++;
      }
      rows_end--;
      if (rows_start <= rows_end)
      {
        for (int i = rows_end; i >= rows_start; i--)
        {
          matrix[i][cols_end] += increment;
          increment++;
        }
        cols_end--;
      }
      if (cols_start <= cols_end)
      {
        for (int i = cols_end; i >= cols_start; i--)
        {
          matrix[rows_start][i] += increment;
          increment++;
        }
        rows_start++;
      }
      if (rows_start <= rows_end)
      {
        for (int i = rows_start; i <= rows_end; i++)
        {
          matrix[i][cols_start] += increment;
          increment++;
        }
        cols_start++;
      }
    }
  }

  void heap(int** matrix, int rows, int cols)
  {
    int rows_start = 0;
    int rows_end = rows - 1;
    int cols_start = 0;
    int cols_end = cols - 1;
    int increment = 1;
    while (rows_start <= rows_end && cols_start <= cols_end)
    {
      for (int i = cols_start; i <= cols_end; i++)
      {
        matrix[rows_end][i] += increment;
        increment++;
      }
      rows_end--;
      if (rows_start <= rows_end)
      {
        for (int i = rows_end; i >= rows_start; i--)
        {
          matrix[i][cols_end] += increment;
          increment++;
        }
        cols_end--;
      }
      if (cols_start <= cols_end)
      {
        for (int i = cols_end; i >= cols_start; i--)
        {
          matrix[rows_start][i] += increment;
          increment++;
        }
        rows_start++;
      }
      if (rows_start <= rows_end)
      {
        for (int i = rows_start; i <= rows_end; i++)
        {
          matrix[i][cols_start] += increment;
          increment++;
        }
        cols_start++;
      }
    }
  }
}
