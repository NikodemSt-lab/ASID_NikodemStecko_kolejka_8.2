#include <cassert>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

#include "myqueue.hpp"

int main()
{
    MyQueue<int> empty;

    assert(empty.empty());
    assert(empty.size() == 0);

    MyQueue<int> empty_copy(empty);
    assert(empty_copy.empty() && empty_copy.size() == 0);

    MyQueue<int> empty_moved(std::move(empty));
    assert(empty_moved.empty() && empty.empty());

    empty_moved.push(42);
    assert(empty_moved.size() == 1 && empty_moved.front() == 42 && empty_moved.back() == 42);

    MyQueue<int> queue;

    for (int item : {1, 2, 3, 5, 7})
    {
        queue.push(item);
    }

    assert(!queue.empty() && queue.size() == 5);
    assert(queue.front() == 1 && queue.back() == 7);

    queue.front() = 11;
    queue.back() = 77;
    assert(queue.front() == 11 && queue.back() == 77);

    std::ostringstream output;
    std::streambuf* old = std::cout.rdbuf(output.rdbuf());

    queue.display();
    std::cout.rdbuf(old);
    assert(output.str() == "11 2 3 5 77 \n");

    MyQueue<int> copy(queue);
    copy.front() = 111;
    copy.back() = 777;

    assert(queue.front() == 11 && queue.back() == 77);
    assert(copy.front() == 111 && copy.back() == 777);
    copy.pop();
    assert(copy.front() == 2 && copy.size() == 4 && queue.size() == 5);

    MyQueue<int> assigned;
    assigned.push(99);
    MyQueue<int>& result = (assigned = queue);

    assert(&result == &assigned && assigned.size() == 5);
    assigned = assigned;
    assert(assigned.front() == 11 && assigned.back() == 77 && assigned.size() == 5);

    for (int item : {11, 2, 3, 5, 77})
    {
        assert(queue.front() == item);
        queue.pop();
    }

    assert(queue.empty() && queue.size() == 0);
    assert(assigned.front() == 11 && assigned.back() == 77 && assigned.size() == 5);

    queue.push(5);
    assert(queue.front() == 5 && queue.back() == 5 && queue.size() == 1);
    queue.push(6);
    assert(queue.front() == 5 && queue.back() == 6 && queue.size() == 2);

    queue.clear();
    assert(queue.empty() && queue.size() == 0);
    queue.clear();

    queue.push(7);
    assert(queue.front() == 7 && queue.back() == 7 && queue.size() == 1);

    MyQueue<int> single;
    single.push(10);

    assert(single.size() == 1 && single.front() == 10 && single.back() == 10);

    single.pop();

    assert(single.empty() && single.size() == 0);

    single.push(20);
    assert(single.size() == 1 && single.front() == 20 && single.back() == 20);

    MyQueue<std::string> words;
    std::string word = "kot";

    words.push(word);
    words.push(std::string("pies"));

    assert(words.size() == 2 && words.front() == "kot" && words.back() == "pies");
    assert(word == "kot");

    MyQueue<std::string> moved(std::move(words));
    assert(moved.size() == 2 && moved.front() == "kot" && moved.back() == "pies");
    assert(words.empty() && words.size() == 0);

    words.push("wilk");
    assert(words.size() == 1 && words.front() == "wilk" && words.back() == "wilk");

    moved.pop();
    assert(moved.front() == "pies" && moved.back() == "pies");

    MyQueue<std::string> move_assigned;

    move_assigned.push("lis");
    move_assigned = std::move(moved);

    assert(move_assigned.size() == 1 && move_assigned.front() == "pies" && move_assigned.back() == "pies");
    assert(moved.empty() && moved.size() == 0);

    move_assigned.push("mis");
    assert(move_assigned.size() == 2 && move_assigned.front() == "pies" && move_assigned.back() == "mis");

    std::cout << "Wszystkie testy zakonczone sukcesem\n";
}
