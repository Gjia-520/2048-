// 2048 小游戏 - C语言控制台版
// 功能：4x4网格数字合并游戏，达到2048即为胜利
// 操作：W/A/S/D 或方向键控制移动，Q键退出

#include <stdio.h>      // 标准输入输出库
#include <stdlib.h>     // 标准库（rand, srand等）
#include <time.h>       // 时间库（随机数种子）
#include <conio.h>      // 控制台输入库（_getch）
#include <windows.h>    // Windows API（颜色、声音）

#define SIZE 4          // 游戏网格大小（4x4）
int board[SIZE][SIZE];  // 游戏棋盘数组
int score = 0;          // 当前得分

// 函数声明
void initBoard();       // 初始化游戏棋盘
void printBoard();      // 打印游戏界面
void addRandomNum();    // 在空白位置随机生成数字
int moveLeft();         // 向左移动
int moveRight();        // 向右移动
int moveUp();           // 向上移动
int moveDown();         // 向下移动
int isGameOver();       // 判断游戏是否结束
void color(int c);      // 设置控制台文字颜色
void soundMove();       // 播放移动音效
void soundMerge();      // 播放合并音效

// 设置控制台文字颜色
// 参数：c - 颜色代码（0-15，可组合使用）
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// 播放移动音效（400Hz短音）
void soundMove() {
    Beep(400, 50);
}

// 播放合并音效（800Hz -> 1000Hz双音）
void soundMerge() {
    Beep(800, 60);
    Sleep(30);
    Beep(1000, 80);
}

// 初始化游戏棋盘
// 清空棋盘，设置随机种子，生成初始两个数字
void initBoard() {
    // 清空棋盘，所有位置设为0
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = 0;
    // 设置随机数种子为当前时间
    srand((unsigned)time(NULL));
    // 生成初始两个数字（2或4）
    addRandomNum();
    addRandomNum();
}

// 在空白位置随机生成数字
// 90%概率生成2，10%概率生成4
void addRandomNum() {
    int empty[SIZE*SIZE][2], cnt = 0;
    // 收集所有空白位置坐标
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == 0) {
                empty[cnt][0] = i;
                empty[cnt][1] = j;
                cnt++;
            }
    // 如果没有空白位置，直接返回
    if (cnt == 0) return;
    // 随机选择一个空白位置
    int r = rand() % cnt;
    // 90%概率生成2，10%概率生成4
    int val = (rand() % 10 < 9) ? 2 : 4;
    // 在选中位置放置数字
    board[empty[r][0]][empty[r][1]] = val;
}

// 打印游戏界面
// 使用Unicode边框字符绘制美观的游戏面板
void printBoard() {
    system("cls");              // 清屏
    color(15);                  // 恢复白色文字
    // 打印标题栏
    printf("╔════════════════════════════════╗\n");
    printf("║        2 0 4 8  小游戏         ║\n");
    printf("╠════════════════════════════════╣\n");
    printf("║  得 分  : %-8d             ║\n", score);
    printf("╠════════════════════════════════╣\n");

    // 逐行打印棋盘
    for (int i = 0; i < SIZE; i++) {
        color(15);
        printf("║");
        // 打印该行的上边框
        for (int j = 0; j < SIZE; j++)
            printf("╔══════╗");
        printf("║\n");

        color(15);
        printf("║");
        // 打印该行的内容
        for (int j = 0; j < SIZE; j++) {
            int val = board[i][j];
            printf("║");
            // 根据数字大小设置不同颜色
            if (val == 0) color(8);       // 空白：灰色
            else if (val == 2) color(15); // 2：白色
            else if (val == 4) color(14); // 4：黄色
            else if (val == 8) color(12); // 8：红色
            else if (val == 16) color(4); // 16：紫色
            else if (val == 32) color(13); // 32：粉色
            else if (val == 64) color(9); // 64：蓝色
            else if (val == 128) color(11); // 128：青色
            else if (val == 256) color(10); // 256：绿色
            else if (val == 512) color(3); // 512：淡绿
            else if (val == 1024) color(6); // 1024：褐色
            else if (val == 2048) color(12|16); // 2048：红底白字
            else color(13|16);            // 更大数字：粉底白字
            // 打印数字（右对齐，占5位）或空白
            if (val == 0)
                printf("      ");
            else
                printf("%5d ", val);
            color(15);                    // 恢复白色
            printf("║");
        }
        printf("║\n");

        color(15);
        printf("║");
        // 打印该行的下边框
        for (int j = 0; j < SIZE; j++)
            printf("╚══════╝");
        printf("║\n");
    }

    // 打印操作提示栏
    color(15);
    printf("╠════════════════════════════════╣\n");
    printf("║↑(上) ↓(下) ←(左) →(右) |       ║\n");
    printf("║W(上) S(下) A(左) D(右) |Q-退出 ║\n") ;
    printf("╚════════════════════════════════╝\n");
}

