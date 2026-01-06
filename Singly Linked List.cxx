#include <iostream>
using namespace std;

class Node
{
  public:
    int data;
    Node *next;
};

class SinglyLinkedList
{
  public:
    Node *head;
    SinglyLinkedList()
    {
        head = NULL;
    }

    void Insert(int d, int index)
    {
        Node *newNode = new Node();
        newNode->data = d;
        newNode->next = NULL;
        if (head == NULL || index == 0)
        {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node *temp = head;
        while (temp->next && index > 1)
        {
            temp = temp->next;
            index--;
        }
        if (index > 1 && temp->next == NULL)
            return;
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void Delete(int d)
    {
        Node *temp = head;
        if (temp->data == d)
        {
            head = head->next;
            delete temp;
            return;
        }
        while (temp->next && temp->next->data != d)
        {
            temp = temp->next;
        }
        if (temp->next == NULL)
            return;
        Node *delTemp = temp->next;
        temp->next = temp->next->next;
        delete delTemp;
    }

    void PrintList()
    {
        Node *temp = head;
        while (temp)
        {
            cout << temp->data << "--->";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main(int argc, char *argv[])
{
    SinglyLinkedList sll;
    sll.Insert(1, 0);
    sll.Insert(2, 1);
    sll.Insert(3, 2);
    sll.Insert(4, 0);
    sll.Insert(5, 1);
    sll.Insert(65, 5);
    sll.Delete(65);
    sll.Delete(4);
    sll.PrintList();
}