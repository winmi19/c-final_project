#include <iostream>              // 输入输出库：cin、cout、endl、ostream
#include <string>                // 字符串库：string、getline、to_string
#include <fstream>               // 文件流库：ifstream 读取文件，ofstream 写入文件
#include <iomanip>               // 输出格式控制：fixed、setprecision
#include <limits>                // 获取数据类型的极限值，这里用于清空输入缓冲区

using namespace std;             // 使用 std 命名空间，之后不用每次写 std::cout 等


/* ==================== 1. 常量定义 ==================== */
const int MAX_DORMS = 50;         // const 表示常量，定义后不能修改；最多管理50间宿舍
const int MAX_APPLIANCES = 20;    // 每间宿舍最多登记20台电器



/* ==================== 2. 电器抽象基类 ==================== */
// class 用于定义一个类。类相当于设计图，对象是根据设计图创建的具体实例。
// Appliance 是基类（父类），用来描述各种电器共有的属性和行为。
class Appliance
{
protected:                       // protected：本类及其派生类可以直接访问，普通外部代码不行
    string name;                 // 电器名称，例如“电脑”
    double power;                // 额定功率（W）；double 可以保存小数
    int type;                    // 类型编号：1电热器、2空调、3电脑；保存文件时用于区分类别

public:                          // public：外部代码也可以访问这些成员

    // 构造函数：名称与类名相同，没有返回值，创建对象时自动执行。
    // n、p、t 是传入的参数，name、power、type 是对象自己的成员变量。
    Appliance(string n, double p, int t)
    {
        name = n;                // 将传进来的名称保存到当前对象中
        power = p;
        type = t;
    }

    // 普通成员函数（getter）：让外部通过函数读取受保护的成员。
    string getName() const       // 函数末尾 const：承诺不通过该函数修改对象的普通成员
    {
        return name;             // return 将名称返回给调用者，并结束本函数
    }

    int getType() const
    {
        return type;             // 返回电器类型编号，注意它与名称不是同一回事
    }

    // virtual 表示虚函数，允许通过基类指针调用派生类实现。
    // = 0 表示纯虚函数：这里规定接口，不提供实现。没有默认实现，子类必须重写
   //有纯虚函数，抽象类，不能直接创建对象；运行时候多态-->同样的函数调用方式，产生不同的行为
    virtual bool isLegal() const = 0;   // 判断电器是否合规

    virtual double getPower() const = 0; // 返回额定功率；派生类必须实现此接口才能成为具体类

   //析构函数，前面加~
    virtual ~Appliance()
    {
    }
};


/* ==================== 3. 电热器类 ==================== */
class Heater : public Appliance
{
public:

   
    Heater(string n, double p) : Appliance(n, p, 1)
    {
    }

    bool isLegal() const  //虽然没写virtual,依旧是虚函数
    {
        return false;//违规
    }

    double getPower() const
    {
        return power;            // power 是继承自 Appliance 的 protected 成员
    }
};


/* ==================== 4. 空调类 ==================== */
class AirConditioner : public Appliance
{
public:

    AirConditioner(string n, double p) : Appliance(n, p, 2) // 空调Type为2
    {
    }

    bool isLegal() const
    {
        return true;             // 空调是合规电器
    }

    double getPower() const
    {
        return power;            // 返回当前空调对象的额定功率
    }
};


/* ==================== 5. 电脑类 ==================== */
class Computer : public Appliance
{
public:

    Computer(string n, double p) : Appliance(n, p, 3) // 类型固定为3
    {
    }

    bool isLegal() const
    {
        return true;             // 电脑是合规电器
    }

    double getPower() const
    {
        return power;
    }
};

// 三个派生类都有同名的 isLegal() 函数，调用的时候不同的对象，会有不一样的返回值。---》运行时多态



/* ==================== 6. 宿舍类 ==================== */
class Dorm
{
public:                          

    string room;                 // 宿舍号使用字符串

    double startReading[13];     // 月初电表读数数组；下标1~12存放12个月的数据
    double endReading[13];       // 月末电表读数数组；下标0不使用
    bool recorded[13];           // 记录每个月是否录入过电表读数

    Appliance *appliances[MAX_APPLIANCES];    // 电器指针数组：每个元素保存一个电器对象的地址。applicance是抽象类，不能直接创建对象
 

    int applianceCount;          // 当前已经登记的电器数量

