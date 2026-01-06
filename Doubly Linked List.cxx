#include <iostream>
using namespace std;

class Node
{
  public:
    int data;
    Node *next;
    Node *prev;
};

class DoublyLinkedList
{
  public:
    Node *head;
    DoublyLinkedList()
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
            if (head)
                head->prev = newNode;
            newNode->next = head;
            newNode->prev = NULL;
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
        if (temp->next)
            temp->next->prev = newNode;
        newNode->next = temp->next;
        newNode->prev = temp;
        temp->next = newNode;
    }

    void Delete(int d)
    {
        Node *temp = head;
        if (temp->data == d)
        {
            if (head->next)
                head->next->prev = NULL;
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
        if (temp->next)
            temp->next->prev = temp;
        delete delTemp;
    }

    void PrintList()
    {
        Node *temp = head;
        if (head == NULL)
            return;
        while (temp->next)
        {
            cout << temp->data << "--->";
            temp = temp->next;
        }
        cout << temp->data << endl;
        while (temp)
        {
            cout << temp->data << "--->";
            temp = temp->prev;
        }
        cout << endl;
    }
};

int main(int argc, char *argv[])
{
    DoublyLinkedList sll;
    sll.Insert(1, 0);
    sll.Insert(4, 0);
    sll.PrintList();
    sll.Delete(65);
    sll.Delete(4);
    sll.Delete(1);
    sll.PrintList();
}