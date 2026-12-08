#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stddef.h>

int isLatinLetter(char symbol)
{
  unsigned char value = static_cast<unsigned char>(symbol);

  return std::isalpha(value) != 0 &&
    ((value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z'));
}

void interleaveStrings(const char* first, const char* second, char* result)
{
  size_t firstLength = std::strlen(first);
  size_t secondLength = std::strlen(second);
  size_t resultLength = 0;

  for (size_t i = 0; i < firstLength || i < secondLength; ++i)
  {
    if (i < firstLength)
    {
      result[resultLength++] = first[i];
    }

    if (i < secondLength)
    {
      result[resultLength++] = second[i];
    }
  }

  result[resultLength] = '\0';
}

void removeLatinLetters(const char* source, char* result)
{
  size_t resultLength = 0;

  for (size_t i = 0; source[i] != '\0'; ++i)
  {
    if (!isLatinLetter(source[i]))
    {
      result[resultLength++] = source[i];
    }
  }

  result[resultLength] = '\0';
}

int main()
{
  size_t capacity = 16;
  size_t inputLength = 0;
  size_t maxSize = static_cast<size_t>(-1);

  char* input = static_cast<char*>(std::malloc(capacity));

  if (input == nullptr)
  {
    std::fprintf(stderr, "Memory allocation failed\n");
    return 1;
  }

  int character = 0;

  while ((character = std::getchar()) != EOF && character != '\n')
  {
    if (inputLength == capacity - 1)
    {
      if (capacity > maxSize / 2)
      {
        std::free(input);
        std::fprintf(stderr, "Input is too large\n");
        return 1;
      }

      size_t newCapacity = capacity * 2;
      char* newInput = static_cast<char*>(std::realloc(input, newCapacity));

      if (newInput == nullptr)
      {
        std::free(input);
        std::fprintf(stderr, "Memory allocation failed\n");
        return 1;
      }

      input = newInput;
      capacity = newCapacity;
    }

    input[inputLength++] = static_cast<char>(character);
  }

  input[inputLength] = '\0';

  const char second[] = "def_";
  size_t secondLength = std::strlen(second);

  if (inputLength > maxSize - secondLength - 1)
  {
    std::free(input);
    std::fprintf(stderr, "Result is too large\n");
    return 1;
  }

  char* result12 = static_cast<char*>(std::malloc(inputLength + secondLength + 1));
  char* result3 = static_cast<char*>(std::malloc(inputLength + 1));

  if (result12 == nullptr || result3 == nullptr)
  {
    std::free(input);
    std::free(result12);
    std::free(result3);
    std::fprintf(stderr, "Memory allocation failed\n");
    return 1;
  }

  interleaveStrings(input, second, result12);
  removeLatinLetters(input, result3);

  std::puts(result12);
  std::puts(result3);

  std::free(input);
  std::free(result12);
  std::free(result3);

  return 0;
}