    Dorm()                       // 默认构造函数
    {
        room = "";                            // 空字符串，没有宿舍号目前
        applianceCount = 0;                   //未登记电器

        for(int i = 0; i < 13; i++)   
        {
            startReading[i] = 0;                              // 初始化月初读数,初始化月末读数, 默认各月均未录入
            endReading[i] = 0;                             
            recorded[i] = false;                           
        }

        // 这里单独用 recorded 区分“未录入”和“已经录入但用电量为0”。
        for(int i = 0; i < MAX_APPLIANCES; i++)
        {
            appliances[i] = NULL; // NULL 表示空指针，目前不指向任何对象，地址为0
        }
    }


    // 成员函数：登记一台新电器。
    bool addAppliance(int type, string name, double power)
    {
        if(applianceCount >= MAX_APPLIANCES) // 判断数组是否已经存满，避免下标越界
        {
            return false;         // 达到上限，立即退出本函数
        }

        if(type == 1)
        {
            appliances[applianceCount] = new Heater(name, power);
            // new 在动态存储区创建一个 Heater 对象，自动调用其构造函数，  
            // 然后返回该对象的地址，将地址存入基类 指针数组。
            // 比如 applianceCount=0 时，就将第一台电器的地址放在 appliances[0]。
        }
        else if(type == 2)
        {
            appliances[applianceCount] = new AirConditioner(name, power); // 创建空调对象
        }
        else if(type == 3)
        {
            appliances[applianceCount] = new Computer(name, power);       // 创建电脑对象
        }
        else
        {
            return false;         // 类型无效，不创建电器
        }

        applianceCount++;         // ++ 表示加1，为下一台电器准备新的数组位置

        return true;              // 登记成功。返回 true 表示成功，返回 false 表示失败。
    }

    double getUsage(int month) const
    {
        return endReading[month] - startReading[month]; // 用电量（度）= 月末读数 - 月初读数
    
    }

    // 运算符重载
    // const Dorm &other 是常量引用，不修改other;const表示当前对象不被修改；
    bool operator<(const Dorm &other) const
    {
        return room < other.room;     // 比较两个宿舍号字符串；例如“A101”<“A102”
    }

    ~Dorm()                          // Dorm 析构函数：宿舍对象销毁时自动执行
    {
        for(int i = 0; i < applianceCount; i++)
        {
            delete appliances[i]; // 与前面的 new 配对，销毁电器对象并释放动态内存
            // 因为 Appliance 的析构函数是 virtual，所以可以通过基类指针正确删除派生类对象。！！！！！！！
        }
    }
};
// 注意：Dorm 持有通过 new 创建的对象，不能随意按值复制 Dorm。
// 默认复制只会复制指针地址，可能造成两个 Dorm 重复 delete 同一个对象。
// 本程序排序只交换宿舍指针，不交换或复制 Dorm 对象，因此避免了这一问题。


/* ==================== 7. 电费计算类 ==================== */
class BillCalculator
{
private:                         // private：只能由本类的成员等有访问权限的代码直接访问

    double limit1;               // 第一档用电上限（默认100度）
    double limit2;               // 第二档用电上限（默认200度）

    double price1;               // 第一档每度电价格
    double price2;               // 第二档每度电价格
    double price3;               // 第三档每度电价格

    int month;                   // 当前计算月份，供只接收一个 Dorm 参数的 calc 函数使用

public:

    BillCalculator()             // 默认构造函数，创建计费对象时设置初始值
    {
        limit1 = 100;
        limit2 = 200;

        price1 = 0.5;
        price2 = 0.8;
        price3 = 1.2;

        month = 1;                // 默认计算1月份
    }

    void loadPrice()              
    {
        ifstream fin("price.txt"); // 创建输入文件流 fin，尝试打开价格配置文件，用于读取数据  ！！！！

        if(!fin)                  // !fin 表示文件流未处于正常状态
        {
            ofstream fout("price.txt");                  // 输出流对象fout，文件名()

            if(fout)                                     // 判断输出文件是否成功打开
            {
                fout << limit1 << " " << limit2 << endl; // 第一行：两档用电量上限；输出到文件里面
                fout << price1 << " " << price2
                     << " " << price3 << endl;          // 第二行：三档电价

                fout.close();                           // close() 关闭文件流
            }
            else
            {
                cout << "无法创建电价配置文件！" << endl; // cout 输出到终端，fout 输出到文件
            }

            return;             
        }

        double l1, l2, p1, p2, p3; // 临时变量：先将文件的数据读到这里，检查无误后再修改对象

        // >> 是流提取运算符，连续读取5个数据，空格和换行均可作为分隔符。
        // 整个 if 条件检查文件是否成功读取这5个数。
        if(fin >> l1 >> l2 >> p1 >> p2 >> p3)
        {
            if(l1 > 0 && l2 > l1 &&
               p1 > 0 && p2 >= p1 && p3 >= p2)
            {
                // && 表示逻辑与，所有条件都为真时才设置
                limit1 = l1;
                limit2 = l2;

                price1 = p1;
                price2 = p2;
                price3 = p3;     // 全部检查通过后，正式更新计费参数
            }
            else
            {
                cout << "电价参数错误，使用默认电价。" << endl;
            }
        }
        else
        {
            cout << "配置文件格式错误，使用默认电价。" << endl;
        }

        fin.close();             // 读取完成，关闭输入文件
    }

