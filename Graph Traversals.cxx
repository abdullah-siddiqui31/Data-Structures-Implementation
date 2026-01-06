/*********************************/
/********Graph Traversals********/
/*********************************/

#include <iostream>
using namespace std;

class SNode
{
  public:
    int data;
    SNode *next;
};

class Stack
{
  public:
    SNode *top;

    Stack()
    {
        top = NULL;
    }

    void push(int d)
    {
        SNode *newNode = new SNode();
        newNode->data = d;
        newNode->next = top;
        top = newNode;
    }

    int pop()
    {
        if (top == NULL)
            return -1;
        SNode *temp = top;
        top = top->next;
        int t = temp->data;
        delete temp;
        return t;
    }

    bool isEmpty()
    {
        return (top == NULL);
    }

    int peek()
    {
        return top->data;
    }

    void PrintStack()
    {
        SNode *temp = top;
        if (top == NULL)
            return;
        while (temp)
        {
            cout << temp->data << "--->";
            temp = temp->next;
        }
        cout << endl;
    }
};

class QNode
{
  public:
    int data;
    QNode *next;
};
class Queue
{
  public:
    QNode *front, *rear;
    Queue()
    {
        front = rear = NULL;
    }
    void Enqueue(int d)
    {
        QNode *newNode = new QNode();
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
    int Dequeue()
    {
        if (front == NULL)
            return -1;
        QNode *temp = front;
        front = front->next;
        int retval = temp->data;
        delete temp;
        if (front == NULL)
            rear = NULL;
        return retval;
    }
    bool isEmpty()
    {
        if (front == NULL)
            return 1;
        return 0;
    }
    void PrintQueue()
    {
        QNode *temp = front;
        if (front == NULL)
            return;
        while (temp)
        {
            cout << temp->data << "--->";
            temp = temp->next;
        }
        cout << endl;
    }
};

class Node
{
  public:
    int data;
    Node *next;
};

class Graph
{
  public:
    Node *arr;
    int size;

    Graph(int s)
    {
        size = s;
        arr = new Node[size];
        for (int i = 0; i < size; i++)
            arr[i].next = NULL;
    }

    void insert(int data, int key)
    {
        int index = data;
        index--;
        Node *temp = new Node();
        temp->data = key;
        temp->next = arr[index].next;
        arr[index].next = temp;
    }

    void RemoveEdge(int d, int key)
    {
        int index = d;
        index--;
        Node *temp = arr[index].next;
        Node *prev = NULL;
        while (temp)
        {
            if (temp->data == key)
            {
                if (prev == NULL)
                {
                    arr[index].next = temp->next;
                    delete temp;
                    temp = arr[index].next;
                }
                else
                {
                    prev->next = temp->next;
                    delete temp;
                    temp = prev->next;
                }
                continue;
            }
            prev = temp;
            temp = temp->next;
        }
    }

    int search(int data)
    {
        int index = data;
        index--;
        Node *temp = arr[index].next;

        while (temp)
        {
            if (temp->data == data)
            {
                return temp->data;
            }
            temp = temp->next;
        }
    }

    void BFStraversal(int d)
    {
        Queue q;
        q.Enqueue(d - 1);
        int *visited = new int[size], x = 0;
        visited[x++] = d - 1;

        while (!q.isEmpty())
        {
            int i = q.Dequeue();
            cout << i + 1 << "  ";
            Node *temp = arr[i].next;
            while (temp)
            {
                bool pro = 1;
                for (int j = 0; j < x; j++)
                {
                    if (temp->data - 1 == visited[j])
                        pro = 0;
                }
                if (pro)
                {
                    q.Enqueue(temp->data - 1);
                    visited[x] = temp->data - 1;
                    x++;
                }
                temp = temp->next;
            }
        }
        delete[]visited;
    }

    void Display()
    {
        for (int i = 0; i < size; i++)
        {
            Node *temp = arr[i].next;
            cout << i + 1 << " : ";
            while (temp)
            {
                cout << temp->data << "--->";
                temp = temp->next;
            }
            cout << endl;
        }
    }

    void DFStraversal(int d)
    {
        Stack s;
        s.push(d - 1);
        int *visited = new int[size];
        int x = 1;
        visited[0] = d - 1;

        while (!s.isEmpty())
        {
            int a = s.peek();
            Node *temp = arr[a].next;
            while (temp)
            {
                bool pro = 1;
                int y = temp->data - 1;
                for (int i = 0; i < x; i++)
                    if (visited[i] == y)
                        pro = 0;
                if (pro)
                {
                    s.push(y);
                    visited[x]= y;
                    x++;
                    break;
                }
                temp = temp->next;
            }
            if (temp == NULL){
                cout<<s.pop()<<"  ";}
        }
        delete[] visited;
    }
};

int main(int argc, char *argv[])
{
    Graph h(4);
    h.insert(1, 2);
    h.insert(1, 3);
    h.insert(1, 4);
    h.insert(2, 1);
    h.insert(2, 3);
    h.insert(2, 4);
    h.insert(3, 1);
    h.insert(3, 2);
    h.insert(4, 1);
    h.insert(4, 2);
    h.Display();
    cout << endl
         << endl;
    h.BFStraversal(1);
}