#ifndef STRING_HPP
#define STRING_HPP

#include <iostream>
#include <cstddef>

namespace borovkov
{
  class String
  {
  public:
    String();

    String(size_t count, char ch);

    String(const String& other);

    String& operator=(const String& other);

    String(String&& other) noexcept;

    String& operator=(String&& other) noexcept;

    ~String();

    void append(char element, size_t pos);

    void remove(size_t pos);

    char get(size_t pos) const;

    char* getPtr() const;

  private:
    char* data_;
    size_t factor_;
    size_t memory_;
  };
}

#endif
