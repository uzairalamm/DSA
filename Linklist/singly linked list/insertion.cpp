#include <iostream>
using namespace std;
// This code is like a basic understanding of how linked list works and how to insert nodes in a linked list
// struct Node
// {
//     int data{};
//     Node *next;
// };
// Node *head = NULL;

// int main()
// {
//     // Creating Nodes
//     Node *firstNode = new Node;
//     Node *secondNode = new Node;
//     Node *thirdNode = new Node;

//     // Assigning Data To Nodes
//     firstNode->data = 10;
//     secondNode->data = 20;
//     thirdNode->data = 30;

//     // Linking Nodes
//     firstNode->next = secondNode;
//     secondNode->next = thirdNode;
//     thirdNode->next = NULL;

//     // Pointing Head to First Node
//     head = firstNode;

//     // Print Node Data through Loop
//     Node *currentNode = head; // starting from head
//     while (currentNode != NULL)
//     {
//         cout << currentNode->data << " ";
//         currentNode = currentNode->next;
//     }
//     cout << endl;

//     // inserting Node at first
//     Node *newNode = new Node;
//     newNode->data = 5;
//     newNode->next = head;
//     head = newNode;

//     currentNode = head; // doing this so linked list can be printed from head(starting point)
//     while (currentNode->next != NULL)
//     {
//         cout << currentNode->data << " ";
//         currentNode = currentNode->next;
//     }
//     cout << currentNode->data;
//     cout << endl;

//     // Inserting At Last (As a NOOB........Maybe)
//     newNode = new Node;
//     newNode->data = 40;
//     newNode->next = NULL;
//     currentNode->next = newNode;

//     currentNode = head;
//     while (currentNode != NULL)
//     {
//         cout << currentNode->data << " ";
//         currentNode = currentNode->next;
//     }
//     cout << endl;

//     // Inserting anywhere in the List (As a NOOB........)
//     newNode = new Node;
//     newNode->data = 15; // gonna insert in after 10
//     currentNode = head; // start from head
//     while (currentNode->data != 10)
//     {
//         currentNode = currentNode->next;
//     }
//     newNode->next = currentNode->next;
//     currentNode->next = newNode;

//     currentNode = head;
//     while (currentNode != NULL)
//     {
//         cout << currentNode->data << " ";
//         currentNode = currentNode->next;
//     }

//     return 0;
// }

// -----------------------------------------------------------------------------------------------------------------
// Now Lets create a proper Linked list class....
// this is just a basic way to create a linked list class and insert nodes in it..
// struct Node
// {
//     string productID;
//     Node *next;
//     Node() : productID(""), next(nullptr) {}
//     Node(const string &id) : productID(id), next(nullptr) {}
// };

// class LinkedList
// {
//     Node *head;

// public:
//     LinkedList() : head(nullptr) {}

//     void insertAtBeginning(const string &id)
//     {
//         Node *newNode = new Node(id);
//         newNode->next = head;
//         head = newNode;
//     }

//     void insertAtEnd(const string &id)
//     {
//         Node *newNode = new Node(id);
//         if (head == nullptr)
//         {
//             head = newNode;
//             return;
//         }

//         Node *current = head;
//         while (current->next != nullptr)
//         {
//             current = current->next;
//         }
//         current->next = newNode;
//     }

//     void traversal()
//     {
//         Node *currentNode = head;
//         while (currentNode != nullptr)
//         {
//             cout << currentNode->productID << " ";
//             currentNode = currentNode->next;
//         }
//         cout << endl;
//     }
// };

// int main()
// {
//     LinkedList list;
//     list.insertAtEnd("O101");
//     list.insertAtEnd("O102");
//     list.traversal();
//     list.insertAtBeginning("O100");
//     list.traversal();
// }

// -----------------------------------------------------------------------------------------------------------------
// A better way is to create tail pointer in linked list class so we donot have to traverse the whole list again and again to insert at the end
struct Node
{
    string productID;
    Node *next;
    Node() : productID(""), next(nullptr) {}
    Node(const string &id) : productID(id), next(nullptr) {}
};

