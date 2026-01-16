#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"

#include <string>
#include <vector>

struct GanttEntry
{
  int pid;
  int start_time;
  int end_time;
};

struct SchedulerResult
{
  std::string algorithm_name;
  std::vector<Process> processes;
  std::vector<GanttEntry> gantt_chart;
  double avg_turnaround_time = 0.0;
  double avg_waiting_time = 0.0;
  double avg_response_time = 0.0;
  int total_time = 0;
  double cpu_utilization = 0.0;
  double throughput = 0.0;
};

class Scheduler
{
public:
  std::string name;
  std::vector<Process> processes;
  int current_time = 0;

  explicit Scheduler(std::string scheduler_name) : name(std::move(scheduler_name)) {}
  virtual ~Scheduler() = default;

  void addProcess(const Process &p)
  {
    processes.push_back(p);
  }

  [[nodiscard]] const std::string &getName() const { return name; }

  virtual SchedulerResult run() = 0;

  void calculateMetrics(SchedulerResult &result);

  static void printResults(const SchedulerResult &result);

  static void printComparison(const std::vector<SchedulerResult> &results);
};

#endif