    void setMonth(int m)
    {
        month = m;               // 通过公开函数设置月份
    }

    // 真正执行阶梯电价的计算函数。usage 是用电量（度）。
    double calculate(double usage) const
    {
        double money;            // 用于保存计算结果

        if(usage <= limit1)
        {
            money = usage * price1; // 不超过100度，全部使用第一档价格
        }
        else if(usage <= limit2)
        {
            money = limit1 * price1
                  + (usage - limit1) * price2; // 前100度按第一档，超出100度的部分按第二档
            // 例如150度：100*0.5 + 50*0.8 = 90元
        }
        else
        {
            money = limit1 * price1
                  + (limit2 - limit1) * price2
                  + (usage - limit2) * price3;
            
        }

        return money;            // 返回电费金额，本函数不负责输出
    }


    // 函数重载：函数名字相同，但参数列表不同，编译器根据传入参数选择函数。
    // 重载1：只传一个宿舍对象，计算当前 month 月份电费。
    double calc(const Dorm &dorm) const
    {
        if(!dorm.recorded[month]) 
        {
            return -1;           
        }

        return calculate(dorm.getUsage(month)); // 先取宿舍该月用电量，再调用 calculate 计算电费
    }

    // 重载2：传入宿舍对象和季度编号，计算整个季度电费。
    double calc(const Dorm &dorm, int quarter) const
    {
        if(quarter < 1 || quarter > 4)       // 合规性判断
        {
            return -1;
        }

        int startMonth = (quarter - 1) * 3 + 1;
        // 季度换算：第1季→1月，第2季→4月，第3季→7月，第4季→10月。

        double total = 0;        // 季度电费累计值，初始为0

        for(int i = startMonth; i < startMonth + 3; i++) // 依次处理该季度的三个月
        {
            if(!dorm.recorded[i])
            {
                return -1;         // 只要有一个月未录入，就不能计算完整季度电费
            }

            total += calculate(dorm.getUsage(i)); // += 等价于 total = total + 本月电费
            // 每个月分别计算阶梯电价后相加，而不是把三个月的用电量直接套入单月电价。
        }

        return total;
    }
};


/* ==================== 8. 全局变量 ==================== */
Dorm dorms[MAX_DORMS];             // 创建50个 Dorm 对象，程序启动时分别自动调用默认构造函数

int dormCount = 0;                 // 实际登记宿舍数

BillCalculator calculator;        // 创建一个计费对象，自动调用 BillCalculator 的默认构造函数
// 这里没有使用 new：这两个全局对象/数	组在程序结束时会自动销毁。


/* ==================== 9. 输入检查函数 ==================== */ 
//检查整数
int readInt(int minValue, int maxValue) // 接收两个参数，表示允许输入的整数范围。然后函数接受一个输入值，必须在闭区间范围内。
{
    int value;

    while(true)                 
    {
        if(cin >> value)         
        {
            if(value >= minValue && value <= maxValue) // 检查是否处于规定范围内，闭区间
            {
                return value;    // 合法则返回，不再循环
            }
        }

        // 例如用户输入字母 abc，cin 无法读取整数，会进入失败状态。
        cin.clear();             // 清除 cin 的错误标记，使它能够继续读取   
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        // ignore 用来丢弃输入缓冲区中的字符。
        // numeric_limits<streamsize>::max() 代表极大的字符数量，
        // '\n' 是换行符；一直丢弃到换行或达到上限，清掉本行错误输入。
        // clear 只恢复状态，不会自动删除导致出错的字符，所以两句配合使用。ai辅助------

        cout << "输入有误，请重新输入：";
    }
}

