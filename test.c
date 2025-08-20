#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define max 3
#define price 1

int b = 0;

typedef struct {
    int day;
    int hour;
    int min;
} TIME; // 时间节点

typedef struct {
    char num[10]; // 车牌号
    TIME time;    // 停车时间
    int n;        // 在停车场中的位置
} information;

// 栈节点定义
typedef struct node {
    information data;
    struct node *next;
} stacknode;

stacknode *top1, *top2; // top1为停车场，top2为暂存区

// 队列结构定义
typedef struct {
    stacknode *front, *rear;
} LQueue;

LQueue *Q;

// 队列初始化
LQueue *InitQ() {
    LQueue *Q = (LQueue *)malloc(sizeof(LQueue));
    stacknode *p = (stacknode *)malloc(sizeof(stacknode));
    p->next = NULL;
    Q->front = Q->rear = p;
    return Q;
}

// 栈初始化
stacknode *Init() {
    return NULL; // 初始时，栈为空
}

// 将车辆加入候车道的函数
LQueue *wait(LQueue *q, stacknode *s) {
    s->next = NULL;
    q->rear->next = s;
    q->rear = s;
    return q;
}

// 车辆进入停车场的函数
stacknode *into(stacknode *top1, LQueue *Q) {
    stacknode *p = (stacknode *)malloc(sizeof(stacknode));
    if (p == NULL) {
        printf("内存分配失败！\n");
        return top1;
    }

    printf("请输入车牌号：\n");
    scanf("%s", p->data.num);
    time_t t = time(NULL);
    struct tm *timeinfo = localtime(&t);

    p->data.time.day = timeinfo->tm_mday;
    p->data.time.hour = timeinfo->tm_hour;
    p->data.time.min = timeinfo->tm_min;
    p->data.n = ++b;

    if (b > max) {
        printf("停车场已满，请进入候车道等待。\n");
        wait(Q, p);
        return top1;
    }

    p->next = top1;
    top1 = p;
    printf("车辆已进入停车场！\n");
    printf("车牌号为%s的车辆进场时间为：%d日%d点%d分\n", p->data.num, p->data.time.day, p->data.time.hour, p->data.time.min);

    return top1;
}

// 检查候车区是否为空的函数
int EmptyLQ(LQueue *q) {
    return (q->front == q->rear) ? 0 : 1;
}

// 候车区出队的函数
stacknode *outQ(LQueue *q) {
    if (q->front->next == NULL) {
        return NULL;
    }

    stacknode *p = q->front->next;
    if (p == q->rear) { // 如果候车区只有一辆车
        q->rear = q->front;
    } else {
        q->front->next = p->next;
    }
    p->next = NULL;
    return p;
}

// 候车区车辆进入停车场的函数
stacknode *LQinto(stacknode *p, stacknode *top1) {
    p->next = top1;
    top1 = p;
    return top1;
}

// 车辆计费函数
int expense(stacknode *q, int x1, int x2, int x3) {
    int w = (x1 * 24 + x2 - (q->data.time.day * 24 + q->data.time.hour)) * price + (x3 > q->data.time.min ? 1 : 0);
    return w;
}

// 车辆驶出停车场的函数
stacknode *leave(stacknode *top1, char str[], LQueue *Q) {
    if (top1 == NULL) {
        printf("停车场为空！\n");
        return top1;
    }

    stacknode *q = top1, *prev = NULL;
    while (q != NULL && strcmp(str, q->data.num) != 0) {
        prev = q;
        q = q->next;
    }

    if (q == NULL) {
        printf("错误：没有该车辆！\n");
        return top1;
    }

    // 计算费用
    time_t t = time(NULL);
    struct tm *timeinfo = localtime(&t);
    int day = timeinfo->tm_mday, hour = timeinfo->tm_hour, min = timeinfo->tm_min;
    int fee = expense(q, day, hour, min);

    // 从栈中移除车辆
    if (prev == NULL) { // 车辆在顶部
        top1 = q->next;
    } else {
        prev->next = q->next;
    }
    free(q);

    // 检查候车区是否有车辆
    if (EmptyLQ(Q)) {
        stacknode *p = outQ(Q);
        if (p != NULL) {
            top1 = LQinto(p, top1);
        }
    } else {
        b--;
    }

    printf("车牌号为%s的车辆出场时间为：%d/%d %d:%d\n", str, day, hour, min);
    printf("停车费用：%d\n", fee);

    return top1;
}

// 显示停车场信息的函数
void showtop1(stacknode *top1) {
    printf("停车场车辆信息：\n");
    if (top1 == NULL) {
        printf("停车场无车辆。\n");
    } else {
        printf("车牌号    进场时间    位置\n");
        while (top1 != NULL) {
            printf("%s    %d/%d %d:%d    位置 %d\n", top1->data.num, top1->data.time.day, top1->data.time.hour, top1->data.time.min, top1->data.n);
            top1 = top1->next;
        }
    }
}

// 显示候车道车辆信息的函数
int showLQ(LQueue *Q) {
    stacknode *p = Q->front->next;
    if (p == NULL) {
        printf("候车道无车辆。\n");
        return 0;
    }

    printf("候车道车辆信息：\n");
    while (p != NULL) {
        printf("车牌号: %s\n", p->data.num);
        p = p->next;
    }

    return 1;
}

int main() {
    Q = InitQ();
    top1 = Init();
    top2 = Init();
    int choice;

    printf("#####################################\n");
    printf("       停车场管理系统\n");
    printf("1. 车辆进入停车场\n");
    printf("2. 车辆离开停车场\n");
    printf("3. 显示所有停车场车辆\n");
    printf("4. 显示所有候车道车辆\n");
    printf("5. 退出\n");
    printf("#####################################\n");

    do {
        printf("请输入您的选择（1-5）：");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                top1 = into(top1, Q);
                break;
            case 2:
                printf("请输入要离开的车辆的车牌号:");
                char str[10];
                scanf("%s", str);
                top1 = leave(top1, str, Q);
                break;
            case 3:
                showtop1(top1);
                break;
            case 4:
                showLQ(Q);
                break;
            case 5:
                exit(0);
                break;
            default:
                printf("输入无效，请重新输入（1-5）：");
                break;
        }
    } while (choice != 5);

    return 0;
}

