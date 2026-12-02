#include <iostream>
using namespace std;
#define size 5 // 5阶B树
#define minn (size+1)/2-1   // 非根结点数据个数下限，根结点下限为1

typedef struct BTNode
{
    int key[size + 1];            // 数据数组：从下标1开始
    struct BTNode *ptr[size + 1]; // 孩子指针数组，从下标0开始
    // key[i]对应的左孩子是ptr[i-1],右孩子是ptr[i]
    int keynum;        // 数据真实个数
    struct BTNode *fa; // 父结点指针
} BTNode, *BTree;

typedef struct
{
    BTNode *z;
    int i;
    int tag;
    // tag==1,查找成功，B树中z的结点的key[i]=k
    // tag==0,查找失败，k插入到B树中z的结点的key[i]位置
} Result;

// 输出B树
void PrintBTree(BTree t,int tab)
{
    if(t==nullptr)
        return;
    int i = 0;
    for (i = 1; i <= tab;i++)
    {
        cout << "    ";     //一个tab
    }
    for (i = 1; i <= t->keynum;i++)
    {
        cout << t->key[i] << " ";
    }
    cout << endl;
    for (i = 0; i <= t->keynum;i++)
    {
        PrintBTree(t->ptr[i], tab + 1);
    }
}
int SearchNode(BTNode *p, int k)
{
    // 数据升序排列。在结点p中找k，找第一个大于等于k的位置
    int i;
    for (i = 1; i <= p->keynum; i++)
    {
        if (p->key[i] >= k)
        {
            break;
        }
    }
    return i;
}
// 查找
void SearchBTree(BTree t, int k, Result &r)
{
    // 从根结点开始找，过程中pre一直指向父结点
    BTNode *p = t;
    BTNode *pre = nullptr;
    int i = 0, flag = 0;
    while (flag == 0 && p != nullptr)
    {
        // 在结点p中找k，找第一个大于等于k的位置
        i = SearchNode(p, k);
        if (i <= p->keynum && p->key[i] == k) // 一定要判断p是否越界
        {
            flag = 1;
        }
        else
        {
            pre = p;
            p = p->ptr[i - 1]; // 指向左孩子，因为p指向的是第一个大于等于k的值，如果这个值不是k，说明比k大，则继续找它的左孩子
        }
    }
    if (flag == 1)
    {
        // 查找成功，保存该数据的相关信息
        r.tag = 1;
        r.z = p; // 该数据所在的结点的地址
        r.i = i; // 该数据的下标
    }
    else
    {
        // 查找失败，需要插入
        r.tag = 0;
        r.z = pre; // 该数据要插入的结点
        r.i = i;   // 该数据应该在的位置
    }
}
BTNode *NewRoot(BTNode *lp, int k, BTNode *rp)
{
    BTNode *s = new BTNode;
    s->key[1] = k;
    s->ptr[0] = lp;
    s->ptr[1] = rp;
    s->keynum = 1;
    s->fa = nullptr;
    if (lp != nullptr)
        lp->fa = s;
    if (rp != nullptr)
        rp->fa = s;
    return s;
}

