#ifndef _LIBSPINE_CIRC_BUF_H
#define _LIBSPINE_CIRC_BUF_H

#include <array>
#include <algorithm>

#include "SpineMath.h"
#include "Utility.h"

#ifdef __XINC2__
#include <__Macros.h>
#else
#include <atomic>
#endif

// FIFO buffer that is very similar to standard libraries' queue classes.
// NOT thread-safe, unless exactly one thread pushes, and exactly one thread
// pops, and IsCrossThread is true.
template <typename T, std::size_t Len, bool IsCrossThread>
class GenericCircularBuffer
{
private:
  static constexpr const std::size_t true_Len = Len+1;
  using ArrTy = std::array<T, true_Len>;
  using IndTy = Math::ModulusUInt<std::size_t, true_Len>;

  class Iterator : public std::iterator<std::bidirectional_iterator_tag, T>
  {
    friend class GenericCircularBuffer;
  public:
    constexpr Iterator(IndTy index, ArrTy& buf) :
      buf_{buf}, index_{index}
    {}

    T& operator*() { return this->buf_[this->index_]; }
    T const & operator*() const { return this->buf_[this->index_]; }

    Iterator& operator++()
    {
      ++this->index_;
      return *this;
    }

    Iterator operator++(int)
    {
      Iterator curr = *this;
      ++(*this);
      return curr;
    }

    Iterator& operator--()
    {
      --this->index_;
      return *this;
    }

    Iterator operator--(int)
    {
      Iterator curr = *this;
      --(*this);
      return curr;
    }

    bool operator==(Iterator const & other) const
    {
      return &this->buf_[this->index_] == &other.buf_[other.index_];
    }

    bool operator!=(Iterator const & other) const
    {
      return !(*this == other);
    }

  private:
    ArrTy& buf_;
    IndTy index_;
  };

public:
  using value_type = T;

  constexpr GenericCircularBuffer() :
    head_{std::integral_constant<std::size_t, 0>{}},
    tail_{std::integral_constant<std::size_t, 0>{}}
  {}

  // Copy a value to the head of the buffer, if there is room.
  // Returns true if the value was successfully pushed into the buffer.
  // Returns false if the buffer was full.
  bool push_back(T&& datum)
  {
    return this->PushImpl(datum);
  }

  bool push_back(T const & datum)
  {
    return this->PushImpl(datum);
  }

  bool push_back() { // Used in conjunction with Peek() to "push" something already on the stack
    if (this->full()) {
      return false;
    }
    MaybeFenceValue(this->head_);
    auto local = this->head_;
    this->head_ = ++local;
    return true;
  }

  // Construct a new value at the head of the buffer, if there is room.
  // Returns true if the value was successfully pushed into the buffer.
  // Returns false if the buffer was full.
  template <class... Args>
  bool emplace_back(Args&&... args)
  {
    return this->PushImpl(T{std::forward<Args>(args)...});
  }


  // Removes the front element from the buffer. Undefined behaviour occurs if
  // the buffer is empty when this function is called.
  void pop_front()
  {
    MaybeFenceValue(this->tail_);
    ++this->tail_;
  }


  // Only thread-safe if called from the writer.
  void clear()
  {
    this->FlushFromWriter();
  }


  Iterator begin()
  {
    return {this->tail_, this->buf_};
  }

  Iterator const begin() const
  {
    return {this->tail_, this->buf_};
  }

  Iterator const cbegin() const
  {
    return {this->tail_, this->buf_};
  }

  Iterator end()
  {
    return {this->head_, this->buf_};
  }

  Iterator const end() const
  {
    return {this->head_, this->buf_};
  }

  Iterator const cend() const
  {
    return {this->head_, this->buf_};
  }


  std::reverse_iterator<Iterator> rbegin()
  {
    auto local = this->head_;
    return {Iterator{--local, this->buf_}};
  }

  std::reverse_iterator<Iterator> const rbegin() const
  {
    auto local = this->head_;
    return {Iterator{--local, this->buf_}};
  }

