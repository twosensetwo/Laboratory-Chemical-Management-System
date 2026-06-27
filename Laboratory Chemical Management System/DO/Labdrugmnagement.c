#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
// 日期结构体定义
typedef struct
{
    int year;
    int month;
    int day;
} Date;
// 药品链表定义
typedef struct Drug
{
    char name[50];       // 药品名称
    int id;              // 药品编号
    Date buyDate;        // 购买日期
    Date expirationDate; // 过期日期
    char buyer[50];      // 购买者
    float price;         // 价格
    char location[50];   // 存放位置
    struct Drug *next;
} Drug;
Drug *head = 0; // 创建头节点
// 函数声明
Date getCurrentDate();                    // 获取当前日期
int compareDates(Date date1, Date date2); // 比较两个日期的大小
int isExpired(Date exp);                  // 判断药品是否过期
void safeRead(char *buffer, int size);    // 安全读取输入
int readInt(const char *prompt);          // 读取整数输入
Drug *createDrug();                       // 创建一个新的药品节点
void addDrug();                           // 添加药品
void viewall();                           // 查看所有药品
void searchDrug();                        // 搜索药品
void updateDrug();                        // 更新药品信息
void deleteDrug();                        // 删除药品
void viewExpiredDrugs();                  // 查看过期药品
void saveToFile();                        // 保存到文件
void loadFromFile();                      // 从文件加载
void freeList();                          // 释放链表内存
// 函数主题体部分
// 工具函数
Date getCurrentDate() // 获取当前日期
{
    time_t t = time(NULL);                      // 获取当前时间
    struct tm *tm_info = localtime(&t);         // 将时间转换为本地时间结构体
    Date currentDate;                           // 定义一个 Date 结构体变量来存储当前日期
    currentDate.year = tm_info->tm_year + 1900; // tm_year 是从 1900 年开始计算的，所以需要加上 1900
    currentDate.month = tm_info->tm_mon + 1;    // tm_mon 是从 0 开始计算的，所以需要加上 1
    currentDate.day = tm_info->tm_mday;         // tm_mday 是当前月份的第几天
    return currentDate;
}

int compareDates(Date date1, Date date2) // 比较两个日期的大小
{
    if (date1.year != date2.year)
        return date1.year - date2.year;

    if (date1.month != date2.month)
        return date1.month - date2.month;

    if (date1.day != date2.day)
        return date1.day - date2.day;
    return 0; // 如果两个日期完全相同，返回 0
}

