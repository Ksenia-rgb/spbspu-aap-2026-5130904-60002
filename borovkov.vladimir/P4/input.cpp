#include "input.hpp"

namespace borovkov
{
  String* getLine(std::istream& in, int count, bool (*is_delimiter)(char))
  {
    String* const line = new String[count];
    try
    {
      int current_count = 0;
      int k = 0;
      char element = 0;
      while (in >> std::noskipws >> element)
      {
        if (is_delimiter(element))
        {
          if (k > 0)
          {
            current_count++;
          }
          k = 0;
          if (current_count >= count)
          {
            break;
          }
        }
        else
        {
          line[current_count].append(element, k++);
        }
      }
    }
    catch (...)
    {
      delete[] line;
      throw;
    }
    return line;
  }

  bool isspace(char element)
  {
    if (element == ' ' || element == '\n' || element == '\t')
    {
      return true;
    }
    return false;
  }
}
