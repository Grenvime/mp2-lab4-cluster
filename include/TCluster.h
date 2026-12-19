#ifndef __TCLUSTER_H__
#define __TCLUSTER_H__

#include <vector>
#include "TQueue.h"
#include <random>

struct TTask {
    int id;
    int time;
    int required_servers = 0;
};

class TCluster {
private:

    struct TServer {
        bool is_busy = false;
        int remaining_time = 0;
        int current_task = -1;
    };

    std::vector<TServer> servers;
    TQueue<TTask> queue;

    std::mt19937 generator{ std::random_device{}() };
    int next_task_id = 1;
    double probability = 0.6;


    int total_tasks = 0;
    int tasks_in_queue = 0;
    int completed_tasks = 0;
    int rejected_tasks = 0;
    int idle_ticks = 0;
    int total_ticks = 0;
    int busy_processor_ticks = 0;

    int CountFreeServers() const;
    void FetchTaskData();

public:
    TCluster(int server_count, int max_queue_size) : queue(max_queue_size) {
        if (server_count < 1 || server_count > 64) {
            throw std::exception("число процессоров должно быть от 1 до 64");
        }
        if (max_queue_size < 5 || max_queue_size > 50) {
            throw std::exception("очередь должна быть размером от 5 до 50");
        }
        servers.resize(server_count);
    }
    void SetProbability(double p);
    void Simulate(int ticks);

    void AddTask(int task_id, int execution_time, int required_servers);

    void PrintStats() const;

    int GetTotalTasks() const;
    int GetCompletedTasks() const;
    int GetRejectedTasks() const;
    int GetTasksInQueue() const;
    int GetIdleTicks() const;
    double GetAverageLoad() const;

};

#endif