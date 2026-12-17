#include "matrix-variants.hpp"
#include "matrix-utils.hpp"

#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>
#include <new>

const int max_rows = 100;
const int max_cols = 100;
const int count_argc = 4;
const int variant_stack = 1;
const int variant_heap = 2;
constexpr int invalid_terminal_elements = 1;
constexpr int invalid_elements_in_file = 2;

int main(int argc, char* argv[])
{
  if (argc < count_argc)
  {
    std::cerr << "Not enough arguments";
    return invalid_terminal_elements;
  }
  if (argc > count_argc)
  {
    std::cerr << "Too many arguments";
    return invalid_terminal_elements;
  }
  if (argc == count_argc)
  {
    const char* const name_input = argv[2];
    const char* const name_output = argv[3];
    int variant = 0;
    try
    {
      variant = std::stoi(argv[1]);
      if (variant != variant_stack && variant != variant_heap)
      {
        throw std::out_of_range("First parametr is out of range");
      }
    }
    catch (const std::invalid_argument&)
    {
      std::cerr << "First parameter is not a number";
      return invalid_terminal_elements;
    }
    catch (const std::out_of_range& e)
    {
      std::cerr << "First parametr is out of range";
      return invalid_terminal_elements;
    }
    if (variant == variant_stack)
    {
      std::ifstream file_input(name_input);
      if (!file_input.is_open())
      {
        std::cerr << "File can not open";
        return invalid_elements_in_file;
      }
      if (file_input.peek() == std::ifstream::traits_type::eof())
      {
        std::cerr << "File is empty";
        return invalid_elements_in_file;
      }
      int matrix[max_rows][max_cols];
      int rows = 0;
      int cols = 0;
      if (!(file_input >> rows) || !(file_input >> cols))
      {
        std::cerr << "Incorrect element in file";
        return invalid_elements_in_file;
      }
      if (rows < 0 || cols < 0)
      {
        std::cerr << "Incorrect element in file";
        return invalid_elements_in_file;
      }
      for (int i = 0; i < rows; i++)
      {
        for (int j = 0; j < cols; j++)
        {
          int x = 0;
          if (!(file_input >> x))
          {
            std::cerr << "Incorrect element in file";
            return invalid_elements_in_file;
          }
          matrix[i][j] = x;
        }
      }
      file_input.close();
      if (rows == 0 || cols == 0)
      {
        std::ofstream file_output(name_output);
        if (!file_output.is_open())
        {
          std::cerr << "File can not open";
          return invalid_elements_in_file;
        }
        file_output << rows << " " << cols;
        file_output.close();
        return 0;
      }
      borovkov::stack(matrix, rows, cols);
      std::ofstream file_output(name_output);
      if (!file_output.is_open())
      {
        std::cerr << "File can not open";
        return invalid_elements_in_file;
      }
      file_output << rows << " " << cols;
      for (int i = 0; i < rows; i++)
      {
        for (int j = 0; j < cols; j++)
        {
          file_output << " " << matrix[i][j];
        }
      }
      file_output.close();
    }
    if (variant == variant_heap)
    {
      std::ifstream file_input(name_input);
      if (!file_input.is_open())
      {
        std::cerr << "File can not open";
        return invalid_elements_in_file;
      }
      if (file_input.peek() == std::ifstream::traits_type::eof())
      {
        std::cerr << "File is empty";
        return invalid_elements_in_file;
      }
      int rows = 0;
      int cols = 0;
      if (!(file_input >> rows) || !(file_input >> cols))
      {
        std::cerr << "Incorrect element in file";
        return invalid_elements_in_file;
      }
      if (rows < 0 || cols < 0)
      {
        std::cerr << "Incorrect element in file";
        return invalid_elements_in_file;
      }
      int** matrix = nullptr;
      try
      {
        matrix = borovkov::createMatrix(rows, cols);
      }
      catch (const std::bad_alloc&)
      {
        std::cerr << "Matrix can not create";
        return invalid_elements_in_file;
      }
      for (int i = 0; i < rows; i++)
      {
        for (int j = 0; j < cols; j++)
        {
          int x = 0;
          if (!(file_input >> x))
          {
            std::cerr << "Incorrect element in file";
            borovkov::deleteMatrix(matrix, rows);
            return invalid_elements_in_file;
          }
          matrix[i][j] = x;
        }
      }
      file_input.close();
      if (rows == 0 || cols == 0)
      {
        std::ofstream file_output(name_output);
        if (!file_output.is_open())
        {
          std::cerr << "File can not open";
          borovkov::deleteMatrix(matrix, rows);
          return invalid_elements_in_file;
        }
        file_output << rows << " " << cols;
        file_output.close();
        borovkov::deleteMatrix(matrix, rows);
        return 0;
      }
      borovkov::heap(matrix, rows, cols);
      std::ofstream file_output(name_output);
      if (!file_output.is_open())
      {
        std::cerr << "File can not open";
        borovkov::deleteMatrix(matrix, rows);
        return invalid_elements_in_file;
      }
      file_output << rows << " " << cols;
      for (int i = 0; i < rows; i++)
      {
        for (int j = 0; j < cols; j++)
        {
          file_output << " " << matrix[i][j];
        }
      }
      borovkov::deleteMatrix(matrix, rows);
      file_output.close();
    }
  }
  return 0;
}
