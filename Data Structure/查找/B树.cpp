#include <iostream>
using namespace std;
#define size 5                  // 5阶B树
#define minn (size + 1) / 2 - 1 // 非根结点数据个数下限，根结点下限为1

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

// 函数声明
void PrintBTree(BTree t, int tab);
int SearchNode(BTNode *p, int k);
void SearchBTree(BTree t, int k, Result &r);
BTNode *NewRoot(BTNode *lp, int k, BTNode *rp);
void Insert(BTNode *z, int i, int k, BTNode *rp);
void Split(BTNode *z, int s, BTNode *&rp);
void InsertKeyintoTree(BTree &t, int k, BTNode *z, int i);
void InsertKeyOperation(BTree &t);
void Remove(BTNode *z, int i);
void Borrow(BTNode *z, BTNode *lbro, BTNode *rbro, BTNode *zfa, int i);
void Merge(BTree &t, BTNode *&zfa, BTNode *&x, BTNode *&y, int yi);
void Restore(BTree &t, BTNode *&z);
void DeleteBTree(BTree &t, BTNode *z, int i);
void DeleteKeyOperation(BTree &t);

// 输出B树
void PrintBTree(BTree t, int tab)
{
    if (t == nullptr)
        return;
    int i = 0;
    for (i = 1; i <= tab; i++)
    {
        cout << "    "; // 一个tab
    }
    for (i = 1; i <= t->keynum; i++)
    {
        cout << t->key[i] << " ";
    }
    cout << endl;
    for (i = 0; i <= t->keynum; i++)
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
            if (z->fa != nullptr)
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
    for (int j = i + 1; j <= z->keynum; j++)
    {
        z->key[j - 1] = z->key[j];
        z->ptr[j - 1] = z->ptr[j];
    }
    z->keynum--;
}
// 借用
void Borrow(BTNode *z, BTNode *lbro, BTNode *rbro, BTNode *zfa, int i)
{
    if (lbro != nullptr && lbro->keynum > minn)
    {
        // 借左
        // z结点腾出key[1]和ptr[0]
        for (int j = z->keynum; j >= 1; j--)
        {
            z->key[j + 1] = z->key[j];
        }
        for (int j = z->keynum; j >= 0; j--)
        {
            z->ptr[j + 1] = z->ptr[j];
        }
        // 父亲结点数据拿下来，同时左兄弟最后一个数据放上去,同时孩子也要变
        z->key[1] = zfa->key[i];
        zfa->key[i] = lbro->key[lbro->keynum];
        z->ptr[0] = lbro->ptr[lbro->keynum];
        if (lbro->ptr[lbro->keynum] != nullptr)
            lbro->ptr[lbro->keynum]->fa = z;
        lbro->keynum--;
        z->keynum++;
    }
    else
    {
        // 借右
        // z结点不许要腾出空间，直接放最后面
        // 父亲结点数据拿下来，同时右兄弟第一个数据放上去,同时孩子也要变
        z->key[z->keynum + 1] = zfa->key[i + 1];
        zfa->key[i + 1] = rbro->key[1];
        z->ptr[z->keynum + 1] = rbro->ptr[0];
        if (rbro->ptr[0] != nullptr)
            rbro->ptr[0]->fa = z;

        // 处理右孩子,数据向左前移
        for (int j = 1; j < rbro->keynum; j++)
        {
            rbro->key[j] = rbro->key[j + 1];
        }
        for (int j = 0; j < rbro->keynum; j++)
        {
            rbro->ptr[j] = rbro->ptr[j + 1];
        }
        rbro->keynum--;
        z->keynum++;
    }
}
// 合并
void Merge(BTree &t, BTNode *&zfa, BTNode *&x, BTNode *&y, int yi)
{
    // 把y合并到x中，直接往后放，方便操作
    // 父亲结点数据放中间
    x->key[x->keynum + 1] = zfa->key[yi];
    // 先处理y的第一个孩子
    x->ptr[x->keynum + 1] = y->ptr[0];
    if (y->ptr[0] != nullptr)
        y->ptr[0]->fa = x;
    x->keynum++;

    // 开始将数据放入x中
    for (int j = 1; j <= y->keynum; j++)
    {
        x->keynum++;
        x->key[x->keynum] = y->key[j];
        x->ptr[x->keynum] = y->ptr[j];
        if (y->ptr[j] != nullptr)
            y->ptr[j]->fa = x;
    }

    // 删除无用结点
    delete y;
    y = nullptr;
    zfa->ptr[yi] = nullptr;
    // 父亲结点相当于删除一个数据
    Remove(zfa, yi);
    // 判断父亲结点是否需要调整
    if (zfa->fa == nullptr)
    {
        // 根结点
        if (zfa->keynum < 1)
        {
            // 此时只有一个新结点，作为新的根结点
            t = x;
            x->fa = nullptr;
            delete zfa;
            zfa = nullptr;
        }
    }
    else
    {
        // 非根结点
        if (zfa->keynum < minn)
        {
            Restore(t, zfa);
        }
    }
}
// 恢复结点（结点数据过少，进行借用或者合并）
void Restore(BTree &t, BTNode *&z)
{
    // 此时z为非根结点
    BTNode *zfa = z->fa;
    int i;
    // 找父亲结点
    for (i = 0; i <= zfa->keynum; i++)
    {
        if (zfa->ptr[i] == z)
        {
            break;
        }
    }
    // 查找左右兄弟,并保存
    BTNode *lbro = nullptr;
    BTNode *rbro = nullptr;
    if (i > 0)
        lbro = zfa->ptr[i - 1];
    if (i < zfa->keynum)
        rbro = zfa->ptr[i + 1];

    // 确定是否能借用
    if ((lbro != nullptr && lbro->keynum > minn) || (rbro != nullptr && rbro->keynum > minn))
    {
        // 至少有一个可以借用
        Borrow(z, lbro, rbro, zfa, i);
    }
    else
    {
        // 借不了，合并
        BTNode *x = nullptr; // x指向靠左结点
        BTNode *y = nullptr; // y指向靠右结点
        // 父亲结点的数据也要向下合并，且数据下标和y一样
        int yi = 0; // y所在父亲结点的孩子数组的下标

        //  不存在一个结点只有一个孩子的情况（一个数据对应两个孩子）
        if (lbro != nullptr)
        {
            x = lbro;
            y = z;
            yi = i;
        }
        else
        {
            x = z;
            y = rbro;
            yi = i + 1;
        }

        // 开始合并
        Merge(t, zfa, x, y, yi);
    }
}
// 将结点从树中删除
void DeleteBTree(BTree &t, BTNode *z, int i)
{
    // 如果z不是终端结点
    if (z->ptr[0] != nullptr)
    {
        // 找key[i]的中序遍历后继数据k1，把k1换到上面去
        BTNode *q = z->ptr[i];
        while (q->ptr[0] != nullptr)
        {
            // 一直往左走
            q = q->ptr[0];
        }
        int k1 = q->key[1];
        z->key[i] = k1; // 把k1换到上面去
        // 问题转换为删除q->key[1]
        z = q; // z指向要删除的结点
        i = 1; // 待删除数据的下标
    }
    // 上面操作把非终端结点删除转化为终端结点删除，以下为终端结点删除操作
    Remove(z, i);

    // 根结点为空时，全部删除完
    if (z->fa == nullptr)
    {
        if (z->keynum < 1)
        {
            t = nullptr;
            delete z;
            z = nullptr;
        }
    }
    else
    {
        if (z->keynum < minn)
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
    while (1)
    {
        cout << "请输入要删除的数据(输入-1退出)" << endl;
        cin >> k;
        if (k == -1)
            break;
        SearchBTree(t, k, r);
        if (r.tag == 0)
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
    InsertKeyOperation(t);
    DeleteKeyOperation(t);
    return 0;
}