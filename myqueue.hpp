#ifndef MYQUEUE_HPP
#define MYQUEUE_HPP

#include <cassert>
#include <cstddef>
#include <forward_list>
#include <iostream>
#include <utility>

template <typename T>
class MyQueue
{
    std::forward_list<T> lst;
    typename std::forward_list<T>::iterator tail;
    std::size_t count;

public:
    MyQueue() : lst(), tail(lst.before_begin()), count(0)
    {
    }
    ~MyQueue() = default;

    MyQueue(const MyQueue& other) : lst(), tail(lst.before_begin()), count(0)
    {
        for (const T& item : other.lst)
        {
            push(item);
        }
    }
    MyQueue(MyQueue&& other)
        : lst(std::move(other.lst)),
          tail(lst.empty() ? lst.before_begin() : other.tail),
          count(other.count)
    {
        other.lst.clear();
        other.tail = other.lst.before_begin();
        other.count = 0;
    }

    MyQueue& operator=(const MyQueue& other)
    {
        if (this != &other)
        {
            clear();
            for (const T& item : other.lst)
            {
                push(item);
            }
        }
        return *this;
    }
    MyQueue& operator=(MyQueue&& other)
    {
        if (this != &other)
        {
            lst = std::move(other.lst);
            tail = lst.empty() ? lst.before_begin() : other.tail;
            count = other.count;

            other.lst.clear();
            other.tail = other.lst.before_begin();
            other.count = 0;
        }
        return *this;
    }

    bool empty() const
    {
        return count == 0;
    }

    std::size_t size() const
    {
        return count;
    }

    void push(const T& item)
    {
        tail = lst.insert_after(tail, item);
        ++count;
    }
    void push(T&& item)
    {
        tail = lst.insert_after(tail, std::move(item));
        ++count;
    }

    T& front()
    {
        assert(!empty());
        return lst.front();
    }
    T& back()
    {
        assert(!empty());
        return *tail;
    }

    void pop()
    {
        assert(!empty());
        lst.pop_front();
        --count;

        if (count == 0)
        {
            tail = lst.before_begin();
        }
    }

    void clear()
    {
        lst.clear();
        tail = lst.before_begin();
        count = 0;
    }

    void display() const
    {
        for (const T& item : lst)
        {
            std::cout << item << ' ';
        }
        std::cout << '\n';
    }
};

#endif