// 把数据插入结点
void Insert(BTNode *z, int i, int k, BTNode *rp)
{
    for (int j = z->keynum; j >= i; j--)
    {
        z->key[j + 1] = z->key[j];
        z->ptr[j + 1] = z->ptr[j];
    }
    z->key[i] = k;
    z->ptr[i] = rp;
    if (rp != nullptr)
        rp->fa = z;
    z->keynum++;
}
// 分裂
void Split(BTNode *z, int s, BTNode *&rp)
{
    // z结点，从s位置一分为二
    // key[1]~key[s-1]保留，key[s+1]~key[size]给rp
    // ptr[0]~ptr[s-1]保留，ptr[s]~ptr[size]给rp
    rp = new BTNode;
    rp->ptr[0] = z->ptr[s];
    if (z->ptr[s] != nullptr)
        z->ptr[s]->fa = rp;
    int j = 0; // rp结点中数组的下标
    for (int i = s + 1; i <= size; i++)
    {
        j++;
        rp->key[j] = z->key[i];
        rp->ptr[j] = z->ptr[i];
        if (z->ptr[i] != nullptr)
            z->ptr[i]->fa = rp;
    }
    rp->keynum = j;
    z->keynum = s - 1;
}
// 把数据插入树中
void InsertKeyintoTree(BTree &t, int k, BTNode *z, int i)
{
    // 如果是空树
    if (t == nullptr)
    {
        t = NewRoot(nullptr, k, nullptr);
        return;
    }
    // 非空树
    // key[i]插入k，同时将rp插入ptr[i]，lp共用
    BTNode *rp = nullptr;
    int s; // 分裂位置
    while (1)
    {
        Insert(z, i, k, rp);
        // 判断是否越界
        if (z->keynum <= size - 1)
        {
            break;
        }
        else
        {
            // 分裂上传
            s = (size + 1) / 2; // 等价于size/2向上取整
            k = z->key[s];      // 再用k来保存要插入到父结点的数据
            Split(z, s, rp);
            if(z->fa!=nullptr)
            {
                z = z->fa;
                i = SearchNode(z, k);
            }
            else
            {
                t = NewRoot(z, k, rp);
                break;
            }
        }   
    }

}
// 插入
void InsertKeyOperation(BTree &t)
{
    int k;
    Result r;
    while (1)
    {
        cout << "请输入需要插入的数据(输入-1退出):" << endl;
        cin >> k;
        if (k == -1)
            break;
        SearchBTree(t, k, r);
        if (r.tag == 1)
        {
            cout << "该数据已存在，请勿重复插入" << endl;
        }
        else
        {
            // 开始插入
            InsertKeyintoTree(t, k, r.z, r.i);
            cout << "插入成功,B树如下:" << endl;
            PrintBTree(t, 1);
        }
    }
}
// 将数据从结点中删除
void Remove(BTNode *z, int i)
{
    for (int j = i + 1; j <=z->keynum ;j++)
    {
        z->key[j - 1] = z->key[j];
        z->ptr[j - 1] = z->ptr[j];
    }
    z->keynum--;
}
// 恢复结点（结点数据过少，进行合并）
void Restore(BTree &t, BTNode *&z)
{
    // 此时z为非根结点


}
// 将结点从树中删除
void DeleteBTree(BTree &t, BTNode *z, int i)
{
    // 如果z不是终端结点
    if(z->ptr[0]!=nullptr)
    {
        // 找key[i]的中序遍历后继数据k1，把k1换到上面去
        BTNode *q = z->ptr[i];
        while(q->ptr[0]!=nullptr)
        {
            // 一直往左走
            q = q->ptr[0];
        }
        int k1 = q->key[1];     
        z->key[i] = k1;         // 把k1换到上面去
        // 问题转换为删除q->key[1]
        z = q;                  // z指向要删除的结点
        i = 1;                  // 待删除数据的下标
    }
    // 上面操作把非终端结点删除转化为终端结点删除，以下为终端结点删除操作
    Remove(z, i);

    // 根结点为空时，全部删除完
    if(z->fa==nullptr)
    {
        if(z->keynum<1)
        {
            t = nullptr;
            delete z;
            z = nullptr;
        }
    }
    else
    {
        if(z->keynum<minn)
        {
            Restore(t, z);
        }
    }
}
// 删除
void DeleteKeyOperation(BTree &t)
{
    int k;
    Result r;
    while(1)
    {
        cout << "请输入要删除的数据(输入-1退出)" << endl;
        cin>>k;
        if (k == -1)
            break;
        SearchBTree(t, k, r);
        if(r.tag==0)
        {
            cout << "该数据不存在" << endl;
        }
        else
        {
            DeleteBTree(t, r.z, r.i);
            cout << "删除成功,B树如下:" << endl;
            PrintBTree(t, 1);
        }
    }
}
int main()
{
    BTree t = nullptr;
    // InsertKeyOperation(t);
    DeleteKeyOperation(t);
    return 0;
}