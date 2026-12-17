#include "string.hpp"
#include "input.hpp"
#include "string-utils.hpp"

#include <cstring>

int main()
{
  try
  {
    const int count = 2;
    borovkov::String* const line = borovkov::getLine(std::cin, count, borovkov::isspace);

    if (line[0].getPtr()[0] == '\0')
    {
      delete[] line;
      std::cerr << "Error: String is empty or incorrect input\n";
      return 1;
    }

    std::cout << borovkov::findSimilarElementsInTwoLines(line[0], line[1]) << "\n";

    const size_t total_len = std::strlen(line[0].getPtr()) + std::strlen(line[1].getPtr());
    borovkov::String str3(total_len, '\0');
    borovkov::createNewLinesWithElementsOnTheirPosition(line[0], line[1], str3);

    std::cout << str3.getPtr() << "\n";

    delete[] line;
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