class LinkedList
{
    Node *head;
    Node *tail;

public:
    LinkedList() : head(nullptr), tail(nullptr) {}
    void insertAtBeginning(const string &id)
    {
        Node *newNode = new Node(id);
        newNode->next = head;
        head = newNode;

        if (tail == nullptr)
            tail = newNode;
    }
    void insertBefore(const string &targetID, const string &id)
    {
        Node *currentNode = head;
        Node *previousNode = nullptr;
        while (currentNode != nullptr && currentNode->productID != targetID)
        {
            previousNode = currentNode;
            currentNode = currentNode->next;
        }

        if (currentNode == nullptr)
            return;

        if (previousNode == nullptr)
        {
            insertAtBeginning(id);
            return;
        }

        Node *newNode = new Node(id);
        newNode->next = previousNode->next;
        previousNode->next = newNode;
    }

    void insertAfter(const string &targetID, const string &id)
    {
        Node *currentNode = head;
        while (currentNode != nullptr && currentNode->productID != targetID)
            currentNode = currentNode->next;

        if (currentNode == nullptr)
        {
            cout << "Invalid Target!\n";
            return;
        }

        Node *newNode = new Node(id);
        newNode->next = currentNode->next;
        currentNode->next = newNode;

        if (tail == currentNode)
            tail = newNode;
    }

    void insertAtEnd(const string &id)
    {
        Node *newNode = new Node(id);

        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
            return;
        }

        tail->next = newNode;
        tail = newNode;
    }

    void insertAtPosition(const string &id, int pos)
    {
        if (pos < 1)
        {
            cout << "Invalid Position\n";
            return;
        }
        if (pos == 1)
        {
            insertAtBeginning(id);
            return;
        }

        Node *newNode = new Node(id);
        Node *currentNode = head;

        for (int i = 1; i < pos - 1; i++)
        {
            currentNode = currentNode->next;
            if (currentNode == nullptr)
            {
                cout << "Invalid Position\n";
                return;
            }
        }
        newNode->next = currentNode->next;
        currentNode->next = newNode;

        if (tail == currentNode)
            tail = newNode;
    }

    void traversal()
    {
        Node *currentNode = head;
        while (currentNode != nullptr)
        {
            cout << currentNode->productID << " ";
            currentNode = currentNode->next;
        }
        cout << endl;
    }
    friend void bubbleSort(LinkedList &List);
    friend void selectionSort(LinkedList &List);
    friend void insertionSort(LinkedList &List);
};

void bubbleSort(LinkedList &List)
{
    if (List.head == nullptr || List.head->next == nullptr)
        return;

    int count = 0;
    Node *currentNode = List.head;
    while (currentNode != nullptr)
    {
        count++;
        currentNode = currentNode->next;
    }

    for (int i = 0; i < count - 1; i++)
    {
        Node *currentNode = List.head;
        Node *nextNode = currentNode->next;

        for (int j = 0; j < count - 1 - i; j++)
        {
            if (currentNode->productID > nextNode->productID)
                swap(currentNode->productID, nextNode->productID);

            currentNode = nextNode;
            nextNode = nextNode->next;
        }
    }
}

void selectionSort(LinkedList &List)
{
    if (List.head == nullptr || List.head->next == nullptr)
        return;

    Node *curentNode = List.head;
    while (curentNode != nullptr)
    {

        Node *minNode = curentNode;
        Node *nextNode = curentNode->next;
        while (nextNode != nullptr)
        {
            if (minNode->productID > nextNode->productID)
                minNode = nextNode;
            nextNode = nextNode->next;
        }
        if (minNode != curentNode)
            swap(minNode->productID, curentNode->productID);
        curentNode = curentNode->next;
    }
}

void insertionSort(LinkedList &List)
{
    if (List.head == nullptr || List.head->next == nullptr)
        return;

    Node *sorted = nullptr;
    Node *currentNode = List.head;

    while (currentNode != nullptr)
    {
        Node *nextNode = currentNode->next;

        if (sorted == nullptr || sorted->productID >= currentNode->productID)
        {
            currentNode->next = sorted;
            sorted = currentNode;
        }
        else
        {
            Node *temp = sorted;
            while (temp->next != nullptr && temp->next->productID < currentNode->productID)
                temp = temp->next;

            currentNode->next = temp->next;
            temp->next = currentNode;
        }

        currentNode = nextNode;
    }

    List.head = sorted;
}

int main()
{
    LinkedList list;
    list.insertAtEnd("O101");
    list.insertAtEnd("O102");
    list.traversal();
    list.insertAtBeginning("O100");
    list.insertBefore("O101", "O105");
    list.insertAfter("O101", "O106");
    bubbleSort(list);
    list.traversal();
}
