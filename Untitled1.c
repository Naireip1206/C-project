/* ============================================================
 * 学生信息管理系统 · v0「数组版」（带文件存储）
 *   对应「设计框架」开发路线第 1 步 + 第 3 步：不存结构体，用平行数组 + 文件保存。
 *
 * 这个版本用的知识：
 *   变量 / if / for / while / 一维数组 / 二维字符数组 / 函数 / 文件读写
 *
 * 数据怎么存（平行数组）：
 *   下标相同 = 同一个学生
 *     id[0]  name[0]  score[0]  -> 第 1 个学生
 *     id[1]  name[1]  score[1]  -> 第 2 个学生
 *   只有下标 0 .. count-1 的格子是有效的。
 *
 * 数据怎么保存：
 *   students.txt（存放在程序运行时所在的目录，一行一个学生）：
 *     1001 张三 88.5
 *     1002 李四 92.0
 *   启动时自动读回来；菜单 8 手动保存；选 0 退出时自动保存。
 *
 * 编译：gcc -Wall -Wextra -std=c17 student_sys_v0.c -o student_sys_v0.exe
 * 用法：按菜单提示输入选项编号，回车。
 *
 * 项目代码结构介绍
 *
 * 一 界面部分
 * 二 学生信息
 * 三 文件存取
 * 
 *
 * ============================================================ */
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>        /* Windows 下用来把控制台切到 UTF-8，中文不乱码 */
#endif

#define MAX_STUDENTS 666    /* 最多能放 666 个学生（所有数组都按这个开） */
#define NAME_LEN 30         /* 一个名字最多 29 字节 + 结尾 '\0' 占 1 字节 */
#define DATA_FILE "students.txt"   /* 存档文件名（存在程序运行时所在的目录） */

typedef struct {
    char id [666];
    char name [666];
    char sex [666];
    int age;
    float score;
}Student;

/* 函数原型：先告诉编译器「后面有这么几个函数」，main 才能写在它们前面 */
void print_menu(void);
void clear_input_buffer(void);
void print_table_header(void);
void print_student_line(int no, int id, const char name[], float score);
void show_all(const int id[], char name[][NAME_LEN], const float score[], int count);
int  find_index(const int id[], int count, int target);
int  add_student(int id[], char name[][NAME_LEN], float score[], int count);
int  del_student(int id[], char name[][NAME_LEN], float score[], int count);
void search_student(const int id[], char name[][NAME_LEN], const float score[], int count);
void modify_student(int id[], char name[][NAME_LEN], float score[], int count);
void sort_by_score(int id[], char name[][NAME_LEN], float score[], int count);
void show_stats(const float score[], int count);
int  load_data(int id[], char name[][NAME_LEN], float score[]);
int  save_data(const int id[], char name[][NAME_LEN], const float score[], int count);

//界面部分//

void print_menu(void)
{
    printf("======================学生信息管理系统======================\n");
    printf(" 1.录入信息\n");
    printf(" 2.显示所有信息\n");
    printf(" 3.按学号查找\n");
    printf(" 4.按学号修改\n");
    printf(" 5.按学号删除\n");
    printf(" 6.成绩排序\n");
    printf(" 7.成绩统计\n");
    printf(" 8.保存数据\n");
    printf(" 0.退出\n");
    printf("===========================================================\n");
}

void clear_input_buffer(void)//这个是为了把scanf的缓存清除掉，防止输入错误导致数据炸缸:)这一段会多次引用罢==//
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void print_table_header(void)//这个是为了打印表头的函数，方便后续打印学生信息//
{
    printf("\n%-4s %-10s %-16s %s\n", "No.", "ID", "Name", "Score");
    printf("--------------------------------------------\n");
}

void print_student_line(int no, int id, const char name[], float score)//这个地方打印了学生的各种信息//
{
    printf("%-4d %-10d %-16s %.1f\n", no, id, name, score);
}

//数据处理//
int find_index(const int id[], int count, int target)//这个函数是为了查找学生的学号，返回下标//
{
    int i;

    for (i = 0; i < count; i++) {
        if (id[i] == target) {
            return i;               //返回下标//
        }
    }
    return -1;                      //没找到：返回 -1（约定的「没找到」标记，不是有效下标）//
}

