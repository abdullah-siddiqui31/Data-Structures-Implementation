#include <iostream>
using namespace std;

class Node
{
  public:
    int data;
    Node *next;
};
class Queue
{
  public:
    Node *front, *rear;
    Queue()
    {
        front = rear = NULL;
    }
    void Enqueue(int d)
    {
        Node *newNode = new Node();
        newNode->data = d;
        newNode->next = NULL;
        if (rear == NULL)
        {
            rear = newNode;
            front = rear;
            return;
        }
        rear->next = newNode;
        rear = rear->next;
    }
    void Dequeue()
    {
        if (front == NULL)
            return;
         Node*temp=front;
        front=front->next;
        delete temp;
        if(front==NULL)
        rear=NULL;
    }
    void PrintQueue()
    {
        Node *temp = front;
        if(front==NULL)
        return;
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
    Queue q;
    q.Enqueue(1);
    q.Enqueue(2);
    q.Enqueue(3);
    q.PrintQueue();
    q.Dequeue();
    q.Dequeue();
    q.Dequeue();
    q.Enqueue(9);
    q.PrintQueue();
}