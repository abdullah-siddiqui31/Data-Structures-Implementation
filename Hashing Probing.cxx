//Hashing with Quadratic Probing Shifted
//to Linear Probing
//Quadratic Probing : (data + i * i) % size
//Linear Probing : (data + i) % size

#include <iostream>
using namespace std;

class Hash
{
  public:
    int *arr;
    int size;

    Hash(int s)
    {
        size = s;
        arr = new int[size];
        for (int i = 0; i < size; i++)
        {
            arr[i] = -1;
        }
    }

    void insert(int data)
    {
        int index = QuadraticHashFunction(data);
        if (index == -1)
        {
            cout << "Shifting to Linear Probing" << endl;
            index = LinearHashFunction(data);
            if (index == -1)
            {
                cout << "Hash Overflow!" << endl;
                return;
            }
        }
        arr[index] = data;
    }

    int LinearHashFunction(int data)
    {
        int index = 0, i = 1;
        int res = data % size;
        if (arr[res] == -1)
            return res;
        do
        {
            index = (data + i) % size;
            if (arr[index] == -1)
                return index;
            i++;
        } while (index != res);
        return -1;
    }

    int QuadraticHashFunction(int data)
    {
        int index = 0, i = 1;
        int res = data % size;
        if (arr[res] == -1)
            return res;
        do
        {
            index = (data + i * i) % size;
            if (arr[index] == -1)
                return index;
            i++;
        } while (index != res);
        return -1;
    }
    void display()
    {
        for (int i = 0; i < size; i++)
        {
            cout << arr[i] << endl;
        }
    }
};

int main(int argc, char *argv[])
{
    Hash h(5);
    h.insert(1);
    h.insert(1);
    h.insert(1);
    h.insert(1);
    h.insert(1);
    h.insert(1);
    h.display();
}