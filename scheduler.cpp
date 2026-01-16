#include "scheduler.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

void Scheduler::calculateMetrics(SchedulerResult &result)
{
    result.algorithm_name = name;

    const auto n = static_cast<int>(result.processes.size());
    if (n == 0)
    {
        return;
    }

    const int total_time = result.total_time;

    for (const Process &p : result.processes)
    {
        result.avg_turnaround_time += p.turnaround_time;
        result.avg_waiting_time += p.waiting_time;
        result.avg_response_time += p.response_time;
        result.cpu_utilization += p.burst_time;
    }

    result.avg_turnaround_time /= n;
    result.avg_waiting_time /= n;
    result.avg_response_time /= n;
    result.cpu_utilization = (result.cpu_utilization / total_time) * 100.0;
    result.throughput = static_cast<double>(n) / total_time;
}

void Scheduler::printResults(const SchedulerResult &result)
{
    const std::string separator(80, '=');
    const std::string thin_separator(80, '-');

    std::cout << "\n"
              << separator << "\n";
    std::cout << "  SCHEDULER: " << result.algorithm_name << "\n";
    std::cout << separator << "\n";

    std::cout << "\n  Gantt Chart:\n  ";
    for (const GanttEntry &entry : result.gantt_chart)
    {
        if (entry.pid == 0)
        {
            std::cout << "[IDLE:" << entry.start_time << "-" << entry.end_time << "] ";
        }
        else
        {
            std::cout << "[P" << entry.pid << ":" << entry.start_time << "-" << entry.end_time << "] ";
        }
    }
    std::cout << "\n";

    std::cout << "\n  Process Details:\n";
    std::cout << "  " << thin_separator << "\n";
    std::cout << "  " << std::setw(6) << "PID"
              << std::setw(10) << "Arrival"
              << std::setw(8) << "Burst"
              << std::setw(10) << "Priority"
              << std::setw(12) << "Complete"
              << std::setw(12) << "Turnaround"
              << std::setw(10) << "Wait"
              << std::setw(10) << "Response" << "\n";
    std::cout << "  " << thin_separator << "\n";

    for (const Process &p : result.processes)
    {
        std::cout << "  " << std::setw(6) << p.pid
                  << std::setw(10) << p.arrival_time
                  << std::setw(8) << p.burst_time
                  << std::setw(10) << p.priority
                  << std::setw(12) << p.completion_time
                  << std::setw(12) << p.turnaround_time
                  << std::setw(10) << p.waiting_time
                  << std::setw(10) << p.response_time << "\n";
    }
    std::cout << "  " << thin_separator << "\n";

    std::cout << "\n  Performance Metrics:\n";
    std::cout << "    Avg Turnaround Time : " << std::fixed << std::setprecision(2)
              << result.avg_turnaround_time << "\n";
    std::cout << "    Avg Waiting Time    : " << result.avg_waiting_time << "\n";
    std::cout << "    Avg Response Time   : " << result.avg_response_time << "\n";
    std::cout << "    CPU Utilization     : " << result.cpu_utilization << "%\n";
    std::cout << "    Throughput          : " << result.throughput << " processes/unit\n";
    std::cout << separator << "\n";
}

void Scheduler::printComparison(const std::vector<SchedulerResult> &results)
{
    if (results.empty())
    {
        return;
    }

    const std::string separator(80, '=');
    const std::string thin_separator(80, '-');

    std::cout << "\n"
              << separator << "\n";
    std::cout << "                    ALGORITHM COMPARISON SUMMARY\n";
    std::cout << separator << "\n\n";

    size_t best_turnaround = 0;
    size_t best_waiting = 0;
    size_t best_response = 0;

    for (size_t i = 1; i < results.size(); ++i)
    {
        if (results[i].avg_turnaround_time < results[best_turnaround].avg_turnaround_time)
        {
            best_turnaround = i;
        }
        if (results[i].avg_waiting_time < results[best_waiting].avg_waiting_time)
        {
            best_waiting = i;
        }
        if (results[i].avg_response_time < results[best_response].avg_response_time)
        {
            best_response = i;
        }
    }

    std::cout << "  " << std::left << std::setw(30) << "Algorithm"
              << std::right << std::setw(20) << "Avg Turnaround"
              << std::setw(18) << "Avg Waiting"
              << std::setw(18) << "Avg Response" << "\n";
    std::cout << "  " << thin_separator << "\n";

    for (size_t i = 0; i < results.size(); ++i)
    {
        std::cout << "  " << std::left << std::setw(30) << results[i].algorithm_name;

        std::cout << std::right << std::setw(16) << std::fixed << std::setprecision(2)
                  << results[i].avg_turnaround_time;
        if (i == best_turnaround)
        {
            std::cout << " *";
        }
        else
        {
            std::cout << "  ";
        }

        std::cout << std::setw(14) << results[i].avg_waiting_time;
        if (i == best_waiting)
        {
            std::cout << " *";
        }
        else
        {
            std::cout << "  ";
        }

        std::cout << std::setw(14) << results[i].avg_response_time;
        if (i == best_response)
        {
            std::cout << " *";
        }
        else
        {
            std::cout << "  ";
        }
        std::cout << "\n";
    }

    std::cout << "  " << thin_separator << "\n";
    std::cout << "  (* = Best performance for this metric)\n\n";

    std::cout << "  BEST PERFORMERS:\n";
    std::cout << "    - Best Avg Turnaround Time : " << results[best_turnaround].algorithm_name
              << " (" << results[best_turnaround].avg_turnaround_time << ")\n";
    std::cout << "    - Best Avg Waiting Time    : " << results[best_waiting].algorithm_name
              << " (" << results[best_waiting].avg_waiting_time << ")\n";
    std::cout << "    - Best Avg Response Time   : " << results[best_response].algorithm_name
              << " (" << results[best_response].avg_response_time << ")\n";

    std::cout << "\n"
              << separator << "\n";
}