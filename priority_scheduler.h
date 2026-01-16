#ifndef PRIORITY_SCHEDULER_H
#define PRIORITY_SCHEDULER_H

#include "scheduler.h"

#include <algorithm>
#include <climits>

class Priority_Scheduler : public Scheduler
{
public:
  Priority_Scheduler() : Scheduler("Priority (Non-preemptive)") {}

  SchedulerResult run() override
  {
    SchedulerResult result;
    std::vector<Process> &proc_list = processes;
    size_t completed = 0;
    size_t n = proc_list.size();
    while (completed < n)
    {
      Process *highest_priority_process = nullptr;
      for (Process &p : proc_list)
      {
        if (p.arrival_time <= current_time && p.remaining_time > 0)
        {
          if (highest_priority_process == nullptr || p.priority < highest_priority_process->priority ||
              (p.priority == highest_priority_process->priority && p.arrival_time < highest_priority_process->arrival_time))
          {
            highest_priority_process = &p;
          }
        }
      }
      if (highest_priority_process == nullptr)
      {
        int next_arrival = INT_MAX;
        for (const Process &p : proc_list)
        {
          if (p.remaining_time > 0)
          {
            if (p.arrival_time > current_time)
            {
              next_arrival = std::min(next_arrival, p.arrival_time);
            }
          }
        }
        result.gantt_chart.push_back({0, current_time, next_arrival});
        current_time = next_arrival;
        continue;
      }
      highest_priority_process->started = true;
      highest_priority_process->response_time = current_time - highest_priority_process->arrival_time;
      current_time += highest_priority_process->burst_time;
      highest_priority_process->completion_time = current_time;
      highest_priority_process->turnaround_time = highest_priority_process->completion_time - highest_priority_process->arrival_time;
      highest_priority_process->waiting_time = highest_priority_process->turnaround_time - highest_priority_process->burst_time;
      highest_priority_process->remaining_time = 0;
      result.gantt_chart.push_back({highest_priority_process->pid, current_time - highest_priority_process->burst_time, current_time});
      completed++;
    }
    result.processes = proc_list;
    result.total_time = current_time;
    calculateMetrics(result);
    return result;
  }
};

#endif