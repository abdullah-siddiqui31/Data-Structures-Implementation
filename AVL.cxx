#include <iostream>
using namespace std;

class Node
{
  public:
    int data;
    int height;
    Node *left;
    Node *right;
};

class BST
{
    void RotateLeft(Node *&r)
    {
        Node *k = r->right;
        r->right = k->left;
        k->left = r;
        r = k;
        r->height = 1 + max(height(r->left), height(r->right));
        k->height = 1 + max(height(k->left), height(k->right));
    }
    void RotateRight(Node *&r)
    {
        Node *k = r->left;
        r->left = k->right;
        k->right = r;
        r = k;
        r->height = 1 + max(height(r->left), height(r->right));
        k->height = 1 + max(height(k->left), height(k->right));
    }
    int max(int h1, int h2)
    {
        if (h1 >= h2)
            return h1;
        return h2;
    }
    int height(Node *r)
    {
        if (r == NULL)
            return -1;
        return r->height;
    }
    int balance(Node *r)
    {
        return height(r->left) - height(r->right);
    }
    void Insert(Node *&r, int d)
    {
        if (r == NULL)
        {
            r = new Node();
            r->data = d;
            r->height = 0;
            r->left = NULL;
            r->right = NULL;
            r->height = 0;
            return;
        }
        if (r->data > d)
        {
            Insert(r->left, d);
        }
        else if (r->data <= d)
        {
            Insert(r->right, d);
        }

        int b = balance(r);
        if (b == -2 && balance(r->right) < 0)
            RotateLeft(r);
        else if (b == 2 && balance(r->left) > 0)
            RotateRight(r);
        else if (b == -2 && balance(r->right) > 0)
        {
            RotateRight(r->right);
            RotateLeft(r);
        }
        else if (b == 2 && balance(r->left) < 0)
        {
            RotateLeft(r->left);
            RotateRight(r);
        }
        r->height = 1 + max(height(r->left), height(r->right));
    }

    Node *FindInOrderSuccessor(Node *r, Node *&prev)
    {
        r = r->right;
        while (r->left)
        {
            prev = r;
            r = r->left;
        }
        return r;
    }

    void MakeDeletion(Node *&r)
    {
        if (!r->right && !r->left)
        {
            Node *temp = r;
            r = NULL;
            delete temp;
        }
        else if (r->left && r->right == NULL)
        {
            Node *temp = r;
            r = r->left;
            delete temp;
        }
        else if (r->right && r->left == NULL)
        {
            Node *temp = r;
            r = r->right;
            delete temp;
        }
        else
        {
            Node *prev = NULL;
            Node *temp = FindInOrderSuccessor(r, prev);
            r->data = temp->data;
            if (prev)
            {
                prev->left = temp->right;
            }
            else
                r->right = temp->right;
            Delete(r->right, temp->data);
        }
    }

    void Delete(Node *&r, int d)
    {
        if (r == NULL)
            return;
        if (r->data == d)
        {
            MakeDeletion(r);
        }
        else if (r->data > d)
        {
            Delete(r->left, d);
        }
        else if (r->data < d)
        {
            Delete(r->right, d);
        }

        r->height = 1 + max(height(r->left), height(r->right));
        int b = balance(r);

        if (b <= -2 && balance(r->right) <= 0)
            RotateLeft(r);
        else if (b >= 2 && balance(r->left) >= 0)
            RotateRight(r);
        else if (b <= -2 && balance(r->right) > 0)
        {
            RotateRight(r->right);
            RotateLeft(r);
        }
        else if (b >= 2 && balance(r->left) < 0)
        {
            RotateLeft(r->left);
            RotateRight(r);
        }
    }

    void InOrder(Node *r)
    {
        if (r == NULL)
            return;
        cout << r->data << "  ";
        InOrder(r->left);

        InOrder(r->right);
    }

  public:
    Node *root;
    BST()
    {
        root = NULL;
    }
    void insert(int d)
    {
        Insert(root, d);
    }
    void deleteNode(int d)
    {
        Delete(root, d);
    }
    void InOrderDisplay()
    {
        InOrder(root);
    }
};

int main(int argc, char *argv[])
{
    BST bst;
    bst.insert(9);
    cout << endl;
    bst.insert(5);
    cout << endl;
    bst.insert(10);
    cout << endl;
    bst.insert(0);
    cout << endl;
    bst.insert(6);
    cout << endl;
    bst.insert(11);
    cout << endl;
    bst.insert(-1);
    cout << endl;
    bst.insert(1);
    cout << endl;
    bst.insert(2);
    cout << endl;
  bst.deleteNode(10);
    cout << bst.root->data;
    bst.deleteNode(1);
    cout << bst.root->data << endl;
    bst.InOrderDisplay();
}