  std::reverse_iterator<Iterator> const crbegin() const
  {
    auto local = this->head_;
    return {Iterator{--local, this->buf_}};
  }

  std::reverse_iterator<Iterator> rend()
  {
    auto local = this->tail_;
    return {Iterator{--local, this->buf_}};
  }

  std::reverse_iterator<Iterator> const rend() const
  {
    auto local = this->tail_;
    return {Iterator{--local, this->buf_}};
  }

  std::reverse_iterator<Iterator> const crend() const
  {
    auto local = this->tail_;
    return {Iterator{--local, this->buf_}};
  }


  T& front()
  {
    return this->buf_[this->tail_];
  }

  T const & front() const
  {
    return this->buf_[this->tail_];
  }


  T& back()
  {
    auto local = this->head_;
    return this->buf_[--local];
  }

  T const & back() const
  {
    auto local = this->head_;
    return this->buf_[--local];
  }

  T& peek() {
    MaybeFenceValue(this->head_);
    auto local = this->head_;
    return this->buf_[++local];
  }


  bool empty() const
  {
    MaybeFenceValue(this->head_);
    MaybeFenceValue(this->tail_);
    return this->head_ == this->tail_;
  }

  bool full() const
  {
    MaybeFenceValue(this->head_);
    MaybeFenceValue(this->tail_);
    auto local = this->tail_;
    return this->head_ == --local;
  }


  // Returns the current number of elements in the buffer.
  std::size_t size() const
  {
    MaybeFenceValue(this->head_);
    MaybeFenceValue(this->tail_);
    return this->head_ - this->tail_;
  }

  // Returns the number of elements which can still be pushed to the buffer
  // without popping.
  std::size_t remaining_size() const
  {
    return capacity() - this->size();
  }


  template <class... Args>
  bool Push(Args&&... args)
  {
    return this->emplace_back(std::forward<Args>(args)...);
  }

  bool Push(T const & datum)
  {
    return this->push_back(datum);
  }

  bool Push(T&& datum)
  {
    return this->push_back(datum);
  }


  T& Front()
  {
    return this->front();
  }

  T const & Front() const
  {
    return this->front();
  }

  T& Peek()
  {
    return this->peek();
  }


  T Pop()
  {
    T value = this->front();
    this->pop_front();
    return value;
  }


  bool HasData() const
  {
    return !this->empty();
  }

  bool IsFull() const
  {
    return this->full();
  }


  void FlushFromReader()
  {
    this->tail_ = this->head_;
  }

  void FlushFromWriter()
  {
    this->head_ = this->tail_;
  }


  // Unsafe; will not check pos at all, just like the std lib.
  // Can only be invoked from the reader.
  Iterator erase(Iterator const pos)
  {
    auto move_end = pos; ++move_end;
    std::move_backward(this->begin(), pos, move_end);
    this->pop_front();
    return move_end;
  }

  // Unsafe; will not check first and last at all, just like the std lib.
  // Can only be invoked from the reader.
  Iterator erase(Iterator const first, Iterator const last)
  {
    auto const dist = last.index_ - first.index_;
    auto move_end = first;
    move_end.index_ += dist;
    std::move_backward(this->begin(), first, move_end);
    MaybeFenceValue(this->tail_);
    this->tail_ += dist;
    return move_end;
  }


  static constexpr std::size_t capacity() { return Len; }


private:
  bool PushImpl(T const & in)
  {
    if (this->full()) {
      return false;
    }
    MaybeFenceValue(this->head_);
    auto local = this->head_;
    this->buf_[local] = in;
    this->head_ = ++local;
    return true;
  }

  template <typename U>
  static void MaybeFenceValue(U& v)
  {
    if (IsCrossThread) {
      MEM_FENCE(v);
    }
  }

  ArrTy buf_;
  IndTy head_, tail_;
};

template <typename T, std::size_t Len>
using CircularBuffer = GenericCircularBuffer<T, Len, false>;

template <typename T, std::size_t Len>
using CrossThreadCircularBuffer = GenericCircularBuffer<T, Len, true>;

#endif //_LIBSPINE_CIRC_BUF_H
