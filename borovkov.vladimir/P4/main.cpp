#include <iostream>
#include <stdexcept>
#include <cstring>
#include <cstddef>

namespace borovkov
{
  class String
  {
  public:
    String():
      data_(nullptr),
      factor_(2),
      memory_(2)
    {
      data_ = new char[memory_];
      data_[0] = '\0';
    }

    String(size_t count, char ch):
      data_(nullptr),
      factor_(2),
      memory_((count + 1) * factor_)
    {
      data_ = new char[memory_];
      std::memset(data_, ch, count);
      data_[count] = '\0';
    }

    String(const String& other):
      data_(new char[other.memory_]),
      factor_(other.factor_),
      memory_(other.memory_)
    {
      const size_t len = std::strlen(other.data_);
      std::memcpy(data_, other.data_, len + 1);
    }

    String& operator=(const String& other)
    {
      if (this == &other)
      {
        return *this;
      }
      char* const new_data = new char[other.memory_];
      const size_t len = std::strlen(other.data_);
      std::memcpy(new_data, other.data_, len + 1);

      delete[] data_;
      data_ = new_data;

      factor_ = other.factor_;
      memory_ = other.memory_;
      return *this;
    }

    String(String&& other) noexcept:
      data_(nullptr),
      factor_(other.factor_),
      memory_(other.memory_)
    {
      data_ = other.data_;
      other.data_ = nullptr;
      other.factor_ = 0;
      other.memory_ = 0;
    }

    String& operator=(String&& other) noexcept
    {
      if (this == &other)
      {
        return *this;
      }
      delete[] data_;
      data_ = other.data_;
      factor_ = other.factor_;
      memory_ = other.memory_;

      other.data_ = nullptr;
      other.factor_ = 0;
      other.memory_ = 0;

      return *this;
    }

    ~String()
    {
      factor_ = 0;
      memory_ = 0;
      delete[] data_;
    }

    void append(char element, size_t pos)
    {
      const size_t len = std::strlen(data_);
      if (pos > len)
      {
        throw std::invalid_argument("Incorrect position");
      }
      if (len + 2 > memory_)
      {
        memory_ *= factor_;
        char* const new_data = new char[memory_];
        std::memcpy(new_data, data_, pos);
        new_data[pos] = element;
        std::memcpy(new_data + pos + 1, data_ + pos, len - pos + 1);

        delete[] data_;
        data_ = new_data;
      }
      else
      {
        std::memmove(data_ + pos + 1, data_ + pos, len - pos + 1);
        data_[pos] = element;
      }
    }

    void remove(size_t pos)
    {
      const size_t len = std::strlen(data_);
      if (pos >= len)
      {
        throw std::invalid_argument("Incorrect position");
      }
      std::memmove(data_ + pos, data_ + pos + 1, len - pos);
    }

    char get(size_t pos) const
    {
      if (pos > std::strlen(data_))
      {
        throw std::invalid_argument("Incorrect input!!!");
      }
      return data_[pos];
    }

    char* getPtr() const
    {
      return data_;
    }

  private:
    char* data_;
    size_t factor_;
    size_t memory_;
  };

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
