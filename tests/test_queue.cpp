#include "queue.h"

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#define CHECK(condition) do { if (!(condition)) { \
    std::cerr << "Line " << __LINE__ << ": " << #condition << '\n'; \
    std::exit(EXIT_FAILURE); \
} } while (false)

static Customer customer(long when)
{
    Customer value;
    value.set(when);
    return value;
}

static void basic()
{
    Queue queue(2);
    Customer first = customer(10);
    Customer second = customer(20);
    Customer third = customer(30);
    Customer output;

    CHECK(queue.isempty());
    CHECK(!queue.isfull());
    CHECK(queue.queuecount() == 0);
    CHECK(!queue.dequeue(output));

    CHECK(queue.enqueue(first));
    CHECK(queue.enqueue(second));
    CHECK(queue.isfull());
    CHECK(queue.queuecount() == 2);
    CHECK(!queue.enqueue(third));

    CHECK(queue.dequeue(output) && output.when() == 10);
    CHECK(queue.dequeue(output) && output.when() == 20);
    CHECK(queue.isempty());
    CHECK(queue.queuecount() == 0);
    CHECK(!queue.dequeue(output));
}

static void zero_capacity()
{
    Queue queue(0);
    Customer value = customer(1);
    Customer output;

    CHECK(queue.isempty());
    CHECK(queue.isfull());
    CHECK(queue.queuecount() == 0);
    CHECK(!queue.enqueue(value));
    CHECK(!queue.dequeue(output));
}

static void negative_capacity()
{
    bool rejected = false;
    try {
        Queue queue(-1);
        (void)queue;
    } catch (const std::invalid_argument &) {
        rejected = true;
    }
    CHECK(rejected);
}

int main(int argc, char **argv)
{
    if (argc != 2) return EXIT_FAILURE;
    const std::string name(argv[1]);
    if (name == "basic") basic();
    else if (name == "zero-capacity") zero_capacity();
    else if (name == "negative-capacity") negative_capacity();
    else return EXIT_FAILURE;
    std::cout << name << ": passed\n";
}
