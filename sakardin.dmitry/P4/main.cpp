
#include <cstddef>
#include <iostream>
#include <new>

namespace sakardin
{
  bool isLatinLetter(char symbol)
  {
    return (symbol >= 'A' && symbol <= 'Z') || (symbol >= 'a' && symbol <= 'z');
  }

  void interleaveStrings(const char* first, const char* second, char* result)
  {
    std::size_t first_index = 0;
    std::size_t second_index = 0;
    std::size_t result_index = 0;

    while (first[first_index] != '\0' || second[second_index] != '\0')
    {
      if (first[first_index] != '\0')
      {
        result[result_index++] = first[first_index++];
      }

      if (second[second_index] != '\0')
      {
        result[result_index++] = second[second_index++];
      }
    }

    result[result_index] = '\0';
  }

  void removeLatinLetters(const char* source, char* result)
  {
    std::size_t result_index = 0;

    for (std::size_t i = 0; source[i] != '\0'; ++i)
    {
      if (!isLatinLetter(source[i]))
      {
        result[result_index++] = source[i];
      }
    }

    result[result_index] = '\0';
  }
}

int main()
{
  const std::size_t initial_capacity = 16;
  const std::size_t growth_factor = 2;
  const std::size_t max_size = static_cast<std::size_t>(-1);

  std::size_t capacity = initial_capacity;
  std::size_t input_length = 0;

  char* input = nullptr;
  char* interleaved_result = nullptr;
  char* filtered_result = nullptr;

  try
  {
    input = new char[capacity];

    char character = '\0';

    while (std::cin.get(character) && character != '\n')
    {
      if (input_length >= capacity - 1)
      {
        if (capacity > max_size / growth_factor)
        {
          std::cerr << "Error: input is too large\n";

          delete[] input;
          return 1;
        }

        const std::size_t new_capacity = capacity * growth_factor;
        char* new_input = new char[new_capacity];

        for (std::size_t i = 0; i < input_length; ++i)
        {
          new_input[i] = input[i];
        }

        delete[] input;
        input = new_input;
        capacity = new_capacity;
      }

      input[input_length++] = character;
    }

    if (input_length == 0)
    {
      std::cerr << "Error: no input\n";

      delete[] input;
      return 1;
    }

    input[input_length] = '\0';

    const char second[] = "def_";

    if (input_length > max_size - sizeof(second))
    {
      std::cerr << "Error: result is too large\n";

      delete[] input;
      return 1;
    }

    if (input_length == max_size)
    {
      std::cerr << "Error: result is too large\n";

      delete[] input;
      return 1;
    }

    interleaved_result = new char[input_length + sizeof(second)];
    filtered_result = new char[input_length + 1];

    sakardin::interleaveStrings(input, second, interleaved_result);
    sakardin::removeLatinLetters(input, filtered_result);

    std::cout << interleaved_result << '\n';
    std::cout << filtered_result << '\n';
  }
  catch (const std::bad_alloc& error)
  {
    std::cerr << "Memory allocation failed: " << error.what() << '\n';

    delete[] input;
    delete[] interleaved_result;
    delete[] filtered_result;

    return 1;
  }

  delete[] input;
  delete[] interleaved_result;
  delete[] filtered_result;

  return 0;
}
