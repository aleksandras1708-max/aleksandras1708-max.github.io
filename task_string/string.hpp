#pragma once

#include <algorithm>
#include <cstring>
#include <iostream>

class String {
 private:
  size_t len_;
  size_t cap_;
  char* buffer_;

  void Reallocate(size_t new_cap) {
    char* new_buf = new char[new_cap + 1];
    std::copy(buffer_, buffer_ + len_ + 1, new_buf);
    delete[] buffer_;
    buffer_ = new_buf;
    cap_ = new_cap;
  }
    String(const char* src, size_t count)
      : len_(count), cap_(count), buffer_(new char[count + 1]) {
    std::copy(src, src + count, buffer_);
    buffer_[len_] = '\0';
  }


 public:
  String() : len_(0), cap_(0), buffer_(new char[1]) {
    buffer_[0] = '\0';
  }

  String(const char* c_str)
      : len_(std::strlen(c_str)), cap_(len_), buffer_(new char[cap_ + 1]) {
    std::copy(c_str, c_str + len_ + 1, buffer_);
  }

  String(size_t count, char ch)
      : len_(count), cap_(count), buffer_(new char[count + 1]) {
    std::fill(buffer_, buffer_ + len_, ch);
    buffer_[len_] = '\0';
  }

  String(const String& other)
      : len_(other.len_), cap_(other.len_), buffer_(new char[other.len_ + 1]) {
    std::copy(other.buffer_, other.buffer_ + len_ + 1, buffer_);
  }

  String& operator=(const String& other) {
    if (this == &other) {
      return *this;
    }
    if (cap_ < other.len_) {
      delete[] buffer_;
      cap_ = other.len_;
      buffer_ = new char[cap_ + 1];
    }
    len_ = other.len_;
    std::copy(other.buffer_, other.buffer_ + len_ + 1, buffer_);
    return *this;
  }

  ~String() {
    delete[] buffer_;
  }

  char& operator[](size_t index) {
    return buffer_[index];
  }

  const char& operator[](size_t index) const {
    return buffer_[index];
  }

  size_t Length() const {
    return len_;
  }

  size_t Size() const {
    return len_;
  }

  size_t Capacity() const {
    return cap_;
  }

  void PushBack(char ch) {
    if (len_ == cap_) {
      size_t next_cap = (cap_ == 0) ? 1 : cap_ * 2;
      Reallocate(next_cap);
    }
    buffer_[len_] = ch;
    ++len_;
    buffer_[len_] = '\0';
  }

  void PopBack() {
    if (len_ > 0) {
      --len_;
      buffer_[len_] = '\0';
    }
  }

  char& Front() {
    return buffer_[0];
  }

  const char& Front() const {
    return buffer_[0];
  }

  char& Back() {
    return buffer_[len_ - 1];
  }

  const char& Back() const {
    return buffer_[len_ - 1];
  }

  String& operator+=(char ch) {
    PushBack(ch);
    return *this;
  }

  String& operator+=(const String& other) {
    if (other.len_ == 0) {
      return *this;
    }
    size_t other_len = other.len_;
    size_t target_len = len_ + other_len;
    if (target_len > cap_) {
      size_t next_cap = (cap_ * 2 > target_len) ? cap_ * 2 : target_len;
      Reallocate(next_cap);
    }
    std::copy(other.buffer_, other.buffer_ + other_len + 1, buffer_ + len_);
    len_ = target_len;
    return *this;
  }

  size_t Find(const String& substring) const {
    if (substring.len_ == 0) {
      return 0;
    }
    if (substring.len_ > len_) {
      return len_;
    }
    for (size_t pos = 0; pos <= len_ - substring.len_; ++pos) {
      if (std::memcmp(buffer_ + pos, substring.buffer_, substring.len_) == 0) {
        return pos;
      }
    }
    return len_;
  }

  size_t Rfind(const String& substring) const {
    if (substring.len_ == 0) {
      return len_;
    }
    if (substring.len_ > len_) {
      return len_;
    }
    for (size_t pos = len_ - substring.len_ + 1; pos > 0; --pos) {
      size_t idx = pos - 1;
      if (std::memcmp(buffer_ + idx, substring.buffer_, substring.len_) == 0) {
        return idx;
      }
    }
    return len_;
  }

  String Substr(size_t start, size_t count) const {
    if (start >= len_) {
      return String();
    }
    size_t actual_len = (count < len_ - start) ? count : (len_ - start);
    return String(buffer_ + start, actual_len);
  }


  bool Empty() const {
    return len_ == 0;
  }

  void Clear() {
    len_ = 0;
    buffer_[0] = '\0';
  }

  void ShrinkToFit() {
    if (cap_ > len_) {
      Reallocate(len_);
    }
  }

  char* Data() {
    return buffer_;
  }

  const char* Data() const {
    return buffer_;
  }
};

inline bool operator==(const String& first,const String& second) {
  if (first.Size() != second.Size()) {
    return false;
  }
  return std::memcmp(first.Data(), second.Data(), first.Size()) == 0;
}

inline bool operator!=(const String& first,const String& second) {
  return !(first == second);
}

inline bool operator<(const String& first,const String& second) {
  size_t common_len = (first.Size() < second.Size()) ? first.Size() : second.Size();
  int cmp = std::memcmp(first.Data(), second.Data(), common_len);
  if (cmp != 0) {
    return cmp < 0;
  }
  return first.Size() < second.Size();
}

inline bool operator>(const String& first,const String& second) {
  return second < first;
}

inline bool operator<=(const String& first,const String& second) {
  return !(second < first);
}

inline bool operator>=(const String& first,const String& second) {
  return !(first < second);
}

inline String operator+(const String& first,const String& second) {
  String temp(first);
  temp += second;
  return temp;
}

inline String operator+(const String& first, char ch) {
  String temp(first);
  temp += ch;
  return temp;
}

inline String operator+(char ch, const String& second) {
  String temp(1, ch);
  temp += second;
  return temp;
}

inline std::ostream& operator<<(std::ostream& out,const String& str) {
  out.write(str.Data(), str.Size());
  return out;
}

inline std::istream& operator>>(std::istream& in,String& str) {
  str.Clear();
  char ch;
  while (in.get(ch) && (ch == ' ' || ch == '\n' || ch == '\t' || ch == '\r')) {
  }
  if (in) {
    str.PushBack(ch);
    while (in.get(ch) && ch != ' ' && ch != '\n' && ch != '\t' && ch != '\r') {
      str.PushBack(ch);
    }
    if (in) {
      in.unget();
    }
  }
  return in;
}
