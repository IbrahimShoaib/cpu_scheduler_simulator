#ifndef FIFO_SCHEDULER_H
#define FIFO_SCHEDULER_H

#include "scheduler.h"

#include <algorithm>

class FIFO_Scheduler : public Scheduler
{
public:
  FIFO_Scheduler() : Scheduler("FIFO") {}

  SchedulerResult run() override
  {
    SchedulerResult result;
    std::vector<Process> &proc_list = processes;

    std::sort(proc_list.begin(), proc_list.end(), [](const Process &a, const Process &b) -> bool
              {
        if (a.arrival_time == b.arrival_time) {
          return a.pid < b.pid;
        }
        return a.arrival_time < b.arrival_time; });

    for (Process &p : proc_list)
    {
      if (current_time < p.arrival_time)
      {
        result.gantt_chart.push_back({0, current_time, p.arrival_time});
        current_time = p.arrival_time;
      }
      p.started = true;
      p.response_time = current_time - p.arrival_time;
      current_time += p.burst_time;
      p.completion_time = current_time;
      p.turnaround_time = p.completion_time - p.arrival_time;
      p.waiting_time = p.turnaround_time - p.burst_time;
      p.remaining_time = 0;
      result.gantt_chart.push_back({p.pid, current_time - p.burst_time, current_time});
    }
    result.processes = proc_list;
    result.total_time = current_time;
    calculateMetrics(result);
    return result;
  }
};

#endif