#ifndef SJF_SCHEDULER_H
#define SJF_SCHEDULER_H

#include "scheduler.h"

#include <algorithm>
#include <climits>

class SJF_Scheduler : public Scheduler
{
public:
  SJF_Scheduler() : Scheduler("SJF") {}

  SchedulerResult run() override
  {
    SchedulerResult result;
    std::vector<Process> &proc_list = processes;
    size_t completed = 0;
    size_t n = proc_list.size();
    while (completed < n)
    {
      Process *sjf_process = nullptr;
      for (Process &p : proc_list)
      {
        if (p.arrival_time <= current_time && p.remaining_time > 0)
        {
          if (sjf_process == nullptr || p.burst_time < sjf_process->burst_time ||
              (p.burst_time == sjf_process->burst_time && p.pid < sjf_process->pid))
          {
            sjf_process = &p;
          }
        }
      }
      if (sjf_process == nullptr)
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
      sjf_process->started = true;
      sjf_process->response_time = current_time - sjf_process->arrival_time;
      current_time += sjf_process->burst_time;
      sjf_process->completion_time = current_time;
      sjf_process->turnaround_time = sjf_process->completion_time - sjf_process->arrival_time;
      sjf_process->waiting_time = sjf_process->turnaround_time - sjf_process->burst_time;
      sjf_process->remaining_time = 0;
      result.gantt_chart.push_back({sjf_process->pid, current_time - sjf_process->burst_time, current_time});
      completed++;
    }
    result.processes = proc_list;
    result.total_time = current_time;
    calculateMetrics(result);
    return result;
  }
};

#endif