// 向左移动方块
// 返回值：1表示有移动，0表示无移动
int moveLeft() {
    int moved = 0;   // 标记是否发生移动
    int merged = 0;  // 标记是否发生合并
    // 逐行处理
    for (int i = 0; i < SIZE; i++) {
        int temp[SIZE] = {0};
        int pos = 0;
        // 第一步：收集非零数字到temp数组
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] != 0)
                temp[pos++] = board[i][j];
        // 第二步：合并相邻相同数字
        for (int j = 0; j < SIZE-1; j++) {
            if (temp[j] != 0 && temp[j] == temp[j+1]) {
                temp[j] *= 2;      // 合并：数字翻倍
                score += temp[j];  // 增加分数
                temp[j+1] = 0;     // 合并后原位置清零
                merged = 1;        // 标记发生合并
            }
        }
        // 第三步：重新整理数组（去除中间的0）
        pos = 0;
        int newTemp[SIZE] = {0};
        for (int j = 0; j < SIZE; j++)
            if (temp[j] != 0)
                newTemp[pos++] = temp[j];
        // 第四步：写回原数组并检查是否有变化
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] != newTemp[j]) moved = 1;
            board[i][j] = newTemp[j];
        }
    }
    // 如果发生合并，播放合并音效
    if (merged) soundMerge();
    return moved;
}

// 向右移动方块
// 返回值：1表示有移动，0表示无移动
int moveRight() {
    int moved = 0;
    int merged = 0;
    // 逐行处理（从右向左）
    for (int i = 0; i < SIZE; i++) {
        int temp[SIZE] = {0};
        int pos = SIZE - 1;
        // 收集非零数字（从右向左）
        for (int j = SIZE - 1; j >= 0; j--)
            if (board[i][j] != 0)
                temp[pos--] = board[i][j];
        // 合并相邻相同数字（从右向左）
        for (int j = SIZE - 1; j > 0; j--) {
            if (temp[j] != 0 && temp[j] == temp[j-1]) {
                temp[j] *= 2;
                score += temp[j];
                temp[j-1] = 0;
                merged = 1;
            }
        }
        // 重新整理数组
        pos = SIZE - 1;
        int newTemp[SIZE] = {0};
        for (int j = SIZE - 1; j >= 0; j--)
            if (temp[j] != 0)
                newTemp[pos--] = temp[j];
        // 写回原数组
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] != newTemp[j]) moved = 1;
            board[i][j] = newTemp[j];
        }
    }
    if (merged) soundMerge();
    return moved;
}

// 向上移动方块
// 返回值：1表示有移动，0表示无移动
int moveUp() {
    int moved = 0;
    int merged = 0;
    // 逐列处理
    for (int j = 0; j < SIZE; j++) {
        int temp[SIZE] = {0};
        int pos = 0;
        // 收集非零数字（从上向下）
        for (int i = 0; i < SIZE; i++)
            if (board[i][j] != 0)
                temp[pos++] = board[i][j];
        // 合并相邻相同数字
        for (int i = 0; i < SIZE-1; i++) {
            if (temp[i] != 0 && temp[i] == temp[i+1]) {
                temp[i] *= 2;
                score += temp[i];
                temp[i+1] = 0;
                merged = 1;
            }
        }
        // 重新整理数组
        pos = 0;
        int newTemp[SIZE] = {0};
        for (int i = 0; i < SIZE; i++)
            if (temp[i] != 0)
                newTemp[pos++] = temp[i];
        // 写回原数组
        for (int i = 0; i < SIZE; i++) {
            if (board[i][j] != newTemp[i]) moved = 1;
            board[i][j] = newTemp[i];
        }
    }
    if (merged) soundMerge();
    return moved;
}

