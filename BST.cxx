#include <iostream>
using namespace std;

class Node
{
  public:
    int data;
    Node *left;
    Node *right;
};

class BST
{
    void Insert(Node *&r, int d)
    {
        if (r == NULL)
        {
            r = new Node();
            r->data = d;
            r->left = NULL;
            r->right = NULL;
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
    }
    
    Node* FindInOrderSuccessor(Node*r, Node*& prev){
        r=r->right;
        while(r->left){
            prev= r;
            r= r->left;
        }
        return r;
    }

    void MakeDeletion(Node *&r)
    {
        if (!r->right && !r->left){
            Node* temp= r;
            r= NULL;
            delete temp;
            return;
        }
        else if (r->left && r->right == NULL)
        {
            Node *temp = r;
            r = r->left;
            delete temp;
            return;
        }
        else if (r->right && r->left == NULL){
            Node *temp = r;
            r = r->right;
            delete temp;
            return;
        }
        Node* prev=NULL;
        Node* temp= FindInOrderSuccessor(r, prev);
        r->data = temp->data;
        if(prev){
            prev->left= temp->right;
        }
        else
        r->right= temp->right;
        delete temp;
    }

    void Delete(Node *&r, int d)
    {
        if (r == NULL)
            return;
        if (r->data == d)
        {
            MakeDeletion(r);
            return;
        }
        if (r->data > d)
        {
            Delete(r->left, d);
        }
        else if (r->data < d)
        {
            Delete(r->right, d);
        }
    }

    void InOrder(Node *r)
    {
        if (r == NULL)
            return;
        InOrder(r->left);
        cout << r->data << "  ";
        InOrder(r->right);
    }
    
    void findDepth(Node* r, int &depth ,bool& found, int num){
        if(r==NULL){
            if(found==0)
               depth--;
            return;
        }
        if(r->data == num){
            found=1;
            return;
        }
        if(!found)
        findDepth(r->left, ++depth, found, num);
        if(!found)
        findDepth(r->right, ++depth, found, num);
        if(!found){
            depth--;
            return;
        }
    }

  public:
    Node *root;
    void find(int num){
        int depth=0; bool b=0;
        findDepth(root, depth, b, num);
        cout<<depth;
    }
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
    bst.insert(10);
    bst.insert(5);
    bst.insert(11);
    bst.insert(12);
    bst.insert(13);
    bst.insert(14);
    bst.insert(15);
    bst.find(15);
}