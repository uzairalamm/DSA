
#include <iostream>
using namespace std;

class Queue
{
private:
    int arr[5];
    int front;
    int rear;
    int count;

public:
    Queue() : front(0), rear(-1), count(0) {}

    void enqueue(int token)
    {
        if (count == 5)
        {
            cout << "Queue Overflow! Queue is full.\n";
            return;
        }

        rear = (rear + 1) % 5;
        arr[rear] = token;
        count++;

        cout << "Customer " << token << " added.\n";
    }

    void dequeue()
    {
        if (count == 0)
        {
            cout << "Queue Underflow! Queue is empty.\n";
            return;
        }

        cout << "Customer " << arr[front] << " served.\n";

        front = (front + 1) % 5;
        count--;
    }

    void display()
    {
        if (count == 0)
        {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "Waiting Customers: ";

        for (int i = 0; i < count; i++)
        {
            cout << arr[(front + i) % 5] << " ";
        }

        cout << endl;
    }

    void peek()
    {
        if (count == 0)
        {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "Next Customer: " << arr[front] << endl;
    }
};

int main()
{
    Queue bankQueue;

    // Insert five customers
    bankQueue.enqueue(101);
    bankQueue.enqueue(102);
    bankQueue.enqueue(103);
    bankQueue.enqueue(104);
    bankQueue.enqueue(105);

    // Display queue
    bankQueue.display();

    // Serve two customers
    bankQueue.dequeue();
    bankQueue.dequeue();

    // Insert a new customer
    bankQueue.enqueue(106);

    // Display updated queue
    bankQueue.display();

    // Display next customer
    bankQueue.peek();

    return 0;
}
