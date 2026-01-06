#include <iostream>
using namespace std;

template <typename T>
class Heap
{
  public:
    T *heapArr;
    int capacity;
    int current;

    Heap()
    {
        heapArr = NULL;
        capacity = 0;
        current = 0;
    }
    Heap(int size)
    {
        capacity = size;
        heapArr = new T[capacity];
        current = 0;
    }
    void Insert(T data)
    {
        if (current >= capacity - 1)
            return;
        current++;
        heapArr[current] = data;
        int temp = current;
        while (temp / 2 > 0)
        {
            if (heapArr[temp / 2] > heapArr[temp])
            {
                T t = heapArr[temp / 2];
                heapArr[temp / 2] = heapArr[temp];
                heapArr[temp] = t;
                temp = temp / 2;
            }
            else
                break;
        }
    }

    int Delete()
    {
        if (current == 0)
            return -1;
        int valueToBeReturned = heapArr[1];
        heapArr[1] = heapArr[current];
        current--;
        int i = 1;
        while (i <= current / 2)
        {
            if (2 * i + 1 <= current)
            {
                if (heapArr[2 * i] < heapArr[2 * i + 1])
                {
                    if (heapArr[i] > heapArr[2 * i])
                    {
                        T temp = heapArr[i];
                        heapArr[i] = heapArr[2 * i];
                        heapArr[2 * i] = temp;
                        i = 2 * i;
                    }
                    else
                        break;
                }
                else
                {
                    if (heapArr[i] > heapArr[2 * i + 1])
                    {
                        T temp = heapArr[i];
                        heapArr[i] = heapArr[2 * i + 1];
                        heapArr[2 * i + 1] = temp;
                        i = 2 * i + 1;
                    }
                    else
                        break;
                }
            }
            else if (2 * i <= current)
            {
                if (heapArr[i] > heapArr[2 * i])
                {
                    T temp = heapArr[i];
                    heapArr[i] = heapArr[2 * i];
                    heapArr[2 * i] = temp;
                    i = 2 * i;
                }
                else
                    break;
            }
        }
        return valueToBeReturned;
    }

    void Display()
    {
        for (int i = 1; i <= current; i++)
        {
            cout << heapArr[i] << endl;
        }
    }
};

int main(int argc, char *argv[])
{
    Heap<int> arr(10);
    arr.Insert(10);
    arr.Insert(9);
    arr.Insert(8);
    arr.Insert(7);
    cout<<arr.Delete()<<endl<<endl;
    cout<<arr.Delete()<<endl<<endl;
    cout<<arr.Delete()<<endl<<endl;
    cout<<arr.Delete()<<endl<<endl;
    arr.Insert(69);
    cout<<arr.Delete()<<endl<<endl;
    arr.Display();
}