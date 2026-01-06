#include <iostream>
using namespace std;

class Node
{
  public:
    int data;
    Node *next;
    Node *prev;
};

class DoublyCircularLinkedList
{
  public:
    Node *head;
    Node *tail;
    DoublyCircularLinkedList()
    {
        head = NULL;
        tail = NULL;
    }

    void Insert(int d, int index)
    {
        Node *newNode = new Node();
        newNode->data = d;
        newNode->next = NULL;
        if (head == NULL || index == 0)
        {
            if (head)
            {
                newNode->next = head;
                newNode->prev = tail;
                newNode->next->prev = newNode;
                head = newNode;
                tail->next = head;
            }
            else
            {
                newNode->next = newNode;
                newNode->prev = newNode;
                head = newNode;
                tail = newNode;
            }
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
        if (temp->next != head)
        {
            temp->next->prev = newNode;
            newNode->next = temp->next;
        }
        else
        {
            head->prev = newNode;
            newNode->next = head;
            tail = newNode;
        }
        newNode->prev = temp;
        temp->next = newNode;
    }

    void Delete(int d)
    {
        Node *temp = head;
        if (temp->data == d)
        {
            if (head->next != head)
            {
                head->next->prev = tail;
                tail->next = head->next;
                head = head->next;
            }
            else
                head = NULL;
            delete temp;
            return;
        }
        while (temp->next != head && temp->next->data != d)
        {
            temp = temp->next;
        }
        if (temp->next == head)
            return;
        Node *delTemp = temp->next;
        temp->next = temp->next->next;
        temp->next->prev = temp;
        if (temp->next == head)
            tail = temp;
        delete delTemp;
    }

    void PrintList()
    {
        Node *temp = head;
        if (head == NULL)
            return;
        do
        {
            cout << temp->data << "--->";
            temp = temp->next;
        } while (temp != head);
    }
};

int main(int argc, char *argv[])
{
    DoublyCircularLinkedList sll;
    sll.Insert(2, 0);
    sll.Insert(3, 1);
    sll.Insert(4, 0);
    sll.Insert(65, 3);
    sll.Delete(4);
    sll.Delete(65);
    sll.Delete(2);
    sll.Delete(3);
    sll.PrintList();
}