//接下来开始写录入了//
int add_student(int id[], char name[][NAME_LEN], float score[], int count)
{
    int new_id;
    char new_name[NAME_LEN];
    float new_score;

    if (count >= MAX_STUDENTS) {
        printf("人数已满（最多 %d 人），无法再添加。\n", MAX_STUDENTS);
        return count;
    }

    printf("请输入学号（整数）：");
    if (scanf("%d", &new_id) != 1) {
        printf("学号必须是整数，本次录入取消。\n");
        clear_input_buffer();
        return count;
    }
    if (find_index(id, count, new_id) != -1) {   /* 学号不能重复 */
        printf("学号 %d 已经存在，本次录入取消。\n", new_id);
        return count;
    }
//为了保护数组不被污染，这里加了一个判断，如果错误就直接返回，不会录入，类似于缓存//
    printf("请输入姓名（不含空格）：");
    if (scanf("%29s", new_name) != 1) {
        printf("姓名读取失败，本次录入取消。\n");
        clear_input_buffer();
        return count;
    }
    printf("请输入 C 语言成绩（0~100）：");
    if (scanf("%f", &new_score) != 1) {
        printf("成绩必须是数字，本次录入取消。\n");
        clear_input_buffer();
        return count;
    }
    if (new_score < 0 || new_score > 100) {
        printf("成绩必须在 0~100 之间，本次录入取消。\n");
        return count;
    }

//这一段是为了把输入的学生信息录入到数组中，最后返回新的学生人数，其实我也不知道，这是VScode给我自动补全的注释:P//
    id[count] = new_id;
    strcpy(name[count], new_name);   /* 字符串不能写 name[count] = new_name，要用 strcpy 复制 */
    score[count] = new_score;
    count++;                         /* 人数 +1 */
    printf("录入成功，当前共 %d 人。\n", count);
    return count;                    /* 把新人数交回 main 的 count */
}

//接下来写查找
void search_student(const int id[], char name[][NAME_LEN], const float score[], int count)
{
    int target, idx;

    if (count == 0) {
        printf("当前没有学生记录，没法查找。\n");
        return;
    }
    printf("请输入要查找的学号：");
    if (scanf("%d", &target) != 1) {
        printf("学号必须是整数，本次查找取消。\n");
        clear_input_buffer();
        return;
    }
    idx = find_index(id, count, target);
    if (idx == -1) {
        printf("找不到学号 %d。\n", target);
    } else {
        print_table_header();
        print_student_line(idx + 1, id[idx], name[idx], score[idx]);
    }
}

//写修改
void modify_student(int id[], char name[][NAME_LEN], float score[], int count)
{
    int target, idx, field;
    char new_name[NAME_LEN];
    float new_score;

    printf("要修改的学生学号：");
    if (scanf("%d", &target) != 1) {
        printf("学号必须是整数，本次修改取消。\n");
        clear_input_buffer();
        return;
    }
    idx = find_index(id, count, target);
    if (idx == -1) {
        printf("找不到学号 %d。\n", target);
        return;
    }

    printf("当前记录：学号 %d | 姓名 %s | 成绩 %.1f\n", id[idx], name[idx], score[idx]);
    printf("改哪一项？ 1=姓名  2=成绩 ：");
    if (scanf("%d", &field) != 1) {
        printf("输入无效，本次修改取消。\n");
        clear_input_buffer();
        return;
    }

    if (field == 1) {
        printf("新姓名（不含空格）：");
        if (scanf("%29s", new_name) != 1) {
            printf("输入无效，本次修改取消。\n");
            clear_input_buffer();
            return;
        }
        strcpy(name[idx], new_name);     /* 合法才写回数组 */
        printf("修改成功。\n");
    } else if (field == 2) {
        printf("新成绩（0~100）：");
        if (scanf("%f", &new_score) != 1) {
            printf("成绩必须是数字，本次修改取消。\n");
            clear_input_buffer();
            return;
        }
        if (new_score < 0 || new_score > 100) {
            printf("成绩必须在 0~100 之间，本次修改取消。\n");
            return;
        }
        score[idx] = new_score;          /* 合法才写回数组 */
        printf("修改成功。\n");
    } else {
        printf("没有 %d 这个选项，本次修改取消。\n", field);
    }
}

