#include "string.hpp"

namespace borovkov
{
  int findSimilarElementsInTwoLines(const String& str1, const String& str2)
  {
    const char* const data1 = str1.getPtr();
    const char* const data2 = str2.getPtr();

    for (int i = 0; data1[i] != '\0'; i++)
    {
      for (int j = 0; data2[j] != '\0'; j++)
      {
        if (data1[i] == data2[j])
        {
          return 1;
        }
      }
    }
    return 0;
  }

  void createNewLinesWithElementsOnTheirPosition(const String& str1, const String& str2, String& str3)
  {
    const char* const data1 = str1.getPtr();
    const char* const data2 = str2.getPtr();
    char* const data3 = str3.getPtr();

    int count = 0;
    int i = 0;
    int j = 0;
    while (data1[i] != '\0' || data2[j] != '\0')
    {
      if (data1[i] != '\0')
      {
        data3[count] = data1[i];
        count++;
        i++;
      }
      if (data2[j] != '\0')
      {
        data3[count] = data2[j];
        count++;
        j++;
      }
    }
    data3[count] = '\0';
  }
}