// 向下移动方块
// 返回值：1表示有移动，0表示无移动
int moveDown() {
    int moved = 0;
    int merged = 0;
    // 逐列处理（从下向上）
    for (int j = 0; j < SIZE; j++) {
        int temp[SIZE] = {0};
        int pos = SIZE - 1;
        // 收集非零数字（从下向上）
        for (int i = SIZE - 1; i >= 0; i--)
            if (board[i][j] != 0)
                temp[pos--] = board[i][j];
        // 合并相邻相同数字（从下向上）
        for (int i = SIZE - 1; i > 0; i--) {
            if (temp[i] != 0 && temp[i] == temp[i-1]) {
                temp[i] *= 2;
                score += temp[i];
                temp[i-1] = 0;
                merged = 1;
            }
        }
        // 重新整理数组
        pos = SIZE - 1;
        int newTemp[SIZE] = {0};
        for (int i = SIZE - 1; i >= 0; i--)
            if (temp[i] != 0)
                newTemp[pos--] = temp[i];
        // 写回原数组
        for (int i = 0; i < SIZE; i++) {
            if (board[i][j] != newTemp[i]) moved = 1;
            board[i][j] = newTemp[i];
        }
    }
    if (merged) soundMerge();
    return moved;
}

// 判断游戏是否结束
// 条件：棋盘已满，且没有相邻相同数字可合并
// 返回值：1表示游戏结束，0表示游戏继续
int isGameOver() {
    // 检查是否有空白位置
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == 0) return 0;
    // 检查水平方向是否有相邻相同数字
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE-1; j++)
            if (board[i][j] == board[i][j+1]) return 0;
    // 检查垂直方向是否有相邻相同数字
    for (int j = 0; j < SIZE; j++)
        for (int i = 0; i < SIZE-1; i++)
            if (board[i][j] == board[i+1][j]) return 0;
    // 所有条件都不满足，游戏结束
    return 1;
}

// 主函数：游戏入口
int main() {
    initBoard();   // 初始化游戏
    printBoard();  // 打印初始界面

    // 游戏主循环
    while (1) {
        char key = _getch();  // 获取键盘输入（无需回车）
        int moved = 0;        // 标记是否发生移动

        // 根据按键执行移动操作
        switch (key) {
            case 'w': case 'W': case 72: moved = moveUp(); break;    // W或上箭头
            case 's': case 'S': case 80: moved = moveDown(); break;  // S或下箭头
            case 'a': case 'A': case 75: moved = moveLeft(); break;  // A或左箭头
            case 'd': case 'D': case 77: moved = moveRight(); break; // D或右箭头
            case 'q': case 'Q': color(15); return 0;                 // Q键退出
        }

        // 如果发生了有效移动
        if (moved) {
            soundMove();      // 播放移动音效
            addRandomNum();   // 在空白位置生成新数字
            printBoard();     // 刷新界面

            // 检查是否达到2048（胜利条件）
            int win = 0;
            for (int i = 0; i < SIZE && !win; i++)
                for (int j = 0; j < SIZE; j++)
                    if (board[i][j] == 2048) { win = 1; break; }
            if (win) {
                color(10);
                printf("\n恭喜！你达到了2048！得分：%d\n", score);
                color(15);
                break;
            }

            // 检查游戏是否结束
            if (isGameOver()) {
                color(12);
                printf("\n游戏结束！得分：%d\n", score);
                color(15);
                break;
            }
        }
    }
    color(15);  // 恢复默认颜色
    _getch();   // 等待用户按键
    return 0;
}
