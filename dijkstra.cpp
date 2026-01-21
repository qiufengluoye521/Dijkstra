#include<iostream>
using namespace std;
int n,e,s;//n个顶点，e条边，s是起点
const int inf=0x7fffff;
int dis[101];//dis[i]起点到i的最短距离
int cheak[101];//标记是否找到
int graph[101][101];//记录路径i->j有路径
int pre[101]; // 新增：记录每个点的前驱节点
// 递归打印路径函数
void printPath(int current) {
    if (current == s) { // 如果回溯到起点，则输出起点并开始返回
        cout << current;
        return;
    }
    if (pre[current] == 0) { // 如果没有前驱且不是起点，说明不可达
        cout << "无路径";
        return;
    }
    printPath(pre[current]); // 递归寻找上一个点
    cout << " -> " << current;
} 
int main(){
	for(int i=1;i<=100;i++){//初始无穷大
		dis[i]=inf;
        pre[i] = 0; // 初始化前驱为0
	}
	cout<<"请输入顶点数和边数："<<endl;
	cin>>n>>e;
	for(int i=1;i<=e;i++){//邻接矩阵存储
		int a,b,c;
		cout<<"请输入边的起点 终点 权重："<<endl;
		cin>>a>>b>>c;
		graph[a][b]=c;
	}
	cout<<"请输入起点："<<endl;
	cin>>s;
	dis[s]=0;//起点到起点不需要带价
	for(int i=1;i<=n;i++){
		int minn=inf,minx = -1;
		for(int j=1;j<=n;j++){
			if(dis[j]<minn&&cheak[j]==0){//寻找此点到其他点的最小距离
				minn=dis[j];
				minx=j;
			}
		}

        if (minx == -1) break; // 如果找不到可达的点，提前结束
		cheak[minx]=1;//标记到达的最小点
		// ------ 以上是本轮循环寻找最小距离点，以下更新以最小距离点为中转点的最小距离 ------
		for(int j=1;j<=n;j++){//更新以最小距离点最为中转点的最小距离
			if(graph[minx][j]>0){
				if(dis[minx]+graph[minx][j]<dis[j]){
					dis[j]=dis[minx]+graph[minx][j];
                    pre[j] = minx; // 关键：记录 j 的前驱是 minx
				}
			}
		}
	}
    cout << "\n--- 运行结果 ---" << endl;
	for(int i=1;i<=n;i++){//打印最短距离
        cout << "起点 " << s << " 到顶点 " << i << " 的最短距离为: ";
        if (dis[i] == inf) {
            cout << "不可达" << endl;
        } else {
            cout << dis[i] << " | 路径: ";
            printPath(i);
            cout << endl;
        }
    }

	return 0;
}
