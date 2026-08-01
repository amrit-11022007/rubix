#pragma once

#include <string>
#include <vector>

namespace Utils
{
  std::vector<const char *> to_c_string(const std::vector<std::string> &vec);
  void emptycd();
}

class FileDescriptor
{
  int m_fd = -1;

public:
  FileDescriptor(int fd) : m_fd(fd) {};
  ~FileDescriptor();
  inline int getfd() const { return m_fd; }
  void setfd(int new_fd) { m_fd = new_fd; }
  void outputRedirectionFunction();
  void inputRedirectionFunction();
};