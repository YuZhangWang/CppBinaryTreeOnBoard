/*
 * @author: YuZhangWang
 * @date: 2022-06-18 15:37:07
 * @link: https://yuzhang.wang/
 */

#include <iostream>

using namespace std;

typedef struct BinaryTreeNode
{
    int Data;
    BinaryTreeNode *Lchild, *Rchild;
} BinaryTreeNode;

class BinaryTree
{
    BinaryTreeNode* Bt;

    void Create(BinaryTreeNode*& T);                      // 创建一颗二叉树
    void Preorder(BinaryTreeNode* T);                     // 先序历遍
    int Countone(BinaryTreeNode* T);                      // 计算二叉树中度为1的结点个数
    int Hight(BinaryTreeNode* T);                         // 计算二叉树的树高
    int Countx(BinaryTreeNode* T, int X);                 // 计算一颗二叉树中结点的值大于x的结点个数
    void Addyz(BinaryTreeNode*& T, int X, int Y, int Z);  // 当二叉树中结点的值大于x时，值加上y，否则加上z
    void Changex(BinaryTreeNode*& T, int X);              // 当二叉树结点的值大于x时，该结点的左右子树交换

public:
    void Createbittree();

    void Preordertree();

    int Countonebittree();

    int Hightbittreee();

    int Countxbittree();

    void Addyzbittree(int X, int Y, int Z);

    void Changexbittree(int X);
};

void BinaryTree::Create(BinaryTreeNode*& T)
{
    int Ch;
    cin >> Ch;
    if (Ch == -1)
    {
        T = NULL;
    }
    else
    {
        T = new BinaryTreeNode;
        T->Data = Ch;
        Create(T->Lchild);
        Create(T->Rchild);
    }
}

void BinaryTree::Createbittree()
{
    BinaryTreeNode* T;
    Create(T);
    Bt = T;
}

void BinaryTree::Preorder(BinaryTreeNode* T)
{
    if (T)
    {
        cout << T->Data << " ";
        Preorder(T->Lchild);
        Preorder(T->Rchild);
    }
}

void BinaryTree::Preordertree()
{
    BinaryTreeNode* T = Bt;
    Preorder(T);
}

int BinaryTree::Countone(BinaryTreeNode* T)
{
    if (T == NULL)
    {
        return 0;
    }
    if (T->Lchild == NULL && T->Rchild != NULL || T->Rchild == NULL && T->Lchild != NULL)
    {
        return 1 + Countone(T->Lchild) + Countone(T->Rchild);
    }

    return Countone(T->Lchild) + Countone(T->Rchild);
}

int BinaryTree::Countonebittree()
{
    BinaryTreeNode* T = Bt;
    return Countone(T);
}

int BinaryTree::Hight(BinaryTreeNode* T)
{
    if (T == NULL)
    {
        return 0;
    }
    else
    {
        int M = 1 + Hight(T->Lchild);
        int N = 1 + Hight(T->Rchild);
        if (M >= N)
        {
            return M;
        }
        else
        {
            return N;
        }
    }
}

int BinaryTree::Hightbittreee()
{
    BinaryTreeNode* T = Bt;
    return Hight(T);
}

int BinaryTree::Countx(BinaryTreeNode* T, int X)
{
    if (T == NULL)
    {
        return 0;
    }
    if (T->Data > X)
    {
        return 1 + Countx(T->Lchild, X) + Countx(T->Rchild, X);
    }
    return Countx(T->Lchild, X) + Countx(T->Rchild, X);
}

int BinaryTree::Countxbittree()
{
    int X;
    cin >> X;
    BinaryTreeNode* T = Bt;
    cout << "该二叉树中结点的值大于X的结点个数为:" << endl;
    return Countx(T, X);
}

void BinaryTree::Addyz(BinaryTreeNode*& T, int X, int Y, int Z)
{
    if (T)
    {
        if (T->Data > X)
        {
            T->Data += Y;
        }
        else
        {
            T->Data += Z;
        }
        Addyz(T->Lchild, X, Y, Z);
        Addyz(T->Rchild, X, Y, Z);
    }
}

void BinaryTree::Addyzbittree(int X, int Y, int Z)
{
    BinaryTreeNode* T = Bt;
    Addyz(T, X, Y, Z);
}

void BinaryTree::Changex(BinaryTreeNode*& T, int X)
{
    BinaryTreeNode* Temp = new BinaryTreeNode;
    if (T)
    {
        if (T->Data > X)
        {
            Temp = T->Lchild;
            T->Lchild = T->Rchild;
            T->Rchild = Temp;
        }
        Changex(T->Lchild, X);
        Changex(T->Rchild, X);
    }
}

void BinaryTree::Changexbittree(int X)
{
    BinaryTreeNode* T = Bt;
    Changex(T, X);
    Bt = T;
}

int main()
{
    BinaryTree Tt;
    int X, Y, Z, W;
    cout << "请输入需要形成的二叉树:" << endl;
    Tt.Createbittree();

    cout << "该二叉树先序历遍结果为:" << endl;
    Tt.Preordertree();
    cout << endl;

    cout << "该二叉树中度为1的结点个数为:" << endl;
    cout << Tt.Countonebittree() << endl;

    cout << "该二叉树树高为:" << endl;
    cout << Tt.Hightbittreee() << endl;

    cout << "请为计算该二叉树中结点的值大于x的结点个数输入一个比较值X:" << endl;
    cout << Tt.Countxbittree() << endl;

    cout << "请为实现该二叉树结点的值大于X时，该结点的左右子树交换输入一个比较值X:" << endl;
    cin >> W;
    cout << "该二叉树中结点的值若大于X左右子树交换，交换结果为:" << endl;
    Tt.Changexbittree(W);
    Tt.Preordertree();
    cout << endl;

    cout << "请为实现当二叉树中结点的值大于X时，值加上Y，否则加上Z输入比较值X，增量Y，增量Z，三者用空号隔开:" << endl;
    cin >> X >> Y >> Z;
    Tt.Addyzbittree(X, Y, Z);
    cout << "该二叉树比较后结果为:" << endl;
    Tt.Preordertree();
    cout << endl;
    return 0;
}