//接下来写删除
int del_student(int id[], char name[][NAME_LEN], float score[], int count)
{
    int target, idx, i;

    if (count == 0) {
        printf("当前没有学生记录，没法删。\n");
        return count;
    }
    printf("请输入要删除的学号：");
    if (scanf("%d", &target) != 1) {
        printf("学号必须是整数，本次删除取消。\n");
        clear_input_buffer();
        return count;
    }
    idx = find_index(id, count, target);
    if (idx == -1) {
        printf("找不到学号 %d。\n", target);
        return count;
    }

    for (i = idx; i < count - 1; i++) {
        id[i] = id[i + 1];
        strcpy(name[i], name[i + 1]);
        score[i] = score[i + 1];
    }
    count--;
    printf("学号 %d 已删除，当前共 %d 人。\n", target, count);
    return count;
}

//写全部学生的显示
void show_all(const int id[], char name[][NAME_LEN], const float score[], int count)
{
    int i;

    if (count == 0) {
        printf("当前没有学生记录，先尝试录入一些吧。\n");
        return;
    }
    print_table_header();
    for (i = 0; i < count; i++) {
        print_student_line(i + 1, id[i], name[i], score[i]);
    }
    printf("共 %d 人。\n", count);
}

//这一段vibecoding了一个冒泡排序的函数，按成绩从高到低排序，出自DeepSeek
void sort_by_score(int id[], char name[][NAME_LEN], float score[], int count)
{
    int i, j;
    int tmp_id;
    char tmp_name[NAME_LEN];
    float tmp_score;

    if (count < 2) {
        printf("人数不足 2 人，不需要排序。\n");
        return;
    }

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (score[j] < score[j + 1]) {
                tmp_score = score[j];
                score[j] = score[j + 1];
                score[j + 1] = tmp_score;

                tmp_id = id[j];
                id[j] = id[j + 1];
                id[j + 1] = tmp_id;

                strcpy(tmp_name, name[j]);
                strcpy(name[j], name[j + 1]);
                strcpy(name[j + 1], tmp_name);
            }
        }
    }
    printf("已按成绩从高到低排序。\n");
}

//成绩统计：人数 / 平均分 / 最高分 / 最低分 / 及格人数与及格率
void show_stats(const float score[], int count)
{
    int i;
    float sum = 0;          /* 累加器必须 = 0 起手 */
    float max, min;
    int pass = 0;           /* 及格（>= 60）人数 */

    if (count == 0) {
        printf("当前没有学生记录，没法统计。\n");
        return;
    }
    max = score[0];         /* 初值用第一个，别写 0（全负数的教训） */
    min = score[0];
    for (i = 0; i < count; i++) {
        sum += score[i];
        if (score[i] > max) max = score[i];
        if (score[i] < min) min = score[i];
        if (score[i] >= 60) pass++;
    }
    printf("\n===== 成绩统计 =====\n");
    printf("人数：%d\n", count);
    printf("平均分：%.1f\n", sum / count);
    printf("最高分：%.1f\n", max);
    printf("最低分：%.1f\n", min);
    /* 注意 pass * 100.0 / count：写成 pass / count * 100 是整数除法，会得 0 */
    printf("及格人数：%d，及格率 %.1f%%\n", pass, pass * 100.0 / count);
}

//文件存取 ------------------------------------------------

//从 students.txt 读回名单，返回读到的条数；文件不存在（第一次运行）返回 0
int load_data(int id[], char name[][NAME_LEN], float score[])
{
    FILE *fp;
    char line[256];                 /* 一行文字最多 255 个字符 */
    int count = 0;

    fp = fopen(DATA_FILE, "r");     /* "r"：只读方式打开 */
    if (fp == NULL) {
        return 0;                   /* 还没有存档文件，当空名单，不算错 */
    }
    /* fgets 一次读一整行；sscanf 把这行按 3 个字段拆进临时变量。
       sscanf 返回「成功拆出了几个字段」，等于 3 才算一条有效记录，坏行自动跳过 */
    while (count < MAX_STUDENTS && fgets(line, sizeof(line), fp) != NULL) {
        int   t_id;
        char  t_name[NAME_LEN];
        float t_score;

        if (sscanf(line, "%d %29s %f", &t_id, t_name, &t_score) == 3) {
            id[count] = t_id;
            strcpy(name[count], t_name);
            score[count] = t_score;
            count++;
        }
    }
    fclose(fp);                     /* 用完一定要关 */
    return count;
}

