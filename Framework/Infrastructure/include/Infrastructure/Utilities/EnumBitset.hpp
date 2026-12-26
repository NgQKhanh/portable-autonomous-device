#pragma once
#include <cstddef>
#include <cstdint>

namespace pad::framework::infrastructure::utilities {

template <typename Enum>
class EnumBitset
{
public:
   static constexpr std::size_t SIZE = static_cast<std::size_t>(Enum::COUNT);

   void set(Enum e)
   {
      m_words[word(e)] |= mask(e);
   }
   void reset(Enum e)
   {
      m_words[word(e)] &= ~mask(e);
   }
   bool isSet(Enum e) const
   {
      return (m_words[word(e)] & mask(e)) != 0U;
   }

   void clear()
   {
      for (auto& w : m_words)
      {
         w = 0U;
      }
   }

   bool any() const
   {
      for (auto w : m_words)
      {
         if (w != 0U)
         {
            return true;
         }
      }
      return false;
   }

   std::size_t count() const
   {
      std::size_t n = 0U;
      for (auto w : m_words)
      {
         while (w != 0U)
         {
            w &= (w - 1U);  // clears the lowest set bit
            ++n;
         }
      }
      return n;
   }

   template <typename Fn>
   void forEach(Fn fn) const
   {
      for (std::size_t i = 0U; i < SIZE; ++i)
      {
         const Enum e = static_cast<Enum>(i);
         if (isSet(e))
         {
            fn(e);
         }
      }
   }

private:
   static constexpr std::size_t BITS_PER_WORD = 32U;
   static constexpr std::size_t WORD_COUNT = (SIZE + BITS_PER_WORD - 1U) / BITS_PER_WORD;

   static constexpr std::size_t word(Enum e)
   {
      return static_cast<std::size_t>(e) / BITS_PER_WORD;
   }
   static constexpr uint32_t mask(Enum e)
   {
      return uint32_t{1U} << (static_cast<std::size_t>(e) % BITS_PER_WORD);
   }

   static_assert(SIZE > 0U, "Enum::COUNT must be > 0");

   uint32_t m_words[WORD_COUNT] = {};
};

}  // namespace pad::framework::infrastructure::utilities