//检查非负小数
double readNumber()               // 封装读取非负小数的逻辑，避免多个业务函数重复写检查代码
{
    double value;

    while(true)
    {
        if(cin >> value)
        {
            if(value >= 0)       // 允许0，例如月初电表读数可能为0
            {
                return value;
            }
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "输入有误，请重新输入：";
    }
}



/* ==================== 10. 查找宿舍 ==================== */
int findDorm(string room)        // 传入要找的宿舍号，返回数组下标
{
    for(int i = 0; i < dormCount; i++) 
    {
        if(dorms[i].room == room) 
        {
            return i;            
        }
    }

    return -1;                   // -1 表示没找到
}

int selectDorm()                 // 让用户输入宿舍号，并调用 findDorm 查找
{
    string room;

    cout << "请输入宿舍号：";
    cin >> room;                 

    int index = findDorm(room);  // index 是查找到的宿舍所在数组位置

    if(index == -1)
    {
        cout << "没有找到该宿舍！" << endl;
    }

    return index;                
}


/* ==================== 11. 添加宿舍 ==================== */
//对应功能1
void addDorm()
{
    if(dormCount >= MAX_DORMS)
    {
        cout << "宿舍数量已达到上限！" << endl;
        return;                  // 容量已满，提前退出
    }

    string room;

    cout << "请输入新宿舍号：";
    cin >> room;

    if(findDorm(room) != -1)      //调用寻找函数
    {
        cout << "该宿舍已经存在！" << endl;
        return;
    }

    dorms[dormCount].room = room; // 数组中的 Dorm 对象已经创建好，只需设置空闲位置的宿舍号
   

    dormCount++;                 // 实际登记数量加1

    cout << "宿舍添加成功！" << endl;
}


/* ==================== 12. 录入电表读数 ==================== */
//功能2
void inputReading()
{
    int index = selectDorm();    // 让用户选择宿舍，得到下标

    if(index == -1)
    {
        return;                  // 宿舍不存在，不能继续访问 dorms[-1]
    }

    cout << "请输入月份(1-12)：";
    int month = readInt(1, 12);  // 使用输入检查函数，防止月份数组下标越界

    if(dorms[index].recorded[month]) // 如果对应月份数据已录入，recorded 为 true
    {
        cout << "该月已有数据，是否覆盖？(1.是 0.否)：";

        if(readInt(0, 1) == 0)
        {
            return;              // 选择0代表不覆盖，原数据保持不变！！！！！！！！！！！！
        }
    }

    cout << "请输入月初电表读数：";
    double start = readNumber(); // 临时变量，先检查，再存到宿舍对象中  ！！！！！！存了嘛？

    cout << "请输入月末电表读数：";
    double end = readNumber();

    if(end < start)              // 不合规数据处理
    {
        cout << "月末读数不能小于月初读数！" << endl;
        return;
    }

    dorms[index].startReading[month] = start; // 根据宿舍下标与月份下标定位并存入月初读数
    dorms[index].endReading[month] = end;
    dorms[index].recorded[month] = true;     // 标记该月份的数据已录入

    calculator.setMonth(month);  // 设置要计算的月份，否则 calc(dorm) 可能计算另一个月

    cout << fixed << setprecision(2); // fixed 固定小数格式；setprecision(2) 保留小数点后两位

    cout << "录入成功！" << endl;

    cout << "本月用电量："
         << dorms[index].getUsage(month)    // 通过对象调用 Dorm 的成员函数
         << " 度" << endl;

    cout << "本月电费："
         << calculator.calc(dorms[index])   // 只有一个实参，选择 calc 的第1种重载（按月份）
         << " 元" << endl;
}


/* ==================== 13. 登记电器 ==================== */
//功能3
void registerAppliance()
{
    int index = selectDorm();  //首先选择宿舍

    if(index == -1)
    {
        return;
    }

    if(dorms[index].applianceCount >= MAX_APPLIANCES)  //合规判读
    {
        cout << "该宿舍电器数量已达到上限！" << endl;
        return;
    }

    cout << "1.电热器" << endl;
    cout << "2.空调" << endl;
    cout << "3.电脑" << endl;

    cout << "请选择电器类型：";
    int type = readInt(1, 3);

    string name;

    cout << "请输入电器名称：";
    getline(cin >> ws, name);
    // getline 读取一整行，可以读取含空格的电器名称。cin不能读空格
    // ws 是流操纵符，先消耗前面残留的空白字符（如上一次 cin >> 后的换行）。
    // 否则直接 getline 可能读到上次输入留下的空行。   ------ai辅助生成理解 

    cout << "请输入额定功率(W)：";
    double power = readNumber();

    if(power <= 0)
    {
        cout << "额定功率必须大于0！" << endl;
        return;
    }

    if(!dorms[index].addAppliance(type, name, power))
    {
        // 首先执行 Dorm 的 addAppliance （添加电器）成员函数，内部根据类型 new 对应电器对象。创建失败，输出。
        cout << "电器登记失败！" << endl;
        return;
    }

    int n = dorms[index].applianceCount - 1; // 登记后数量已经加1，因此最后一个对象下标=数量-1

    Appliance *p = dorms[index].appliances[n]; // p 是基类指针，保存刚登记的派生类对象地址
  
    cout << "电器登记成功！" << endl;

    
    if(p->isLegal())
    {
        cout << "该电器符合宿舍用电规定。" << endl;
    }
    else
    {
        cout << "警告：发现违规电器！" << endl;

        cout << "电器名称：" << p->getName() << endl;   
        cout << "额定功率：" << p->getPower() << " W" << endl; 
    }
}


/* ==================== 14. 显示违规电器 ==================== */

// ostream 是输出流的类型，cout 是输出流对象，ofstream 也是一种输出流。
// ostream &out 是输出流引用，能直接使用传进来的输出流，因此可同时支持屏幕和文件输出。
// const Dorm &dorm 是对宿舍的常量引用，不需要复制宿舍对象。
void showIllegal(ostream &out, const Dorm &dorm)
{
    int count = 0;               // 统计违规电器数量

    for(int i = 0; i < dorm.applianceCount; i++)
    {
        Appliance *p = dorm.appliances[i]; // 依次取得每台电器的地址

        if(!p->isLegal())         // 返回 false 才代表违规；经过 ! 取反后条件成立
        {
            out << p->getName()
                << "(" << p->getPower() << "W) "; // 把名称和功率写入调用者指定的输出流

            count++;
        }
    }

    if(count == 0)
    {
        out << "无";             // 遍历结束且没有违规电器时，才输出“无”
    }
}


/* ==================== 15. 显示宿舍月度信息 ==================== */
// 这里也使用 ostream &out，使同一个函数可以用于终端显示和生成报表。   -----ai辅助
// month 是本次需要显示的月份。
void showMonth(ostream &out, const Dorm &dorm, int month)
{
    calculator.setMonth(month);  // 更新全局 calculator 对象内部的计算月份

    out << fixed << setprecision(2); // 对传入的输出流设置小数显示格式，不影响实际存储精度

    out << "宿舍号：" << dorm.room;

    if(dorm.recorded[month])     // 判断该月是否存在电表读数
    {
        out << "  用电量：" << dorm.getUsage(month) << "度";
        out << "  电费：" << calculator.calc(dorm) << "元";
        // calc(dorm) 使用前面通过 setMonth 设置的月份。
    }
    else
    {
        out << "  用电量及电费：未录入"; // 不把未录入误显示成0度、0元
    }

    out << "  当前违规电器：";

    showIllegal(out, dorm);      // 将同一个输出流传下去：若 out 是文件流，违规信息也写入文件

    out << endl;                 // 换行，并刷新输出流缓冲区
}


/* ==================== 16. 独立比较函数 ==================== */
// 独立函数：定义在类外部，而不是某个类的成员。
// 接收两个宿舍的常量引用，返回 true 表示 a 应当排在 b 前面。  --ai辅助
bool compareByBill(const Dorm &a, const Dorm &b)
{
    double billA = calculator.calc(a); // 计算宿舍 a 在当前查询月份的电费
    double billB = calculator.calc(b); // 计算宿舍 b 在当前查询月份的电费

    if(billA == billB)             // 电费相等时需要一个次要排序规则
    {
        return a < b;             // 调用 Dorm 重载的 operator<，按照宿舍号升序
        // a < b 实际相当于 a.operator<(b)。
    }

    return billA > billB;         // a 电费比 b 高时，让 a 排前面，从而实现降序排列
    // 未录入的月份 calc 返回 -1；合法电费为非负数，所以未录入的记录会排到最后。
}


/* ==================== 17. 排序查询 ==================== */
void sortQuery(int mode)         // mode=1 按宿舍号升序；2=按照电费降序    --ai辅助
{
    cout << "请输入查询月份(1-12)：";

    int month = readInt(1, 12);

    calculator.setMonth(month);  // 之后比较电费时都使用同一个月份

    Dorm *order[MAX_DORMS];      // 局部指针数组：每个元素可以保存一个 Dorm 对象的地址
    // 和 dorms 不同，order 并不是创建50个新的宿舍对象。
    // 这里的作用类似于“排列顺序表”：排序时仅更改地址的顺序，原始宿舍数据不移动。

    for(int i = 0; i < dormCount; i++)
    {
        order[i] = &dorms[i];    // 取地址；把第 i 个宿舍的地址放进 order[i]
    }
    

    // 冒泡排序：每次比较相邻两个元素，需要时交换。
    for(int i = 0; i < dormCount - 1; i++) // 外层控制轮数，最多进行 n-1 趟
    {
        for(int j = 0; j < dormCount - 1 - i; j++) // 内层控制相邻比较，已排好的尾部无需再比较
        {
            bool needSwap = false;  // 用于记录这两个相邻元素是否应该交换

            if(mode == 1)
            {
                // * 在这里表示解引用：通过指针取得它所指向的 Dorm 对象。
                // order[j] 是指针，*order[j] 则表示对应的宿舍。
                // 如果后一个宿舍号比前一个小，就应当交换，使较小的排前面。
                needSwap = (*order[j + 1] < *order[j]);
            }
            else
            {
                // 比较后一个宿舍与前一个宿舍，若后者（j+1）电费更高，
                // 或电费相同且后者房号更小，就返回 true，进行交换。
                needSwap = compareByBill(
                    *order[j + 1], *order[j]);
            }

            if(needSwap)         // 只有需要交换时才执行以下三个赋值语句
            {
                Dorm *temp = order[j]; // 临时指针：先保存前一个地址，避免被覆盖

                order[j] = order[j + 1]; // 把后一个地址移到前面
                order[j + 1] = temp;     // 把原先前一个地址移到后面，完成交换
                // 交换的是指针存放的地址，不会复制宿舍或宿舍的电器。
            }
        }
    }

    cout << "\n====== " << month << "月用电查询 ======" << endl;


    for(int i = 0; i < dormCount; i++)
    {
        showMonth(cout, *order[i], month);
        // 第1个参数 cout：输出到终端。
        // 第2个参数 *order[i]：按排序后的地址取得宿舍对象（函数以引用接收）。
        // 第3个参数 month：要显示的月份。
    }
    // order 是局部数组，函数结束后自动销毁；它只保存地址，不拥有任何宿舍对象，
    // 因此不能 delete order[i]。这些宿舍是全局 dorms 数组的元素，不是 new 创建的。
}


/* ==================== 18. 季度电费查询 ==================== */
void quarterQuery()
{
    cout << "请输入季度(1-4)：";

    int quarter = readInt(1, 4);

    cout << "\n====== 第" << quarter
         << "季度电费统计 ======" << endl;

    cout << fixed << setprecision(2);

    for(int i = 0; i < dormCount; i++) // 遍历所有已登记宿舍
    {
        double money = calculator.calc(dorms[i], quarter);
        //函数重载，调用第二个函数calc

        cout << "宿舍号：" << dorms[i].room;

        if(money < 0)            // 检查 calc 返回的错误标记（-1）
        {
            cout << "  季度数据不完整" << endl;
        }
        else
        {
            cout << "  季度电费：" << money << "元" << endl;
        }
    }
}


/* ==================== 19. 生成月度报表 ==================== */!!!!!!!!!!!!!!!!!!!!!
void exportReport()
{
    cout << "请输入报表月份(1-12)：";

    int month = readInt(1, 12);

    string filename = "report_" + to_string(month) + ".txt";
    // to_string 将整数转换为 string，例如 3 转为 "3"。字符串拼接
  
    ofstream fout(filename.c_str()); // c_str() 将 string 转为以空字符结尾的 C 风格字符串指针
    // 打开相对路径 filename，默认创建或覆盖当前工作目录中的同名报表文件。
    // 运行时的当前工作目录不一定是 .cpp 源代码所在的目录。

    if(!fout)                    // 检查文件能否成功打开
    {
        cout << "报表文件创建失败！" << endl;
        return;
    }

    double totalUsage = 0;       // 当前有记录宿舍的总用电量
    double totalMoney = 0;       // 当前有记录宿舍的总电费
    int recordedCount = 0;       // 已录入该月电表数据的宿舍数量

    calculator.setMonth(month);

    fout << fixed << setprecision(2); // 设置文件中数值显示为小数点后两位

    fout << "========== 宿舍月度用电报表 ==========" << endl;
    fout << "统计月份：" << month << "月" << endl;
    fout << "宿舍总数：" << dormCount << endl;
    fout << endl;

    for(int i = 0; i < dormCount; i++)
    {
        // 复用第15部分的 showMonth 函数。
        // 之前传 cout 会写到终端，现在传 fout 则会写到报表文件。
        showMonth(fout, dorms[i], month);

        if(dorms[i].recorded[month])
        {
            totalUsage += dorms[i].getUsage(month); // 各宿舍用电量累计
            totalMoney += calculator.calc(dorms[i]); // 各宿舍电费累计

            recordedCount++;    // 只统计已经录入该月份的宿舍
        }
    }

    fout << endl;

    fout << "已录入宿舍：" << recordedCount << endl;
    fout << "未录入宿舍：" << dormCount - recordedCount << endl;

    fout << "总用电量：" << totalUsage << "度" << endl;
    fout << "总电费：" << totalMoney << "元" << endl;

    fout.close();               // 关闭报表文件，完成写入

    cout << "报表已生成：" << filename << endl; // 文件内容已经写到 fout，这里只在终端提示文件名称
}


/* ==================== 20. 显示电器登记信息 ==================== */
void showAppliances()
{
    int index = selectDorm();

    if(index == -1)
    {
        return;
    }

    Dorm &d = dorms[index];      // 引用：d 是该宿舍对象的另一个名字，不创建副本

    cout << "\n宿舍号：" << d.room << endl;
    cout << "电器数量：" << d.applianceCount << endl;

    for(int i = 0; i < d.applianceCount; i++)
    {
        Appliance *p = d.appliances[i]; // 取得每台电器的地址，*

        cout << i + 1 << ". "    // 用户看到的编号从1开始，而数组下标从0开始
             << p->getName()
             << "  功率：" << p->getPower() << "W";

        if(p->isLegal())         // 多态：不需要在这里重新用 type 判断电器类别
        {
            cout << "  合规" << endl;
        }
        else
        {
            cout << "  违规" << endl;
        }
    }
}


/* ==================== 21. 保存宿舍数据 ==================== */！！！！！！！！！！！！！！
// 文件持久化：程序运行时的数组、对象在内存中；程序退出会丢失。
// 将这些数据写入文本文件，下一次启动便可以重新读取并创建对象。
// 注意这里保存的是电器的类型、名称、功率等实际数据，而不是电器的内存地址。
void saveData()
{
    ofstream fout("dorm_data.txt"); // 打开文件进行写入：不存在则创建，存在则默认覆盖其内容

    if(!fout)
    {
        cout << "数据保存失败！" << endl;
        return;
    }

    fout << setprecision(15);    // 默认浮点格式下，输出最多15位有效数字，减少保存时的精度损失

    fout << dormCount << endl;   // 文件第一行：实际宿舍数量，让加载函数知道要读几个宿舍

    for(int i = 0; i < dormCount; i++) // 外层循环：依次写每间已登记宿舍
    {
        Dorm &d = dorms[i];      // 引用原有对象，避免复制 Dorm 和其中的电器指针

        fout << d.room << endl;  // 每间宿舍首先保存宿舍号

        // 按月份依次保存12个月的电表数据，顺序固定。
        for(int j = 1; j <= 12; j++)
        {
            fout << d.recorded[j] << " "   // bool 默认以0或1保存：0表示未录入，1表示已录入
                 << d.startReading[j] << " " // 月初读数
                 << d.endReading[j] << endl; // 月末读数
            // 例如 1 1200 1350 表示已录入，月初1200、月末1350。
        }

        fout << d.applianceCount << endl; // 保存电器数量，加载函数据此决定读取多少个电器

        for(int j = 0; j < d.applianceCount; j++)
        {
            Appliance *p = d.appliances[j]; // 取得第 j 台电器

            fout << p->getType() << " "
                 << p->getPower() << endl; // 第一行：电器类型编号和功率，用空格分隔

            fout << p->getName() << endl; // 第二行：电器的完整名称，可含空格
            // 只保存基本信息即可；isLegal() 的结果不用额外保存，
            // 因为下次加载时会按类型重新创建相应派生类，自动恢复对应规则。
        }
    }
    // 一间宿舍的数据顺序：宿舍号 → 12行读数 → 电器数量 → 每台电器的2行数据。
    // saveData 写入顺序必须与下面 loadData 的读取顺序完全对应。

    fout.close();

    if(fout)                     // 关闭后检查流状态，确认写入/关闭未报告失败
    {
        cout << "宿舍数据保存成功！" << endl;
    }
    else
    {
        cout << "宿舍数据保存失败！" << endl;
    }
}


/* ==================== 22. 加载宿舍数据 ==================== */！！！！！！！！！！！！！！
// 与 saveData 对应，按相同的数据格式读取。
// 返回 true 表示程序可以继续运行；返回 false 表示文件内容格式错误。
bool loadData()
{
    ifstream fin("dorm_data.txt"); // 尝试打开宿舍历史数据文件，仅用于读取

    if(!fin)                     // 无法打开文件时，按首次运行的情况处理
    {
        return true;
        // 原代码不区分文件不存在与无权限等其他打开失败原因。
    }

    int count;

    if(!(fin >> count))          // 读取第一行的宿舍总数；读取失败则整个表达式取反后为 true
    {
        return false;
    }

    if(count < 0 || count > MAX_DORMS) // 防止文件中的数量不合法而导致后续数组越界
    {
        return false;
    }

    for(int i = 0; i < count; i++)
    {
        Dorm &d = dorms[i];      // 当前要恢复数据的宿舍对象（在全局数组中已经构造）

        if(!(fin >> d.room))    // 先读取宿舍号
        {
            return false;
        }

        // 接下来按照保存时的顺序读取12个月的电表记录。
        for(int j = 1; j <= 12; j++)
        {
            if(!(fin >> d.recorded[j]
                     >> d.startReading[j]
                     >> d.endReading[j]))
            {
                return false;    // 某个字段缺失或数据类型不符，不能继续加载
            }

            if(d.startReading[j] < 0 ||
               d.endReading[j] < d.startReading[j])
            {
                return false;    // 检查电表数据是否合理
            }
        }

        int number;              // 临时变量，保存这间宿舍记录的电器数量

        if(!(fin >> number))
        {
            return false;
        }

        if(number < 0 || number > MAX_APPLIANCES)
        {
            return false;        // 电器数量不能超过数组容量
        }

        for(int j = 0; j < number; j++) // 依次恢复每台电器
        {
            int type;
            double power;
            string name;

            if(!(fin >> type >> power)) // 读取电器的类型编号和功率
            {
                return false;
            }

            if(!getline(fin >> ws, name)) // 跳过残留空白后读取一整行名称（保留中间的空格）
            {
                return false;
            }

            if(power <= 0)
            {
                return false;    // 文件中额定功率应为正数
            }

            if(!d.addAppliance(type, name, power))
            {
                // 使用第6部分已经写好的 addAppliance，根据 type 重新 new 相应派生类对象。
                // 此函数还会更新 applianceCount，所以这里不需要手动设置电器数量。
                // 上一次运行的内存地址已经无效，必须创建新的电器对象并取得新的地址。
                return false;
            }
        }
    }

    dormCount = count;          // 整个文件按预期读完后，再更新全局已登记宿舍数量

    fin.close();                // 关闭输入文件

    cout << "历史宿舍数据加载成功！" << endl;

    return true;
    // 如果中途遇到坏数据返回 false，main 会直接退出；
    // 全局 Dorm 对象析构时会释放之前已成功创建的电器。
}


/* ==================== 23. 主函数 ==================== */
int main()
{
    //前文，全局 dorms 数组和 calculator 对象的构造函数已经执行。
    calculator.loadPrice();      // 先加载或创建价格配置文件 price.txt

    if(!loadData())              // 再加载宿舍历史数据文件 dorm_data.txt
    {
        cout << "历史数据文件格式错误，程序退出。" << endl;
        return 1;                // main 返回非0值表示程序异常结束
    }

    int choice;                  // 保存用户输入的菜单编号

    while(true)                  // 不断显示菜单，直到用户选择0退出
    {
        // << 可以连续使用，将多个字符串或变量依次输出。
        // 每个 \n 表示换行，多个 cout 字符串拼在一起显示整个菜单。
        cout << "\n====== 宿舍电费计算与用电统计系统 ======\n"
             << "1.添加宿舍        2.录入电表读数\n"
             << "3.登记电器        4.按宿舍号查询\n"
             << "5.按电费排序      6.季度电费查询\n"
             << "7.生成月度报表    8.查看电器信息\n"
             << "9.保存数据        0.保存并退出\n";

        cout << "当前宿舍数量：" << dormCount << endl;

        cout << "请选择功能：";

        choice = readInt(0, 9);  // 等待用户输入0~9之间的合法整数

       
        switch(choice)
        {
            case 1:
                addDorm();           // 第11部分：添加宿舍
                break;

            case 2:
                inputReading();      // 第12部分：录入电表读数并计算月度电费
                break;

            case 3:
                registerAppliance(); // 第13部分：登记电器并判断合规性
                break;

            case 4:
                sortQuery(1);        // 第17部分：mode=1，按宿舍号升序查询
                break;

            case 5:
                sortQuery(2);        // 第17部分：mode=2，按电费降序查询
                break;

            case 6:
                quarterQuery();      // 第18部分：查询季度电费
                break;

            case 7:
                exportReport();      // 第19部分：生成月度报表文件   ！！！！
                break;

            case 8:
                showAppliances();    // 第20部分：查看指定宿舍所有电器  
                break;

            case 9:
                saveData();          // 第21部分：保存数据，但不退出程序 ！！！！
                break;

            case 0:
                saveData();          // 退出前先尝试保存数据
                cout << "系统已退出！" << endl;
                return 0;           
                // 全局 Dorm 对象会自动析构，释放 new 创建的电器对象。
        }
    }

    return 0;                   
}


