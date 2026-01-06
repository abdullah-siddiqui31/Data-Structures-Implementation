#include <iostream>
#include <string>
using namespace std;

class Node
{
  public:
    char data;
    Node *next;
};

class Stack
{
  public:
    Node *top;

    Stack()
    {
        top = NULL;
    }

    void push(char d)
    {
        Node *newNode = new Node();
        newNode->data = d;
        newNode->next = top;
        top = newNode;
    }

    void pop()
    {
        if (top == NULL)
            return;
        Node *temp = top;
        top = top->next;
        delete temp;
    }

    char peek()
    {
        return top->data;
    }
    bool isEmpty()
    {
        if (top == NULL)
            return 1;
        return 0;
    }
    void PrintStack()
    {
        Node *temp = top;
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

void pushin(string s, int& k, Stack &st)
{
    int ran=0;
    if(!(s[k] - 48 >= 2 && s[k] - 48 <= 9)){
        while (!(s[k] - 48 >= 2 && s[k] - 48 <= 9) && k <= s.size()-1)
        {
            st.push(s[k]);
            k++;
        }
        return;
    }
    else{
    ran = s[k] - 48;
    k += 2;
    }
    for (int i = 0; i < ran; i++)
    {
        int temp = k;
        while (s[k] != ']')
        {
            if (s[k] - 48 >= 2 && s[k] - 48 <= 9){
                pushin(s, k, st);
                k--;
             }
            else
                st.push(s[k]);
            k++;
        }
        if(i+1>=ran)
        k++;
        else
        k = temp;
    }
    return;
}

void Encoded(string s)
{
    Stack st;
    Stack st2;
    int k = 0;
    while (k < s.size())
    {
        pushin(s, k, st);
    }
    while (!st.isEmpty())
    {
        st2.push(st.peek());
        st.pop();
    }
    while (!st2.isEmpty())
    {
        cout << st2.peek();
        st2.pop();
    }
}

int main(int argc, char *argv[])
{
    string a = "3[a2[c]]ef";
    Encoded(a);
}