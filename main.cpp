#include "fifo_scheduler.h"
#include "priority_scheduler.h"
#include "rr_scheduler.h"
#include "scheduler.h"
#include "sjf_scheduler.h"
#include "utils.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main(int argc, char *argv[])
{
  std::string filename = "pid.txt";

  if (argc > 1)
  {
    filename = argv[1];
  }

  std::vector<Process> processes = getProcess(filename);
  if (processes.empty())
  {
    std::cerr << "Error: No processes to schedule.\n";
    return 1;
  }

  std::cout << "\n========================================\n";
  std::cout << "    CPU SCHEDULER SIMULATOR\n";
  std::cout << "========================================\n";
  std::cout << "Input file: " << filename << "\n";
  std::cout << "Processes loaded: " << processes.size() << "\n";

  // Create schedulers
  std::vector<std::unique_ptr<Scheduler>> schedulers;
  schedulers.push_back(std::make_unique<FIFO_Scheduler>());
  schedulers.push_back(std::make_unique<SJF_Scheduler>());
  schedulers.push_back(std::make_unique<Priority_Scheduler>());
  schedulers.push_back(std::make_unique<RR_Scheduler>(3));

  // Run all schedulers and collect results
  std::vector<SchedulerResult> results;
  results.reserve(schedulers.size());

  for (auto &scheduler : schedulers)
  {
    for (const Process &p : processes)
    {
      scheduler->addProcess(p);
    }
    SchedulerResult result = scheduler->run();
    Scheduler::printResults(result);
    results.push_back(std::move(result));
  }

  Scheduler::printComparison(results);

  return 0;
}