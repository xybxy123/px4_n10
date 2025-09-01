#include <iostream>

using namespace std;

// 定义方向结构体，存储四个方向的状态
struct desti
{
    int up, down, left, right;
    int ray;
};

// 定义9x10的网格数组（实际使用1-9行，1-7列）
struct desti arr[10][10];

// 修正：函数参数改为二维数组（与arr的类型匹配）
void pro(struct desti arr[10][10],  // 关键修正：参数为二维数组
    int x1,int y1, 
    int x2,int y2,
    int x3,int y3){
    int state = 0;
    if(y1 == y2 && y2 == y3)
    {
        state = 1;//在同一行
    }
    else if(x1 == x2  && x2 == x3)
    {
        state = 2;//在同一列
    }
    else
    {
        cout<<"error input"<<endl;
        return ;
    }
    if(state == 1 && y1 % 2 ==1)//同行奇数
    {
        if(x1 == 1)//居右   
        {
            if(y1 % 2 == 1 && y1 != 1 && y1 != 7)
            {
                arr[x1][y1-1].up = 0;
                arr[x3+1][y1-1].up = 1;
                arr[x1][y1].left = 0;
                arr[x2][y1].left = 0;
                arr[x3][y1].left = 0;
            }
            else if(y1 == 1)
            {
                cout<<"error"<<endl;
            }
            else//y1 == 7
            {
                arr[x1][y1-1].up = 0;
                arr[x3+1][y1-1].up = 1;
                arr[x1][y1].left = 0;
                arr[x2][y1].left = 0;
                arr[x3][y1].left = 0;
            }
            return ;
        }
        if(x3 == 9)//居左
        {
            if(y1 == 7)
            {
                arr[x1-1][y1].left = 0;
                arr[x1][y1].left = 0;
                arr[x2][y1].left = 0;  // 修正：逗号改为点号
                return ;
            }
            arr[x3][y1].up = 0;
            arr[x1-1][y1].up = 1;
            arr[x1-1][y1].left = 0;
            arr[x1][y1].left = 0;
            arr[x2][y1].left = 0;
            return ;
        }
        //居中
        arr[x1-1][y1].left = 0;
        if(y1 - 1>0)
        {
        arr[x1-1][y1].left = 0;
        arr[x1-1][y1].down = 1;
        arr[x1][y1].left = 0;
        arr[x2][y1].left = 0;
        arr[x3][y1].left = 0;
        arr[x3+1][y1-1].up = 1;
        }
        else
        {
            arr[x1-1][y1].up = 1;
            arr[x1][y1].left = 0;
            arr[x2][y1].left = 0;
            arr[x3][y1].left = 0;
            arr[x3+1][y1].up = 1;
        }
        return;
    }

    if(state == 1 && y1 % 2 == 0)//同行偶数
    {
        if(x1 == 1)//居右
        {
            
                arr[x1][y1].up = 0;
                arr[x3+1][y1].up = 1;
                arr[x1+1][y1].right = 0;
                arr[x2+1][y1].right = 0;
                arr[x3+1][y1].right = 0;
            
            return ;
        }
        if(x3 == 9)//居左
        {
            arr[x3][y1-1].up = 0;
            arr[x3][y1].right = 0;  // 修正：添加分号
            arr[x2][y1].right = 0;
            arr[x1][y1].right = 0;
            arr[x1-1][y1-1].up = 1;
            return ;
        }
        //居中
        arr[x3+1][y1-1].up = 1;
        arr[x1-1][y1-1].up = 1;
        arr[x3+1][y1].right = 0;
        arr[x3][y1].right = 0;
        arr[x2][y1].right = 0;
        arr[x1][y1].right = 0;
    }   
    
    if(state == 2)//同列
    {
        //靠左
        if(x3 == 9)
        {
            if(y1 == 1 || y1 == 3)
            {
                 arr[x1][y1].up = 0;
                 arr[x1-1][y1].left = 0;
                 arr[x1][y2].right = 0;
                 arr[x1-1][y3].left = 0;
                 arr[x1-1][y3].up = 1;
                 arr[x1][y3].up = 0;
                 arr[x1-1][y1].up = 1;
                return ;
            }
            if(y1 == 5)
            {
                 arr[x1][y1].up = 0;
                 arr[x1-1][y1].left = 0;
                arr[x1-1][y1].up = 1;
                 arr[x1][y2].right = 0;
                 arr[x1-1][y3].left = 0;
                return ;
            }
            if(y1 == 2 || y1 == 4)
            {
                 arr[x1][y1-1].up = 0;
                 arr[x1][y1].right = 0;
                 arr[x1-1][y1-1].up = 1;
                 arr[x1-1][y2].left = 0;
                 arr[x1-1][y2].up = 1;
                 arr[x1][y2].up = 0;
                 arr[x1][y3].right = 0;
                 return;
            }
        }
        //靠右
        if(x1 == 1)
        {
            if(y1 == 3)
            {
                 arr[1][2].up = 0;
                 arr[1][3].left = 0;
                 arr[2][4].right = 0;
                  arr[2][2].up = 1; 
                 arr[1][4].up = 0;
                 arr[1][5].left = 0;
                  arr[2][4].up = 1; 
                return ;
            }
            if(y1 == 5)
            {
                   arr[x1][y1-1].up = 0;
                   arr[x1][y1].left = 0;
                  arr[x1+1][y1-1].up = 1;
                   arr[x1+1][y2].right = 0;
                   arr[x1][y2].up = 0;
                   arr[x1][y3].left = 0;
                   arr[x1+1][y2].up = 1;
                return ;
            }
            if(y1 == 2 || y1 == 4)
            {
                arr[2][y1].right = 0;
                arr[1][y1].up = 0;
                arr[1][y2].left = 0;
                arr[2][y1].up = 1;
                arr[2][y3].right = 0;
                arr[1][y3].up = 0;
                arr[2][y3].up = 1;
                return;
            }
        }


        //靠中    待测
        
        if(y1 == 1)
        {
            arr[x1-1][y1].up = 1;
            arr[x1-1][y2].up = 1;
            arr[x1-1][y3].up = 1;
            arr[x1+1][y3].down = 1;
            arr[x1+1][y3+1].down = 1;
            arr[x1+1][y2].down = 1;

            arr[x1-1][y1].left = 0;
            arr[x1-1][y3].left = 0;
            arr[x1+1][y2].right = 0;

            arr[x1][y1].left = 0;
            arr[x1][y3].left = 0;
            arr[x1][y2].right = 0;

            return ;
        }

        if(y1 == 3 || y1 == 5)
        {
            arr[x1-1][y3].down = 1;
            arr[x1-1][y2].down = 1;
            arr[x1-1][y1].down = 1;
            arr[x1+1][y1-1].up = 1;
            arr[x1+1][y1].up = 1;
            arr[x1+1][y2].up = 1;
            arr[x1-1][y1].left = 0;
            arr[x1-1][y3].left = 0;
            arr[x1][y1].left = 0;
            arr[x1][y3].left = 0;
            arr[x1+1][y2].right = 0; 
            arr[x1][y2].right = 0;
        }

        if(y1 == 2 || y1 ==4)
        {
            arr[x1-1][y3].down = 1;
            arr[x1-1][y2].down = 1;
            arr[x1-1][y1].down = 1;
            arr[x1+1][y1-1].up = 1;
            arr[x1+1][y1].up = 1;
            arr[x1+1][y2].up = 1;
            arr[x1+1][y1].right = 0; 
            arr[x1+1][y3].right = 0;
            arr[x1][y1].right = 0;
            arr[x1][y3].right = 0;
            arr[x2-1][y2].left = 0;
            arr[x2][y2].left = 0;
        }
    }   
}


