#include <iostream>
using namespace std;

class Node
{
  public:
    int data;
    Node *next;
};

class Hash
{
  public:
    Node *arr;
    int size;

    Hash(int s)
    {
        size = s;
        arr = new Node[size];
        for (int i = 0; i < size; i++)
            arr[i].next = NULL;
    }

    int hashFunction(int data)
    {
        return data % size;
    }

    void insert(int data)
    {
        int index = hashFunction(data);
        Node *temp = new Node();
        temp->data = data;
        temp->next = arr[index].next;
        arr[index].next = temp;
    }

    void Delete(int d)
    {
        int index = hashFunction(d);
        Node *temp = arr[index].next;
        Node *prev = NULL;
        while (temp)
        {
            if (temp->data == d)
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
    
    int search(int data){
        int index= hashFunction(data);
        Node* temp= arr[index].next;
        
        while(temp){
            if(temp->data == data){
                return temp->data;
            }
            temp= temp->next;
        }
    }

    void Display()
    {
        for (int i = 0; i < size; i++)
        {
            Node *temp = arr[i].next;
            cout << i << " : ";
            while (temp)
            {
                cout << temp->data << "--->";
                temp = temp->next;
            }
            cout << endl;
        }
    }
};

int main(int argc, char *argv[])
{
    Hash h(3);
    h.insert(1);
    h.insert(3);
    h.insert(5);
    h.insert(1);
    h.insert(0);
    h.insert(2);
    h.insert(1);
    h.insert(3);
    h.insert(5);
    h.Display();
}