// 判断是否为闰年
int isLeapYear(int year)
{
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

// 校验日期是否合法
int isValidDate(int year, int month, int day)
{
    if (year < 1 || month < 1 || month > 12 || day < 1)
        return 0;

    // 每个月的天数表（2月先按平年28天处理）
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // 如果是闰年，2月改为29天
    if (isLeapYear(year))
    {
        daysInMonth[2] = 29;
    }

    return day <= daysInMonth[month];
}

Date readDate(const char *prompt)
{
    char line[100];
    Date d;

    while (1)
    {
        printf("%s", prompt);
        safeRead(line, sizeof(line));

        int y, m, day;
        // 尝试解析3个整数，必须恰好是3个
        if (sscanf(line, "%d %d %d", &y, &m, &day) == 3)
        {
            if (isValidDate(y, m, day))
            {
                d.year = y;
                d.month = m;
                d.day = day;
                return d;
            }
            else
            {
                printf("Invalid date! Please enter a real date (e.g., 2026 06 27).\n");
            }
        }
        else
        {
            printf("Invalid format! Please enter three numbers: YYYY MM DD.\n");
        }
    }
}

int isExpired(Date exp)
{ // 判断药品是否过期
    Date now = getCurrentDate();
    return compareDates(exp, now) < 0;
}

void safeRead(char *buffer, int size)
{
    fgets(buffer, size, stdin);
    size_t len = strlen(buffer);
    // 如果末尾是换行符，说明读取了整行，直接去掉换行符返回
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        // 输入过长，清空剩余字符直到换行符
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}

int readInt(const char *prompt)
{ // 读取整数输入
    char line[100];
    int val;
    while (1)
    {
        printf("%s", prompt);
        safeRead(line, sizeof(line));
        if (sscanf(line, "%d", &val) == 1)
            return val;
        printf("Invalid integer, please retry.\n");
    }
}

float readFloat(const char *prompt)
{
    char line[100];
    float val;
    while (1)
    {
        printf("%s", prompt);
        safeRead(line, sizeof(line));
        if (sscanf(line, "%f", &val) == 1)
            return val;
        printf("Invalid number, please retry.\n");
    }
}

void pressEnterToContinue() {
    printf("\nPress ENTER to continue...");
    fflush(stdout);
    while (getchar() != '\n'); // 等待回车
}

void freeList()
{
    Drug *p = head->next; // 从头节点的下一个节点开始释放
    while (p != NULL)
    {
        Drug *tmp = p; // 暂存当前节点
        p = p->next;   // 指针后移，指向下一个要处理的节点
        free(tmp);     // 释放当前节点内存
    }
    head->next = NULL; // 头指针置空，避免野指针
}
// 功能函数主体
Drug *createDrug() // 创建一个新的药品节点
{
    Drug *newDrug = (Drug *)malloc(sizeof(Drug));
    if (newDrug == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    printf("Enter drug name: ");
    safeRead(newDrug->name, sizeof(newDrug->name));
    newDrug->id = readInt("Enter drug ID: "); // 清除换行符
    newDrug->buyDate = readDate("Enter purchase date (YYYY MM DD): ");
    newDrug->expirationDate = readDate("Enter expiration date (YYYY MM DD): ");
    printf("Enter buyer name: ");
    safeRead(newDrug->buyer, sizeof(newDrug->buyer));
    newDrug->price = readFloat("Enter price: ");
    printf("Enter storage location: ");
    safeRead(newDrug->location, sizeof(newDrug->location));
    newDrug->next = NULL; // 初始化 next 指针为 NULL
    return newDrug;
}

void addDrug() // 添加药品
{
    Drug *newDrug = createDrug();
    if (newDrug == NULL)
    {
        return; // 内存分配失败，直接返回
    }
    // 头插法插入新药品
    newDrug->next = head->next;
    head->next = newDrug;
    printf("Drug added successfully!\n");
}

void viewall() // 查看所有药品
{
    if (head->next == NULL)
    {
        printf("No drugs available.\n");
        return;
    }
    int count = 1;
    Drug *current = head->next; // 从头节点的下一个节点开始遍历
    printf("Drug List:\n");
    while (current != NULL)
    {
        printf("count:%d, Name: %s, ID: %d, Buy Date: %04d-%02d-%02d, Expiration Date: %04d-%02d-%02d, Buyer: %s, Price: %.2f, Location: %s\n",
               count,
               current->name, current->id,
               current->buyDate.year, current->buyDate.month, current->buyDate.day,
               current->expirationDate.year, current->expirationDate.month, current->expirationDate.day,
               current->buyer, current->price, current->location);
        current = current->next;
        count++;
    }
}

void searchDrug()
{
    if (head->next == NULL)
    {
        printf("no drugs!\n");
        return;
    }
    int choice = readInt("Search by name enter 1, search by ID enter 2: ");
    if (choice == 1)
    {
        char keyword[50];
        printf("Please enter a drug name keyword (fuzzy search supported): ");
        safeRead(keyword, sizeof(keyword));

        // 检查是否为空字符串
        if (strlen(keyword) == 0)
        {
            printf("Search keyword cannot be empty!\n");
            return;
        }
        Drug *p = head->next;
        int found = 0;
        printf("\n--- Fuzzy Match Results ---\n");
        while (p != NULL)
        {
            if (strstr(p->name, keyword) != NULL)
            {
                found++;
                printf("find%d\nName: %s, ID: %d, Buy Date: %04d-%02d-%02d, Expiration Date: %04d-%02d-%02d, Buyer: %s, Price: %.2f, Location: %s\n",
                       found, p->name, p->id,
                       p->buyDate.year, p->buyDate.month, p->buyDate.day,
                       p->expirationDate.year, p->expirationDate.month, p->expirationDate.day,
                       p->buyer, p->price, p->location);
            }
            p = p->next;
        }
        if (!found)
        {
            printf("have not find drug with '%s' \n", keyword);
        }
    }
    else if (choice == 2)
    {
        int id = readInt("Please enter the drug ID:");
        Drug *p = head->next;
        while (p != NULL)
        {
            if (p->id == id)
            {
                printf("Name: %s, ID: %d, Buy Date: %04d-%02d-%02d, Expiration Date: %04d-%02d-%02d, Buyer: %s, Price: %.2f, Location: %s\n",
                       p->name, p->id,
                       p->buyDate.year, p->buyDate.month, p->buyDate.day,
                       p->expirationDate.year, p->expirationDate.month, p->expirationDate.day,
                       p->buyer, p->price, p->location);
                return;
            }
            p = p->next;
        }
        printf("without this drug\n");
    }
    else
    {
        printf("Invalid selection\n");
    }
}
void updateDrug()
{
    if (head->next == NULL)
    {
        printf("No drugs found\n");
        return;
    }
    int id = readInt("Please enter the drug ID:");
    Drug *p = head->next;
    while (p != NULL)
    {
        if (p->id == id)
        {
            printf("\nOld information:\n");
            printf("Name: %s\n", p->name);
            printf("ID: %d\n", p->id);
            printf("Buy Date: %04d-%02d-%02d\n",
                   p->buyDate.year, p->buyDate.month, p->buyDate.day);
            printf("Expiration Date: %04d-%02d-%02d\n",
                   p->expirationDate.year, p->expirationDate.month, p->expirationDate.day);
            printf("Buyer: %s\n", p->buyer);
            printf("Price: %.2f\n", p->price);
            printf("Location: %s\n", p->location);
            // ---------- 修改名称 ----------
            printf("Enter new name (or ENTER to skip): ");
            char input[50];
            safeRead(input, sizeof(input));
            if (strlen(input) > 0)
            {
                strcpy(p->name, input);
            }
            // ---------- 修改购买日期 ----------
            printf("Enter new purchase date (YYYY MM DD) or ENTER to skip: ");
            char line1[100];
            safeRead(line1, sizeof(line1));
            if (strlen(line1) > 0)
            {
                int y, m, d;
                if (sscanf(line1, "%d %d %d", &y, &m, &d) == 3)
                {
                    if (isValidDate(y, m, d))
                    {
                        p->buyDate.year = y;
                        p->buyDate.month = m;
                        p->buyDate.day = d;
                    }
                    else
                    {
                        printf("Invalid date, keeping old value.\n");
                    }
                }
                else
                {
                    printf("Invalid date format, keeping old value.\n");
                }
            }
            // ---------- 修改过期日期 ----------
            printf("Enter new expired date (YYYY MM DD) or ENTER to skip: ");
            char line[100];
            safeRead(line, sizeof(line));
            if (strlen(line) > 0)
            {
                int y, m, d;
                if (sscanf(line, "%d %d %d", &y, &m, &d) == 3)
                {
                    if (isValidDate(y, m, d))
                    {
                        p->expirationDate.year = y;
                        p->expirationDate.month = m;
                        p->expirationDate.day = d;
                    }
                    else
                    {
                        printf("Invalid date, keeping old value.\n");
                    }
                }
                else
                {
                    printf("Invalid date format, keeping old value.\n");
                }
            }
            printf("Enter new buyer name (or ENTER to skip): ");
            safeRead(input, sizeof(input));
            if (strlen(input) > 0)
            {
                strcpy(p->buyer, input);
            }
            printf("Enter new price (or ENTER to skip): ");
            safeRead(line, sizeof(line));
            if (strlen(line) > 0)
            {
                float price;
                if (sscanf(line, "%f", &price) == 1)
                {
                    p->price = price;
                }
                else
                {
                    printf("Invalid price format, keeping old value.\n");
                }
            }
            printf("Enter new location (or ENTER to skip): ");
            safeRead(input, sizeof(input));
            if (strlen(input) > 0)
            {
                strcpy(p->location, input);
            }
            printf("Drug information updated successfully!\n");
            return; // 修改完成，直接退出函数
        }
        p = p->next;
    }
    printf("No drug found with ID %d.\n", id);
}

void deleteDrug()
{
    if (head->next == NULL)
    {
        printf("No drugs found.\n");
        return;
    }
    int id = readInt("Please enter the drug ID: "); // 清掉输入缓冲区的换行符
    Drug *prev = head;                    // 前一个节点
    Drug *current = head->next;           // 当前节点
    while (current != NULL)
    {
        if (current->id == id)
        {
            prev->next = current->next; // 删除当前节点
            free(current);              // 释放内存
            printf("Drug with ID %d deleted successfully.\n", id);
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("No drug found with ID %d.\n", id);
}
void viewExpiredDrugs()
{
    if (head->next == NULL)
    {
        printf("drug information is enmpty\n");
        return;
    }

    int found = 0;
    Drug *p = head->next;
    printf("\n--- Expired Drugs ---\n");
    while (p != NULL)
    {
        if (isExpired(p->expirationDate))
        {
            found++;
            printf("Name: %s, ID: %d, Buy Date: %04d-%02d-%02d, Expiration Date: %04d-%02d-%02d, Buyer: %s, Price: %.2f, Location: %s\n",
                   p->name, p->id,
                   p->buyDate.year, p->buyDate.month, p->buyDate.day,
                   p->expirationDate.year, p->expirationDate.month, p->expirationDate.day,
                   p->buyer, p->price, p->location);
        }
        p = p->next;
    }
    if (found != 0)
    {
        printf("finding %d Drugs have expired\n", found);
        return;
    }
    printf("No expired drugs found.\n");
}

void saveToFile()
{
    if (head->next == NULL)
    {
        printf("No drugs \n");
        return;
    }

    FILE *file = fopen("drugs.txt", "w");
    if (file == NULL)
    {
        perror("failed to open file");
        return;
    }

    Drug *p = head->next;
    while (p != NULL)
    {
        fprintf(file, "%s|%d|%04d-%02d-%02d|%04d-%02d-%02d|%s|%.2f|%s\n",
                p->name, p->id,
                p->buyDate.year, p->buyDate.month, p->buyDate.day,
                p->expirationDate.year, p->expirationDate.month, p->expirationDate.day,
                p->buyer, p->price, p->location);
        p = p->next;
    }
    fclose(file);
    printf("The infomation have saved in drugs.txt \n");
}

void loadFromFile()
{
    FILE *file = fopen("drugs.txt", "r");
    if (file == NULL)
    {
        perror("failed to open file");
        return;
    }

    freeList(); // 清空现有链表
    char line[256];
    while (fgets(line, sizeof(line), file))
    {
        Drug *newDrug = (Drug *)malloc(sizeof(Drug));
        if (newDrug == NULL)
        {
            printf("Memory allocation failed!\n");
            fclose(file);
            return;
        }
        int matched = sscanf(line, "%49[^|]|%d|%d-%d-%d|%d-%d-%d|%49[^|]|%f|%49[^\n]",
                             newDrug->name, &newDrug->id,
                             &newDrug->buyDate.year, &newDrug->buyDate.month, &newDrug->buyDate.day,
                             &newDrug->expirationDate.year, &newDrug->expirationDate.month, &newDrug->expirationDate.day,
                             newDrug->buyer, &newDrug->price, newDrug->location);
        if (matched != 11)
        {
            printf("Warning: Skipping malformed line: %s", line);
            free(newDrug); // 释放已分配内存，避免泄漏
            continue;
        }
        if (!isValidDate(newDrug->buyDate.year, newDrug->buyDate.month, newDrug->buyDate.day) ||
            !isValidDate(newDrug->expirationDate.year, newDrug->expirationDate.month, newDrug->expirationDate.day))
        {
            printf("Warning: Invalid date in line, skipping: %s", line);
            free(newDrug);
            continue;
        }
        newDrug->next = head->next;
        head->next = newDrug;
    }
    fclose(file);
    printf("The infomation have loaded from drugs.txt \n");
}
int main()
{
    head = (Drug *)malloc(sizeof(Drug));
    if (head == NULL)
    {
        printf("Memory allocation for sentinel failed!\n");
        return 1;
    }
    head->next = NULL;
    loadFromFile(); 
    int choice;
    while (1)
    {
        printf("*************************************\n");
        printf("*                                   *\n");
        printf("*        Drug Management System     *\n");
        printf("*                                   *\n");
        printf("*************************************\n");
        printf("*                MENU               *\n");
        printf("*1. Add a new drug                  *\n"); // 添加新药品
        printf("*2. View all drugs                  *\n"); // 查看所有药品
        printf("*3. Search for a drug(by name or ID)*\n"); // 搜索药品
        printf("*4. Update drug information         *\n"); // 更新药品信息
        printf("*5. Delete a drug(by ID)            *\n"); // 删除药品
        printf("*6. View out-of-date drugs          *\n"); // 查看过期药品
        printf("*7. Save to file                    *\n"); // 保存到文件
        printf("*8. Load from file                  *\n"); // 从文件加载
        printf("*9. Exit                            *\n"); // 退出
        printf("*************************************\n");
        choice = readInt("Please select an option: ");
        switch (choice)
        {
        case 1:
            addDrug();
            pressEnterToContinue();
            break;
        case 2:
            viewall();
            pressEnterToContinue();
            break;
        case 3:
            searchDrug();
            pressEnterToContinue();
            break;
        case 4:
            updateDrug();
            pressEnterToContinue();
            break;
        case 5:
            deleteDrug();
            pressEnterToContinue();
            break;
        case 6:
            viewExpiredDrugs();
            pressEnterToContinue();
            break;
        case 7:
            saveToFile();
            pressEnterToContinue();
            break;
        case 8:
            loadFromFile();
            pressEnterToContinue();
            break;
        case 9:
            if (head->next != NULL)
            {
                printf("\nData exists. Do you want to save to file before exiting? (y/n): ");
                char ch;
                scanf(" %c", &ch);
                getchar();
                if (ch == 'y' || ch == 'Y')
                {
                    saveToFile(); // 自动保存到 drugs.txt
                }
            }
            printf("Thank you for using the system. Goodbye!\n");
            freeList();
            free(head);  // 释放哨兵节点内存
            head = NULL; // 避免悬空指针
            return 0;
        default: // 处理无效输入
            printf("Invalid option, please choose 1-9.\n");
            break;
        }
    }
    return 0;
}