//把名单保存到 students.txt：一行一个学生，字段用空格隔开
//  文件长这样：  1001 张三 88.5
//返回 1 = 保存成功，0 = 失败
int save_data(const int id[], char name[][NAME_LEN], const float score[], int count)
{
    FILE *fp;
    int i;

    fp = fopen(DATA_FILE, "w");     /* "w"：只写；文件不存在就新建，存在就清空重写 */
    if (fp == NULL) {
        printf("无法打开 %s 进行保存。\n", DATA_FILE);
        return 0;
    }
    for (i = 0; i < count; i++) {
        /* fprintf 和 printf 用法一样，只是第一个参数是文件指针 */
        fprintf(fp, "%d %s %.1f\n", id[i], name[i], score[i]);
    }
    fclose(fp);                     /* 关的时候数据才真正写进磁盘 */
    printf("已保存 %d 条记录到 %s。\n", count, DATA_FILE);
    return 1;
}


int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);   /* 输出用 UTF-8：中文正常显示 */
    SetConsoleCP(65001);         /* 输入也用 UTF-8：名字能输中文 */
#endif
    int id[MAX_STUDENTS];               /* 学号：整数 */
    char name[MAX_STUDENTS][NAME_LEN];  /* 姓名：二维字符数组，name[i] 是第 i 个人名字那一行 */
    float score[MAX_STUDENTS];          /* 成绩 */
    int count = 0;                      /* 现在一共几个学生，一开始 0 个 */
    int choice;                         /* 用户选的菜单编号 */
    int ret;                            /* scanf 的返回值，单独存在 ret 里方便判断 */
 printf(" _   _       _          _\n")  
 printf("| \ | | __ _(_)_ __ ___(_)_ __\n");     
 printf("|  \| |/ _` | | '__/ _ \ | '_ \ \n");
 printf("| |\  | (_| | | | |  __/ | |_) |\n");
 printf("|_| \_|\__,_|_|_|  \___|_| .__/ \n");
 printf("                          |_|");

    count = load_data(id, name, score);   /* 启动先读回上次保存的名单 */
    printf("已加载 %d 条学生记录。\n", count);
    

    while (1) {                         /* 主循环：一直转，直到选 0 或输入结束 */
        print_menu();
        printf("请输入选项编号：");
        ret = scanf("%d", &choice);

        if (ret == EOF) {               /* 输入流结束（管道到头 / 按了 Ctrl+Z）：退出，别死循环 */
            printf("\n输入结束，退出。\n");
            return 0;
        }
        if (ret != 1) {                 /* 不是整数（比如打了 abc） */
            printf("输入无效，请输入菜单里的数字。\n");
            clear_input_buffer();       /* 不清掉的话下一次 scanf 还会读到同一堆字符，永远失败 */
            continue;
        }

        switch (choice) {
        case 1:
            count = add_student(id, name, score, count);   /* 返回新人数 */
            break;
        case 2:
            show_all(id, name, score, count);
            break;
        case 3:
            search_student(id, name, score, count);
            break;
        case 4:
            modify_student(id, name, score, count);
            break;
        case 5:
            count = del_student(id, name, score, count);
            break;
        case 6:
            sort_by_score(id, name, score, count);
            break;
        case 7:
            show_stats(score, count);
            break;
        case 8:
            save_data(id, name, score, count);
            break;
        case 0:
            save_data(id, name, score, count);   /* 退出前自动保存，免得忘 */
            printf("再见。\n");
            return 0;                   /* 主函数 return 0 = 正常结束 */
        default:
            printf("没有 %d 这个选项，请重新输入。\n", choice);
            break;
        }
        printf("\n");                   /* 每个功能做完空一行，菜单更好认 */
    }
    return 0;
}

