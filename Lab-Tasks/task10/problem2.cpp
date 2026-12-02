
#include <iostream>
using namespace std;

struct Node
{
    int orderNumber;
    Node *next;

    Node() : orderNumber(0), next(nullptr) {}

    Node(int orderNumber) : orderNumber(orderNumber), next(nullptr) {}
};

class Queue
{
private:
    Node *front;
    Node *rear;

public:
    Queue() : front(nullptr), rear(nullptr) {}

    void enqueue(int orderNumber)
    {
        Node *newNode = new Node(orderNumber);

        if (front == nullptr)
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }

        cout << "Order " << orderNumber << " added.\n";
    }

    void dequeue()
    {
        if (front == nullptr)
        {
            cout << "Queue Underflow! No pending orders.\n";
            return;
        }

        Node *temp = front;

        cout << "Order " << temp->orderNumber << " prepared.\n";

        front = front->next;

        if (front == nullptr)
        {
            rear = nullptr;
        }

        delete temp;
    }

    void display()
    {
        if (front == nullptr)
        {
            cout << "No pending orders.\n";
            return;
        }

        Node *currentNode = front;

        cout << "Pending Orders: ";

        while (currentNode != nullptr)
        {
            cout << currentNode->orderNumber << " ";
            currentNode = currentNode->next;
        }

        cout << endl;
    }

    void peek()
    {
        if (front == nullptr)
        {
            cout << "Queue is empty.\n";
            return;
        }

        cout << "Next Order to Prepare: "
             << front->orderNumber << endl;
    }

    ~Queue()
    {
        while (front != nullptr)
        {
            Node *temp = front;
            front = front->next;
            delete temp;
        }

        rear = nullptr;
    }
};

int main()
{
    Queue restaurantQueue;

    // Insert five orders
    restaurantQueue.enqueue(201);
    restaurantQueue.enqueue(202);
    restaurantQueue.enqueue(203);
    restaurantQueue.enqueue(204);
    restaurantQueue.enqueue(205);

    // Display pending orders
    restaurantQueue.display();

    // Prepare two orders
    restaurantQueue.dequeue();
    restaurantQueue.dequeue();

    // Insert two new orders
    restaurantQueue.enqueue(206);
    restaurantQueue.enqueue(207);

    // Display updated queue
    restaurantQueue.display();

    // Display next order
    restaurantQueue.peek();

    return 0;
}
