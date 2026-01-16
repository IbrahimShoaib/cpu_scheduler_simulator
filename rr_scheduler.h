#ifndef RR_SCHEDULER_H
#define RR_SCHEDULER_H

#include "scheduler.h"

#include <algorithm>
#include <climits>
#include <queue>
#include <unordered_map>

class RR_Scheduler : public Scheduler
{
public:
  int time_quantum;

  explicit RR_Scheduler(int tq)
      : Scheduler("RR TQ=" + std::to_string(tq)), time_quantum(tq) {}
  SchedulerResult run() override
  {
    SchedulerResult result;
    std::vector<Process> &proc_list = processes;
    std::queue<Process> process_queue;
    std::unordered_map<int, bool> in_queue;
    for (const Process &p : proc_list)
    {
      in_queue[p.pid] = false;
    }
    size_t completed = 0;
    size_t n = proc_list.size();

    while (completed < n)
    {
      for (Process &p : proc_list)
      {
        if (p.arrival_time <= current_time && p.remaining_time > 0 && !in_queue[p.pid])
        {
          process_queue.push(p);
          in_queue[p.pid] = true;
        }
      }
      if (process_queue.empty())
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
      Process current_process = process_queue.front();
      process_queue.pop();
      in_queue[current_process.pid] = false;
      if (!current_process.started)
      {
        current_process.started = true;
        current_process.response_time = current_time - current_process.arrival_time;
      }
      int exec_time = std::min(current_process.remaining_time, time_quantum);
      current_time += exec_time;
      current_process.remaining_time -= exec_time;
      result.gantt_chart.push_back({current_process.pid, current_time - exec_time, current_time});

      // Add any processes that arrived during this time quantum before re-adding current process
      for (Process &p : proc_list)
      {
        if (p.arrival_time <= current_time && p.remaining_time > 0 && !in_queue[p.pid] && p.pid != current_process.pid)
        {
          process_queue.push(p);
          in_queue[p.pid] = true;
        }
      }

      if (current_process.remaining_time == 0)
      {
        current_process.completion_time = current_time;
        current_process.turnaround_time = current_process.completion_time - current_process.arrival_time;
        current_process.waiting_time = current_process.turnaround_time - current_process.burst_time;

        for (Process &p : proc_list)
        {
          if (p.pid == current_process.pid)
          {
            p = current_process;
            break;
          }
        }
        completed++;
      }
      else
      {
        process_queue.push(current_process);
        in_queue[current_process.pid] = true;
      }
    }
    result.processes = proc_list;
    result.total_time = current_time;
    calculateMetrics(result);
    return result;
  }
};

#endif