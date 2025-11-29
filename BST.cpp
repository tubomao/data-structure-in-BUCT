#include<iostream>
#include<algorithm>
#include<cstring>
#include<queue>
#include<vector>
#include<set>
#include<map>

using namespace std;

const int N=2e3+10;
typedef pair<int,int> PII;

int g[N][N];
struct BSTNode
{
    int data;
    int h=1;
    BSTNode *lchild,*rchild;
};

typedef BSTNode* BST;

int get_h(BST &B)
{
    if(B==NULL) return 0;
    else return B->h;
}

void update(BST &B)
{
    if(B==NULL) return ;
    B->h=max(get_h(B->lchild),get_h(B->rchild))+1;
}

BST right(BST &B)
{
    BST Tl=B->lchild;
    BST Tlr=Tl->rchild;
    B->lchild=Tlr;
    Tl->rchild=B;
    update(B);
    update(Tl);
    return Tl; 
}

BST left(BST &B)
{
    BST Tr=B->rchild;
    BST Trl=Tr->lchild;
    B->rchild=Trl;
    Tr->lchild=B;
    update(B);
    update(Tr);
    return Tr; 
}

int get_bal(BST B)
{
    if(B==NULL) return 0;
    else
    {
        return get_h(B->lchild)-get_h(B->rchild);
    }
    
}

BST insert(BST &B,int x)
{
    if(B==NULL)
    {
        BST ne=new BSTNode();
        ne->data=x;
        ne->lchild=nullptr;
        ne->rchild=nullptr;
        ne->h=1;
        B=ne;
        return B;
    }
    if(x>B->data) 
    {
        B->rchild=insert(B->rchild,x);
        update(B);
    }
    else
    {
        B->lchild=insert(B->lchild,x);
        update(B);
    }
    int avl=get_bal(B);
    if(avl>1 and x<B->lchild->data)
    {
        return right(B);
    }
    else if(avl>1 and x>B->lchild->data)
    {
        B->lchild=left(B->lchild);
        return right(B);
    }
    else if(avl<-1 and x>B->rchild->data)
    {
        return left(B);
    }
    else if (avl<-1 and x<B->rchild->data)
    {
        B->rchild=right(B->rchild);
        return left(B);
    }
    return B;
}

int main()
{
    int n;
    cin >> n;
    BST B=NULL;
    for(int i=0 ; i<n ; i++)
    {
        int x;
        cin >> x;
        B=insert(B,x);
    }
    cout << B->data << endl;
    return 0;
}