int main() 
{
    int x1, x2, x3;
    int y1, y2, y3;
    
    // 读取6个整数输入
    cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;

    // 初始化网格所有方向为0
    for (int i = 1; i <= 9; i++)
    {
        for (int j = 1; j <= 7; j++)
        {
            arr[i][j].up = 0;
            arr[i][j].down = 0;
            arr[i][j].left = 0;
            arr[i][j].right = 0;
            arr[i][j].ray = 0;
        }
    }

    // 根据行列规则设置方向属性
    for (int i = 1; i <= 9; i++)
    {
        for (int j = 1; j <= 7; j++)
        {
            if (j % 2 == 1)  // 奇数列规则
            {
                arr[i][j].left = 1;
                if (i == 9)  // 最底部行的特殊处理
                {
                    arr[i][j].left = 0;
                    arr[i][j].up = 1;
                    if(j = 7)
                    {
                        arr[i][j].up = 0;
                    }
                }
            }
            else  // 偶数列规则
            {
                arr[i][j].right = 1;
                if (i == 1)  // 最顶部行的特殊处理
                {
                    arr[i][j].right = 0;
                    arr[i][j].up = 1;

                }
            }
        }
    }
    arr[9][7].left = 0;  // 注意：j=9可能超出实际使用的1-7列，建议检查逻辑
    arr[x1][y1].ray = 1;
    arr[x2][y2].ray = 1;
    arr[x3][y3].ray = 1;
    
    pro(arr,x1,y1,x2,y2,x3,y3);  // 现在参数类型匹配

    // 按列输出所有有效方向
    for (int j = 1; j <= 7; j++)
    {
        for (int i = 1; i <= 9; i++)
        {
            if (arr[i][j].down)  cout << "d";
            if (arr[i][j].up)    cout << "u";
            if (arr[i][j].left)  cout << "l";
            if (arr[i][j].right) cout << "r";
            cout<<" ";
        }
        cout << endl;  // 每列结束后换行
    }

    return 0;
}
