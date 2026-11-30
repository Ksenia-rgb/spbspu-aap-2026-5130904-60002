#include <iostream>
#include "../common/ascii-string.hpp"
#include "../common/string-functions.hpp"
#include "variants.hpp"
#include "../common/word-sequence.hpp"

int main()
{
  const udovichenko::ASCIIString COMMON_SYMBOLS_STR{"abc ef"};
  const udovichenko::ASCIIString HAS_SAME_STRING{"abs"};
  try
  {
    udovichenko::WordSequence word_sequence;
    if (!udovichenko::readInputLine(std::cin, word_sequence, udovichenko::isSpaceChar))
    {
      std::cerr << "Failed to read string" << '\n';
      return 1;
    }
    for (size_t i = 0; i < word_sequence.size(); i++)
    {
      std::cout << "Values for word: " << word_sequence[i].cStr() << '\n';
      std::cout << udovichenko::getCommonSymbolsString(word_sequence[i], COMMON_SYMBOLS_STR).cStr() << '\n';
      std::cout << udovichenko::hasSameChars(word_sequence[i], HAS_SAME_STRING) << "\n\n";
    }
  }
  catch (const std::exception &e)
  {
    std::cerr << "Failed to read string: " << e.what() << '\n';
    return 1;
  }

  return 0;
}
