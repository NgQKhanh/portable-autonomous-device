#pragma once

#include <cstdint>
#include <type_traits>

#include "Infrastructure/Utilities/Assert.hpp"

namespace pad::framework::infrastructure::utilities {

template <typename T, uint16_t Capacity>
class StaticList
{
   template <bool IsConst>
   class IteratorBase;

public:
   using Iterator = IteratorBase<false>;
   using ConstIterator = IteratorBase<true>;

   StaticList();
   bool push(const T& data);
   bool pop();
   bool remove(const T& value);
   bool removeAll(const T& value);
   bool has(const T& value) const;
   void clear();
   constexpr uint16_t capacity() const;
   uint16_t size() const;
   bool isEmpty() const;
   bool isFull() const;

   Iterator begin()
   {
      return Iterator(this, m_head);
   }
   Iterator end()
   {
      return Iterator(this, INVALID_INDEX);
   }
   ConstIterator begin() const
   {
      return ConstIterator(this, m_head);
   }
   ConstIterator end() const
   {
      return ConstIterator(this, INVALID_INDEX);
   }

private:
   static constexpr uint16_t INVALID_INDEX = 0xFFFF;
   static_assert(Capacity > 0 && Capacity < INVALID_INDEX, "Invalid capacity");

   bool isListValid() const;
   bool removeByValue(const T& value, bool removeAll);
   bool removeNode(uint16_t previous, uint16_t target);

   struct Node
   {
      T data{};
      uint16_t next{INVALID_INDEX};
   };

   template <bool IsConst>
   class IteratorBase
   {
   public:
      using Reference = std::conditional_t<IsConst, const T&, T&>;
      using Pointer = std::conditional_t<IsConst, const T*, T*>;
      using ListPtr = std::conditional_t<IsConst, const StaticList*, StaticList*>;

      IteratorBase() = default;
      IteratorBase(ListPtr list, uint16_t index) : m_list(list), m_index(index) {}

      Reference operator*() const
      {
         PAD_ASSERT_MSG(m_list != nullptr && m_index < Capacity, "Dereferencing invalid iterator");
         return m_list->m_nodes[m_index].data;
      }

      Pointer operator->() const
      {
         PAD_ASSERT_MSG(m_list != nullptr && m_index < Capacity, "Accessing invalid iterator");
         return &m_list->m_nodes[m_index].data;
      }

      IteratorBase& operator++()
      {
         PAD_ASSERT_MSG(m_list != nullptr && m_index < Capacity, "Incrementing invalid iterator");
         m_index = m_list->m_nodes[m_index].next;
         return *this;
      }

      bool operator==(const IteratorBase& other) const
      {
         return (m_list == other.m_list) && (m_index == other.m_index);
      }

      bool operator!=(const IteratorBase& other) const
      {
         return !(*this == other);
      }

   private:
      ListPtr m_list{nullptr};
      uint16_t m_index{INVALID_INDEX};
   };

   Node m_nodes[Capacity]{};
   uint16_t m_head{INVALID_INDEX};
   uint16_t m_free{0};
   uint16_t m_size{0};
};

template <typename T, uint16_t Capacity>
StaticList<T, Capacity>::StaticList()
{
   clear();
}

template <typename T, uint16_t Capacity>
void StaticList<T, Capacity>::clear()
{
   for (uint16_t i = 0; i < Capacity - 1; ++i)
   {
      m_nodes[i].next = i + 1;
   }
   m_nodes[Capacity - 1].next = INVALID_INDEX;

   m_head = INVALID_INDEX;
   m_free = 0;
   m_size = 0;
}

template <typename T, uint16_t Capacity>
constexpr uint16_t StaticList<T, Capacity>::capacity() const
{
   return Capacity;
}

template <typename T, uint16_t Capacity>
uint16_t StaticList<T, Capacity>::size() const
{
   return m_size;
}

template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::isFull() const
{
   return m_size >= Capacity;
}

template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::isEmpty() const
{
   return m_size == 0;
}

template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::isListValid() const
{
   if (m_head == m_free)
      return false;
   if ((m_head != INVALID_INDEX && m_head >= Capacity) || (m_free != INVALID_INDEX && m_free >= Capacity))
      return false;
   if (m_size > Capacity)
      return false;
   if (m_head == INVALID_INDEX && m_size != 0)
      return false;
   if (m_head != INVALID_INDEX && m_size == 0)
      return false;
   if (m_free == INVALID_INDEX && m_size != Capacity)
      return false;
   if (m_free != INVALID_INDEX && m_size == Capacity)
      return false;
   return true;
}

template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::push(const T& data)
{
   PAD_ASSERT_MSG(isListValid(), "List is in an invalid state");
   if (isFull())
      return false;

   uint16_t newNode = m_free;
   m_free = m_nodes[newNode].next;
   m_nodes[newNode].data = data;
   m_nodes[newNode].next = m_head;
   m_head = newNode;
   m_size++;

   return true;
}

template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::pop()
{
   return removeNode(INVALID_INDEX, m_head);
}

/**
 * @brief Unlink target node from the list.
 *
 * @param previous Index of the node preceding the target, or INVALID_INDEX if removing the head node.
 * @param target   Index of the node to remove. Must be a valid node linked after previous.
 * @return true if the node was successfully removed; false if the list is empty or any fault occurs.
 */
template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::removeNode(uint16_t previous, uint16_t target)
{
   PAD_ASSERT_MSG(isListValid(), "List is in an invalid state");
   if (isEmpty() || target >= Capacity)
      return false;

   if (previous == INVALID_INDEX)
   {
      if (m_head != target)
         return false;
      m_head = m_nodes[target].next;
   } else
   {
      if (previous >= Capacity || m_nodes[previous].next != target)
         return false;
      m_nodes[previous].next = m_nodes[target].next;
   }

   m_nodes[target].next = m_free;
   m_free = target;
   m_size--;

   return true;
}

template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::removeByValue(const T& value, bool removeAll)
{
   PAD_ASSERT_MSG(isListValid(), "List is in an invalid state");
   if (isEmpty())
      return false;

   bool found = false;
   uint16_t current = m_head;
   uint16_t previous = INVALID_INDEX;
   while (current != INVALID_INDEX)
   {
      if (m_nodes[current].data == value)
      {
         found = true;
         removeNode(previous, current);
         current = (previous == INVALID_INDEX) ? m_head : m_nodes[previous].next;
         if (!removeAll)
         {
            break;
         }
      } else
      {
         previous = current;
         current = m_nodes[current].next;
      }
   }
   return found;
}

/// @brief Removes the first occurrence of value from the list; returns true if removed.
template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::remove(const T& value)
{
   return removeByValue(value, false);
}

/// @brief Removes all occurrences of value from the list; returns true if at least one was removed.
template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::removeAll(const T& value)
{
   return removeByValue(value, true);
}

template <typename T, uint16_t Capacity>
bool StaticList<T, Capacity>::has(const T& value) const
{
   PAD_ASSERT_MSG(isListValid(), "List is in an invalid state");
   if (isEmpty())
      return false;

   uint16_t current = m_head;
   while (current != INVALID_INDEX)
   {
      if (m_nodes[current].data == value)
      {
         return true;
      }
      current = m_nodes[current].next;
   }
   return false;
}

}  // namespace pad::framework::infrastructure::utilities
