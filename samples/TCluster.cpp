#include "../include/TCluster.h"
#include <set>
#include <iostream>

void TCluster::AddTask(int task_id, int execution_time, int required_servers) {
	if (execution_time <= 0) { throw std::exception("не положительное время введено"); }
	if (required_servers > servers.size() || required_servers <= 0) { throw std::exception("запросили серверов больше чем вообще есть или не положительное количество серверов"); }

	total_tasks += 1;

	TTask task;
	task.id = task_id;
	task.time = execution_time;
	task.required_servers = required_servers;

	if (queue.is_full()) {
		rejected_tasks++;
		return;
	}

	queue.Push(task);
	tasks_in_queue += 1;
}
int TCluster::CountFreeServers() const {
	int i = 0;
	for (const TServer& s : servers) {
		if (s.is_busy == false) {
			i++;
		}
	}
	return i;
}

void TCluster::Simulate(int ticks) {
	if (ticks < 10 || ticks > 1000) {
		throw std::exception("Количество тиков должно быть от 10 до 1000");
	}
	for (int i = 0; i < ticks; i++) {
		total_ticks++;

		FetchTaskData();

		std::set<int> completed_id;
		while (queue.is_empty() == false) {
			TTask t = queue.Peek();

			if (t.required_servers <= CountFreeServers()) {
				t = queue.Pop();
				tasks_in_queue--;

				int k = 0;
				for (TServer& s : servers) {
					if (s.is_busy == false && k < t.required_servers) {
						s.is_busy = true;
						s.current_task = t.id;
						s.remaining_time = t.time;

						k++;
					}
				}
			}
			else
			{
				break;
			}
		}
		int busy_count = static_cast<int>(servers.size()) - CountFreeServers();

		busy_processor_ticks += busy_count;
		if (busy_count == 0) { idle_ticks++; }

		for (TServer& s : servers) {
			if (s.is_busy && s.remaining_time > 0) {
				s.remaining_time--;
			}
			if (s.is_busy && s.remaining_time == 0) {
				s.remaining_time = 0;
				s.is_busy = false;

				completed_id.insert(s.current_task);
				s.current_task = -1;
			}
		}

		completed_tasks += completed_id.size();

	}
}
void TCluster::FetchTaskData() {
	std::uniform_real_distribution<double> chance(0.0, 1.0);
	double value = chance(generator);

	if (value < probability) {
		std::uniform_int_distribution<int> time_dist(1, 10);
		int time = time_dist(generator);

		std::uniform_int_distribution<int>  required_servers(1, static_cast<int>(servers.size()));
		int required_ser = required_servers(generator);

		AddTask(next_task_id, time, required_ser);

		next_task_id++;
	}
}
void TCluster::PrintStats() const {
	std::cout << "Всего задач: " << total_tasks << "\n";
	std::cout << "Отклонено задач: " << rejected_tasks << "\n";
	std::cout << "Выполнено задач: " << completed_tasks << "\n";
	std::cout << "Задач в обработке: " << total_tasks - completed_tasks - tasks_in_queue << "\n";
	std::cout << "Задач в очереди на исполнение: " << tasks_in_queue << "\n";
	std::cout << "Время простоя: " << idle_ticks << "\n";
	std::cout << "Средняя нагрузка: " << GetAverageLoad() << "%\n";
}
void TCluster::SetProbability(double p) {
	if (p < 0 || p > 1) {
		throw std::exception("Вероятность новой задачи должна быть от 0 до 1");
	}
	probability = p;
}
int TCluster::GetTotalTasks() const {
	return total_tasks;
}
int TCluster::GetCompletedTasks() const {
	return completed_tasks;
}
int TCluster::GetRejectedTasks() const {
	return rejected_tasks;
}
int TCluster::GetTasksInQueue() const {
	return  tasks_in_queue;
}
int TCluster::GetIdleTicks() const {
	return idle_ticks;
}
double TCluster::GetAverageLoad() const {
	double average_load;

	if (total_ticks == 0) { average_load = 0; }
	else { average_load = 100 * busy_processor_ticks / (total_ticks * static_cast<double>(servers.size())); }

	return average_load;
}