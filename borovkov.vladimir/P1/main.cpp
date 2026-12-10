#include <iostream>
#include <stdexcept>
#include <cstddef>

#include "eqlseq.hpp"
#include "locmax.hpp"

int main()
{
  const int error_out_of_range = 2;
  const int error_invalid_input = 1;
  const int count_array_elements = 2;

  borovkov::ISeqProperty* props[count_array_elements]{};

  try
  {
    props[0] = new borovkov::EqlSeq();
    props[1] = new borovkov::LocMax();
    borovkov::ISeqProperty& max_similar_count = *(props[0]);
    borovkov::ISeqProperty& count_local_max = *(props[1]);

    int value = 0;
    while (std::cin >> value)
    {
      if (value == 0)
      {
        break;
      }
      max_similar_count(value);
      count_local_max(value);
    }

    if (std::cin.fail())
    {
      std::cerr << "Error: incorrect input number!!!\n";
      return error_invalid_input;
    }

    std::cout << max_similar_count() << "\n";
    std::cout << count_local_max() << "\n";

    for (size_t i = 0; i < count_array_elements; i++)
    {
      delete props[i];
    }
  }
  catch (const std::exception& e)
  {
    for (size_t i = 0; i < count_array_elements; i++)
    {
      delete props[i];
    }
    std::cerr << "Error: " << e.what() << "\n";
    return error_out_of_range;
  }
  return 0;
}
