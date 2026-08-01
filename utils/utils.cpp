#include <string>
#include <vector>
#include <fcntl.h>
#include <unistd.h>
#include <iostream>

#include "utils.h"

std::vector<const char *> Utils::to_c_string(const std::vector<std::string> &vec)
{
  std::vector<const char *> c_strs;
  c_strs.reserve(vec.size() + 1);
  for (auto &str : vec)
  {
    c_strs.push_back(str.c_str());
  }
  c_strs.push_back(nullptr);
  return c_strs;
}

void Utils::emptycd()
{
  const char *home = getenv("HOME");
  if (home == nullptr)
  {
    std::cerr << "Home not set\n";
  }
  else if (chdir(home) != 0)
  {
    perror("cd");
  }
}

FileDescriptor::~FileDescriptor()
{
  if (m_fd != -1)
  {
    close(m_fd);
  }
}
void FileDescriptor::outputRedirectionFunction()
{
  if (m_fd == -1)
  {
    perror("cannot open file.");
    exit(EXIT_FAILURE);
  }
  if (dup2(m_fd, STDOUT_FILENO) == -1)
  {
    perror("dup2 failed.");
    close(m_fd);
    exit(EXIT_FAILURE);
  }
}

void FileDescriptor::inputRedirectionFunction()
{
  if (m_fd == -1)
  {
    perror("error reading file.");
    exit(EXIT_FAILURE);
  }
  if (dup2(m_fd, STDIN_FILENO) == -1)
  {
    perror("redirection failed");
    exit(EXIT_FAILURE);
  }
}