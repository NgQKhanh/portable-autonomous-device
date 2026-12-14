#include <gtest/gtest.h>

#include "Infrastructure/Utilities/StaticList.hpp"

namespace pad::framework::infrastructure::utilities {
namespace {

TEST(StaticList, DefaultConstructorInitialize)
{
   StaticList<int, 3> list;

   EXPECT_EQ(list.capacity(), 3);
   EXPECT_EQ(list.size(), 0);
   EXPECT_TRUE(list.isEmpty());
   EXPECT_FALSE(list.isFull());
   EXPECT_FALSE(list.has(42));
   EXPECT_FALSE(list.pop());
   EXPECT_FALSE(list.remove(42));
   EXPECT_FALSE(list.removeAll(42));
}

TEST(StaticList, HandleSingleElement)
{
   StaticList<int, 1> list;

   EXPECT_EQ(list.capacity(), 1);
   EXPECT_TRUE(list.isEmpty());
   EXPECT_FALSE(list.isFull());

   EXPECT_TRUE(list.push(42));
   EXPECT_EQ(list.size(), 1);
   EXPECT_FALSE(list.isEmpty());
   EXPECT_TRUE(list.isFull());
   EXPECT_TRUE(list.has(42));

   EXPECT_FALSE(list.push(99));
   EXPECT_EQ(list.size(), 1);
   EXPECT_TRUE(list.has(42));
   EXPECT_FALSE(list.has(99));

   EXPECT_TRUE(list.pop());
   EXPECT_EQ(list.size(), 0);
   EXPECT_TRUE(list.isEmpty());
   EXPECT_FALSE(list.isFull());
   EXPECT_FALSE(list.has(42));
   EXPECT_FALSE(list.pop());

   EXPECT_TRUE(list.push(99));
   EXPECT_EQ(list.size(), 1);
   EXPECT_TRUE(list.isFull());
   EXPECT_TRUE(list.has(99));
}

// -----------------------------------------------------------------------------
// clear()
// -----------------------------------------------------------------------------
TEST(StaticList, Clear)
{
   StaticList<int, 3> list;

   // Clearing an empty list keeps it empty and usable.
   list.clear();
   EXPECT_EQ(list.size(), 0);
   EXPECT_TRUE(list.isEmpty());
   EXPECT_FALSE(list.isFull());
   EXPECT_FALSE(list.has(1));
   EXPECT_FALSE(list.pop());

   EXPECT_TRUE(list.push(1));
   EXPECT_TRUE(list.push(2));
   EXPECT_TRUE(list.push(3));
   EXPECT_TRUE(list.isFull());

   list.clear();
   EXPECT_EQ(list.size(), 0);
   EXPECT_TRUE(list.isEmpty());
   EXPECT_FALSE(list.isFull());
   EXPECT_FALSE(list.has(1));
   EXPECT_FALSE(list.has(2));
   EXPECT_FALSE(list.has(3));
   EXPECT_FALSE(list.pop());

   // clear() restores the free-node chain, so the list can be filled again.
   EXPECT_TRUE(list.push(4));
   EXPECT_TRUE(list.push(5));
   EXPECT_TRUE(list.push(6));
   EXPECT_EQ(list.size(), 3);
   EXPECT_TRUE(list.isFull());
   EXPECT_TRUE(list.has(4));
   EXPECT_TRUE(list.has(5));
   EXPECT_TRUE(list.has(6));
}

// -----------------------------------------------------------------------------
// push() and pop()
// -----------------------------------------------------------------------------
TEST(StaticList, PushAndPop)
{
   StaticList<int, 5> list;

   // Push elements until the list is full
   for (int i = 0; i < 5; ++i)
   {
      EXPECT_TRUE(list.push(i));
      EXPECT_EQ(list.size(), i + 1);
   }
   EXPECT_EQ(list.capacity(), 5);
   EXPECT_TRUE(list.isFull());

   // Attempt to push another element should fail
   EXPECT_FALSE(list.push(1));
   EXPECT_FALSE(list.push(10));
   EXPECT_FALSE(list.push(100));

   // Pop elements and check the order
   for (int i = 0; i < 5; ++i)
   {
      EXPECT_TRUE(list.pop());
      EXPECT_FALSE(list.has(4 - i));
      EXPECT_EQ(list.size(), 4 - i);
   }
   EXPECT_EQ(list.capacity(), 5);
   EXPECT_TRUE(list.isEmpty());

   // Attempt to pop from an empty list should fail
   EXPECT_FALSE(list.pop());
   EXPECT_FALSE(list.pop());
   EXPECT_FALSE(list.pop());
}

// -----------------------------------------------------------------------------
// has()
// -----------------------------------------------------------------------------
TEST(StaticList, Has)
{
   StaticList<int, 5> list;

   EXPECT_FALSE(list.has(42));
   EXPECT_TRUE(list.push(42));
   EXPECT_TRUE(list.push(11));

   EXPECT_TRUE(list.has(42));
   EXPECT_TRUE(list.has(11));
   EXPECT_FALSE(list.has(10));
   EXPECT_EQ(list.size(), 2);
}

// -----------------------------------------------------------------------------
// remove()
// -----------------------------------------------------------------------------
TEST(StaticList, RemoveFirst)
{
   StaticList<int, 5> list;

   EXPECT_FALSE(list.remove(42));

   EXPECT_TRUE(list.push(7));
   EXPECT_TRUE(list.push(2));
   EXPECT_TRUE(list.push(7));
   EXPECT_EQ(list.size(), 3);

   // remove() removes only one matching element.
   EXPECT_TRUE(list.remove(7));
   EXPECT_EQ(list.size(), 2);
   EXPECT_TRUE(list.has(7));
   EXPECT_TRUE(list.has(2));

   EXPECT_TRUE(list.remove(7));
   EXPECT_EQ(list.size(), 1);
   EXPECT_FALSE(list.has(7));
   EXPECT_TRUE(list.has(2));

   EXPECT_FALSE(list.remove(7));
   EXPECT_EQ(list.size(), 1);
}

// -----------------------------------------------------------------------------
// removeAll()
// -----------------------------------------------------------------------------
TEST(StaticList, RemoveAll)
{
   StaticList<int, 5> list;

   EXPECT_FALSE(list.removeAll(7));

   EXPECT_TRUE(list.push(7));
   EXPECT_TRUE(list.push(2));
   EXPECT_TRUE(list.push(7));
   EXPECT_TRUE(list.push(3));
   EXPECT_TRUE(list.push(7));
   EXPECT_EQ(list.size(), 5);

   // Matching nodes are at the head, middle, and tail of the list.
   EXPECT_TRUE(list.removeAll(7));
   EXPECT_EQ(list.size(), 2);
   EXPECT_FALSE(list.has(7));
   EXPECT_TRUE(list.has(2));
   EXPECT_TRUE(list.has(3));

   EXPECT_FALSE(list.removeAll(7));
   EXPECT_EQ(list.size(), 2);
}

// -----------------------------------------------------------------------------
// Iterator
// -----------------------------------------------------------------------------
TEST(StaticList, Iterator)
{
   StaticList<int, 3> list;

   // Begin and end iterators are equal for an empty list
   EXPECT_EQ(list.begin(), list.end());

   // Range based for loop does not execute when the list is empty
   for (const auto& value : list)
   {
      FAIL() << "This should not be executed";
   }

   EXPECT_TRUE(list.push(1));
   EXPECT_TRUE(list.push(2));
   EXPECT_TRUE(list.push(3));

   // Range based for loop iterates over elements in LIFO order
   std::vector<int> values;
   for (const auto& value : list)
   {
      values.push_back(value);
   }
   EXPECT_EQ(values, std::vector<int>({3, 2, 1}));

   // Mutable Iterator can be used to modify elements in the list
   auto iterator = list.begin();
   EXPECT_NE(iterator, list.end());
   EXPECT_EQ(*iterator, 3);
   *iterator = 30;
   EXPECT_EQ(*iterator, 30);

   // Iterator equality and inequality operators compare correctly
   ++iterator;
   EXPECT_TRUE(*iterator == 2);
   EXPECT_TRUE(*iterator != 30);

   ++iterator;
   ++iterator;
   EXPECT_EQ(iterator, list.end());

   // ConstIterator can be used to iterates over the list without modifying elements
   const auto& constList = list;
   auto constIterator = constList.begin();
   EXPECT_NE(constIterator, constList.end());
   EXPECT_EQ(*constIterator, 30);
   ++constIterator;
   EXPECT_EQ(*constIterator, 2);
   ++constIterator;
   EXPECT_EQ(*constIterator, 1);
   ++constIterator;
   EXPECT_EQ(constIterator, constList.end());
}

TEST(StaticList, IteratorWithStruct)
{
   struct Item
   {
      int id;
      int value;
   };

   StaticList<Item, 4> list;
   EXPECT_TRUE(list.push({1, 10}));
   EXPECT_TRUE(list.push({2, 20}));
   EXPECT_TRUE(list.push({3, 30}));
   EXPECT_TRUE(list.push({4, 40}));

   auto iterator = list.begin();
   EXPECT_EQ(iterator->id, 4);
   EXPECT_EQ(iterator->value, 40);

   ++iterator;
   EXPECT_EQ(iterator->id, 3);
   EXPECT_EQ(iterator->value, 30);

   ++iterator;
   EXPECT_EQ(iterator->id, 2);
   EXPECT_EQ(iterator->value, 20);

   iterator->value = 25;
   EXPECT_EQ(iterator->value, 25);
}

TEST(StaticList, IterateAfterRemoveElements)
{
   StaticList<int, 5> list;
   EXPECT_TRUE(list.push(1));
   EXPECT_TRUE(list.push(2));
   EXPECT_TRUE(list.push(3));
   EXPECT_TRUE(list.push(4));
   EXPECT_TRUE(list.push(5));

   // Remove elements from the list
   EXPECT_TRUE(list.remove(5));

   std::vector<int> values1;
   for (const auto& value : list)
   {
      values1.push_back(value);
   }
   EXPECT_EQ(values1, std::vector<int>({4, 3, 2, 1}));

   EXPECT_TRUE(list.removeAll(2));
   std::vector<int> values2;
   for (const auto& value : list)
   {
      values2.push_back(value);
   }
   EXPECT_EQ(values2, std::vector<int>({4, 3, 1}));
}

}  // namespace
}  // namespace pad::framework::infrastructure::utilities
