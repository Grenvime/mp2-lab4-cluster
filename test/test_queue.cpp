#include "../include/TQueue.h"
#include <gtest.h>

TEST(TQueue, can_create_queue) {
	ASSERT_NO_THROW(TQueue<int> p(10));
}
TEST(TQueue, can_create_valid_queue) {
	ASSERT_NO_THROW(TQueue<int> p(1));
	ASSERT_NO_THROW(TQueue<int> p(50));
}
TEST(TQueue, first_in_first_out) {
	TQueue<int> p(10);
	p.Push(10);
	p.Push(20);
	ASSERT_TRUE(p.Pop() == 10 && p.Pop() == 20);
}
TEST(TQueue, throws_on_push_on_full_queue) {
	TQueue<int> p(2);
	p.Push(10);
	p.Push(20);
	ASSERT_ANY_THROW(p.Push(15));
}
TEST(TQueue, throws_on_pop_on_empty_queue) {
	TQueue<int> p(2);
	ASSERT_ANY_THROW(p.Pop());
}
TEST(TQueue, throws_on_invalid_size) {
	ASSERT_ANY_THROW(TQueue<int> p(0));
	ASSERT_ANY_THROW(TQueue<int> p(51));
}
TEST(TQueue, throws_on_pick_on_empty_queue) {
	TQueue<int> p(2);
	ASSERT_ANY_THROW(p.Peek());
}
TEST(TQueue, empty_and_full_work) {
	TQueue<int> p(2);
	ASSERT_TRUE(p.is_empty());
	ASSERT_FALSE(p.is_full());

	p.Push(10);
	ASSERT_FALSE(p.is_empty());
	ASSERT_FALSE(p.is_full());

	p.Push(20);
	ASSERT_FALSE(p.is_empty());
	ASSERT_TRUE(p.is_full());
}
TEST(TQueue, can_copy_constructor) {
	TQueue<int> p(3);
	p.Push(10);
	p.Push(20);
	TQueue<int> q(p);
	ASSERT_EQ(q.Pop(), 10);
	ASSERT_EQ(q.Pop(), 20);
}
TEST(TQueue, copy_constructor_creates_independent_memory) {
	TQueue<int> p(3);
	p.Push(10);
	p.Push(20);
	TQueue<int> q(p);
	p.Pop();
	p.Push(30);
	ASSERT_EQ(q.Pop(), 10);
	ASSERT_EQ(q.Pop(), 20);
}
TEST(TQueue, can_assignment_operator) {
	TQueue<int> p(3);
	TQueue<int> q(5);
	p.Push(10);
	p.Push(20);
	q = p;
	ASSERT_EQ(q.Pop(), 10);
	ASSERT_EQ(q.Pop(), 20);
}