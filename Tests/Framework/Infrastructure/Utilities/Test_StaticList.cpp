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

}  // namespace
}  // namespace pad::framework::infrastructure::utilities
