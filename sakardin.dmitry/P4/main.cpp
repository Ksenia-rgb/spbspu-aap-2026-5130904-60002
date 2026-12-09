#include <cstddef>
#include <iostream>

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

int main()
{
  const std::size_t initial_capacity = 16;
  const std::size_t growth_factor = 2;
  std::size_t capacity = initial_capacity;
  std::size_t input_length = 0;
  char* input = new char[capacity];
  char character = '\0';

  while (std::cin.get(character) && character != '\n')
  {
    if (input_length + 1 >= capacity)
    {
      const std::size_t new_capacity = capacity * growth_factor;
      char* const new_input = new char[new_capacity];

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
  char* const interleaved_result = new char[input_length + sizeof(second)];
  char* const filtered_result = new char[input_length + 1];

  interleaveStrings(input, second, interleaved_result);
  removeLatinLetters(input, filtered_result);

  std::cout << interleaved_result << '\n';
  std::cout << filtered_result << '\n';

  delete[] input;
  delete[] interleaved_result;
  delete[] filtered_result;

  return 0;
}
