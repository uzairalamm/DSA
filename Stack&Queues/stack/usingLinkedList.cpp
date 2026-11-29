#include <iostream>
#include <stdexcept>
using namespace std;

struct Node
{
    int data;
    Node *next;
    Node() : data(0), next(nullptr) {}
    Node(int data) : data(data), next(nullptr) {}
};

class Stack
{
    Node *top;

public:
    Stack() : top(nullptr) {}
    void pushElement(int value)
    {
        Node *newNode = new Node(value);
        newNode->next = top;
        top = newNode;
    }
    void popElement()
    {
        if (top == nullptr)
        {
            cout << "Stack is Empty\n";
            return;
        }
        Node *nodeToDel = top;
        top = top->next;
        delete nodeToDel;
    }
    bool isEmpty() const { return top == nullptr; }

    int peek() const
    {
        if (isEmpty())
        {
            cout << "Stack is empty!" << endl;
            return -1;
        }

        return top->data;
    }
    int sizeofStack() const
    {
        int count = 0;
        if (top == nullptr)
            return 0;
        Node *current = top;

        while (current != nullptr)
        {
            current = current->next;
            count++;
        }
        return count;
    }
    void clear()
    {
        if (top == nullptr)
        {
            cout << "Stack is already Empty\n";
            return;
        }

        while (top != nullptr)
        {
            Node *current = top;
            top = top->next;
            delete current;
        }
    }

    void search(int value) const
    {
        if (top == nullptr)
        {
            cout << "Stack is Empty, So value not found\n";
            return;
        }
        int count = 0;
        Node *current = top;
        while (current->data != value)
        {
            current = current->next;
            if (current == nullptr)
            {
                cout << "Value Not Found\n";
                return;
            }
            count++;
        }
        cout << value << " Found in Stack\n";
        cout << "Found at position " << count << endl;
    }
    int getMinimum() const
    {

        int smallest = INT_MAX;
        Node *current = top;
        while (current != nullptr)
        {
            if (current->data < smallest)
                smallest = current->data;
            current = current->next;
        }
        return smallest;
    }

    void display() const
    {
        if (isEmpty())
        {
            cout << "Stack is empty!" << endl;
            return;
        }

        Node *currentNode = top;

        cout << "Stack elements:" << endl;

        while (currentNode != nullptr)
        {
            cout << currentNode->data << " ";

            currentNode = currentNode->next;
        }
        cout << endl;
    }
    ~Stack()
    {
        while (top != nullptr)
        {
            Node *nodeToDel = top;

            top = top->next;

            delete nodeToDel;
        }
    }
};
int main()
{
    Stack myStack;
    myStack.search(50);
    myStack.pushElement(10);
    myStack.pushElement(20);
    myStack.pushElement(30);
    myStack.pushElement(40);
    cout << myStack.sizeofStack() << endl;
    cout << myStack.getMinimum() << endl;
    myStack.search(40);
    myStack.display();

    cout << "Top element: " << myStack.peek() << endl;

    myStack.popElement();

    cout << "After pop:" << endl;

    myStack.display();

    return 0;
}