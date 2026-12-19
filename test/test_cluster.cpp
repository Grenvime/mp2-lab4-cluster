#include "../include/TCluster.h"
#include <gtest.h>

TEST(TCluster, can_create_cluster) {
    ASSERT_NO_THROW(TCluster cluster(4, 10));
}
TEST(TCluster, can_create_valid_cluster) {
    ASSERT_NO_THROW(TCluster cluster(1, 5));
    ASSERT_NO_THROW(TCluster cluster(64, 50));
}
TEST(TCluster, throws_on_invalid_server_count) {
    ASSERT_ANY_THROW(TCluster cluster(0, 10));
    ASSERT_ANY_THROW(TCluster cluster(65, 10));
}
TEST(TCluster, throws_on_invalid_queue_size) {
    ASSERT_ANY_THROW(TCluster cluster(4, 4));
    ASSERT_ANY_THROW(TCluster cluster(4, 51));
}
TEST(TCluster, throws_on_invalid_ticks) {
    TCluster cluster(4, 10);
    ASSERT_ANY_THROW(cluster.Simulate(9));
    ASSERT_ANY_THROW(cluster.Simulate(1001));
}
TEST(TCluster, throws_on_invalid_probability) {
    TCluster cluster(4, 10);

    ASSERT_ANY_THROW(cluster.SetProbability(-0.1));
    ASSERT_ANY_THROW(cluster.SetProbability(1.1));
}
TEST(TCluster, can_add_task) {
    TCluster cluster(4, 10);

    cluster.AddTask(1, 5, 2);

    ASSERT_EQ(cluster.GetTotalTasks(), 1);
    ASSERT_EQ(cluster.GetTasksInQueue(), 1);
    ASSERT_EQ(cluster.GetRejectedTasks(), 0);
}
TEST(TCluster, throws_on_add_task_with_invalid_parameters) {
    TCluster cluster(2, 10);

    ASSERT_ANY_THROW(cluster.AddTask(1, 0, 2));
    ASSERT_ANY_THROW(cluster.AddTask(1, 5, 0));
    ASSERT_ANY_THROW(cluster.AddTask(1, 5, 3));
}
TEST(TCluster, queue_rejects_on_overflow) {
    TCluster cluster(4, 5);

    for (int i = 1; i <= 6; i++) {
        cluster.AddTask(i, 5, 1);
    }

    ASSERT_EQ(cluster.GetTotalTasks(), 6);
    ASSERT_EQ(cluster.GetTasksInQueue(), 5);
    ASSERT_EQ(cluster.GetRejectedTasks(), 1);
}
TEST(TCluster, task_can_complete) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.AddTask(1, 5, 1);
    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetCompletedTasks(), 1);
    ASSERT_EQ(cluster.GetTasksInQueue(), 0);
}
TEST(TCluster, task_can_use_multiple_servers) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.AddTask(1, 10, 4);
    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetCompletedTasks(), 1);
    ASSERT_EQ(cluster.GetTasksInQueue(), 0);
    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 100.0);
}
TEST(TCluster, cluster_can_idle) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetTotalTasks(), 0);
    ASSERT_EQ(cluster.GetCompletedTasks(), 0);
    ASSERT_EQ(cluster.GetIdleTicks(), 10);
    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 0.0);
}
TEST(TCluster, average_load_correctness) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.AddTask(1, 5, 2);
    cluster.Simulate(10);

    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 25.0);
    ASSERT_EQ(cluster.GetIdleTicks(), 5);
}
TEST(TCluster, task_can_be_unfinished) {
    TCluster cluster(1, 5);
    cluster.SetProbability(0);

    cluster.AddTask(1, 15, 1);
    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetTotalTasks(), 1);
    ASSERT_EQ(cluster.GetCompletedTasks(), 0);
    ASSERT_EQ(cluster.GetTasksInQueue(), 0);
    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 100.0);
}
TEST(TCluster, tasks_are_processed_in_queue) {
    TCluster cluster(4, 10);
    cluster.SetProbability(0);

    cluster.AddTask(1, 10, 2);
    cluster.AddTask(2, 5, 4);
    cluster.AddTask(3, 1, 1);

    cluster.Simulate(10);

    ASSERT_EQ(cluster.GetCompletedTasks(), 1);
    ASSERT_EQ(cluster.GetTasksInQueue(), 2);
    ASSERT_DOUBLE_EQ(cluster.GetAverageLoad(), 50.0);
}