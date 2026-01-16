#ifndef UTILS_H
#define UTILS_H

#include "process.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

inline std::vector<Process> getProcess(const std::string &filename)
{
  std::vector<Process> processes;
  std::string line;
  std::ifstream inputFile(filename);

  if (!inputFile.is_open())
  {
    std::cerr << "Error: Unable to open file '" << filename << "'\n";
    return processes;
  }

  while (std::getline(inputFile, line))
  {
    if (line.empty() || line[0] == '#')
    {
      continue; // Skip empty lines and comments
    }

    std::istringstream ss(line);
    Process p{};

    if (ss >> p.pid >> p.arrival_time >> p.burst_time >> p.priority)
    {
      p.remaining_time = p.burst_time;
      p.started = false;
      processes.push_back(p);
    }
  }

  inputFile.close();
  return processes;
}

#endif