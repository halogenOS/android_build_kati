// SPDX-FileCopyrightText: The halogenOS Project
// SPDX-License-Identifier: Apache-2.0

#ifndef STRING_STACK_H_
#define STRING_STACK_H_

#include <cstddef>
#include <deque>
#include <string>

// A stack of strings that reuses the buffers of popped strings for the next
// pushes. A reference to a string on the stack is valid until that string is
// popped.
class StringStack {
 public:
  // Pushes a string and returns it, cleared.
  std::string& Push() {
    if (size_ == strings_.size()) {
      strings_.emplace_back();
    }
    std::string& s = strings_[size_++];
    s.clear();
    return s;
  }

  // Pops strings until size strings are left.
  void PopTo(size_t size) { size_ = size; }

  size_t size() const { return size_; }

 private:
  std::deque<std::string> strings_;
  size_t size_ = 0;
};

#endif  // STRING_STACK_H_
