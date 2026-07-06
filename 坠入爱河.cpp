#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <map>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ==================== 数据结构 ====================

struct Person {
    string name;
    string personality;   // 性格：开朗、内向、沉稳、活泼、温柔、豪爽、细腻、理性、感性
    string gender;        // 男/女
    string zodiac;        // 星座
    vector<string> hobbies;  // 兴趣爱好
    string education;     // 学历：高中、大专、本科、硕士、博士
    string birthdate;     // 出生日期
};

// ==================== 星座兼容性表（12星座配对评分 0-100） ====================
// 行=自己，列=对方：白羊金牛双子巨蟹狮子处女天秤天蝎射手摩羯水瓶双鱼
const int zodiacCompat[12][12] = {
    // 白羊 金牛 双子 巨蟹 狮子 处女 天秤 天蝎 射手 摩羯 水瓶 双鱼
    {  80,  60,  90,  50,  95,  40,  85,  55,  92,  45,  88,  35 }, // 白羊
    {  60,  85,  55,  90,  40,  88,  50,  80,  45,  92,  35,  82 }, // 金牛
    {  90,  55,  80,  60,  85,  50,  95,  45,  88,  40,  92,  55 }, // 双子
    {  50,  90,  60,  85,  55,  80,  45,  92,  40,  88,  35,  95 }, // 巨蟹
    {  95,  40,  85,  55,  80,  50,  88,  60,  92,  45,  82,  35 }, // 狮子
    {  40,  88,  50,  80,  50,  75,  55,  85,  45,  90,  35,  82 }, // 处女
    {  85,  50,  95,  45,  88,  55,  80,  60,  90,  40,  92,  42 }, // 天秤
    {  55,  80,  45,  92,  60,  85,  60,  78,  42,  88,  35,  90 }, // 天蝎
    {  92,  45,  88,  40,  92,  45,  90,  42,  82,  55,  85,  35 }, // 射手
    {  45,  92,  40,  88,  45,  90,  40,  88,  55,  82,  35,  78 }, // 摩羯
    {  88,  35,  92,  35,  82,  35,  92,  35,  85,  35,  78,  42 }, // 水瓶
    {  35,  82,  55,  95,  35,  82,  42,  90,  35,  78,  42,  80 }  // 双鱼
};

// 星座名称对应索引
const string zodiacNames[12] = {
    "白羊座", "金牛座", "双子座", "巨蟹座", "狮子座", "处女座",
    "天秤座", "天蝎座", "射手座", "摩羯座", "水瓶座", "双鱼座"
};

// 候选配偶库
const string spouseNames_male[] = {
    "张宇轩", "李浩然", "王子涵", "刘俊杰", "陈志远",
    "杨博文", "赵明哲", "黄逸飞", "周思远", "吴天磊",
    "郑嘉豪", "钱一鸣", "孙瑞霖", "朱文韬", "马永康",
    "胡景辉", "林泽宇", "何睿渊", "郭子涵", "高翰文",
    "罗浩宇", "梁嘉伟", "宋铭泽", "唐俊熙", "韩子轩",
    "曹煜城", "许博雅", "邓鸿飞", "冯建明", "彭志豪"
};

const string spouseNames_female[] = {
    "林诗涵", "王雨萱", "李思媛", "张梦琪", "陈若琳",
    "杨雪晴", "赵雅婷", "黄婉清", "周悦然", "吴佳怡",
    "郑晓萌", "钱语嫣", "孙悦宁", "朱芷若", "马思纯",
    "胡可欣", "林依晨", "何美琳", "郭欣怡", "高雅琴",
    "罗芷晴", "梁若兰", "宋清婉", "唐韵诗", "韩雨桐",
    "曹静怡", "许慧琳", "邓诗雅", "冯晓月", "彭心怡"
};

// 性格特征描述
const string personalityTraits[] = {"开朗", "内向", "沉稳", "活泼", "温柔", "豪爽", "细腻", "理性", "感性"};
const string educationLevels[] = {"高中", "大专", "本科", "硕士", "博士"};
const string hobbiesList[] = {
    "阅读", "旅行", "摄影", "烹饪", "运动", "音乐", "绘画",
    "编程", "游戏", "电影", "舞蹈", "登山", "游泳", "书法",
    "养花", "钓鱼", "滑雪", "骑行", "冥想", "收藏"
};

// ==================== 工具函数 ====================

// 获取星座索引
int getZodiacIndex(const string& zodiac) {
    for (int i = 0; i < 12; i++) {
        if (zodiac == zodiacNames[i]) return i;
    }
    return -1;
}

// 获取性格索引
int getPersonalityIndex(const string& p) {
    for (int i = 0; i < 9; i++) {
        if (personalityTraits[i] == p) return i;
    }
    return -1;
}

// 获取学历索引
int getEducationIndex(const string& edu) {
    for (int i = 0; i < 5; i++) {
        if (educationLevels[i] == edu) return i;
    }
    return -1;
}

// 性格匹配矩阵（互补性评分 0-100）
// 开朗-沉稳互补, 活泼-内向互补, 豪爽-细腻互补, 理性-感性互补, 温柔百搭
const int personalityMatch[9][9] = {
    // 开朗 内向 沉稳 活泼 温柔 豪爽 细腻 理性 感性
    {  60,  40,  85,  90,  75,  70,  45,  65,  70 }, // 开朗
    {  40,  50,  70,  85,  75,  35,  80,  55,  65 }, // 内向
    {  85,  70,  65,  55,  80,  60,  75,  70,  60 }, // 沉稳
    {  90,  85,  55,  65,  80,  75,  40,  55,  70 }, // 活泼
    {  75,  75,  80,  80,  85,  70,  75,  70,  75 }, // 温柔（百搭）
    {  70,  35,  60,  75,  70,  55,  90,  45,  80 }, // 豪爽
    {  45,  80,  75,  40,  75,  90,  50,  60,  55 }, // 细腻
    {  65,  55,  70,  55,  70,  45,  60,  75,  90 }, // 理性
    {  70,  65,  60,  70,  75,  80,  55,  90,  55 }  // 感性
};

// 清屏
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// 打印分隔线
void printLine(char ch = '=', int len = 60) {
    cout << string(len, ch) << endl;
}

// 打印带颜色的文字（Windows）
void printColored(const string& text, int color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
    cout << text;
    SetConsoleTextAttribute(hConsole, 7); // 恢复默认白色
#else
    cout << text;
#endif
}

// ==================== 输入函数 ====================

string inputName() {
    string name;
    while (true) {
        cout << "  请输入您的姓名：";
        getline(cin, name);
        if (name.empty()) {
            cout << "  ⚠ 姓名不能为空，请重新输入！" << endl;
            continue;
        }
        // 检查是否包含非法字符
        bool valid = true;
        for (char c : name) {
            if (!isalpha(static_cast<unsigned char>(c)) && !isspace(static_cast<unsigned char>(c)) 
                && (static_cast<unsigned char>(c) < 0x80 || static_cast<unsigned char>(c) > 0xFE)) {
                // 中文字符是多字节的，简单跳过
                if (static_cast<unsigned char>(c) < 0x80 && !isalpha(static_cast<unsigned char>(c))) {
                    valid = false;
                    break;
                }
            }
        }
        if (!valid) {
            cout << "  ⚠ 姓名只能包含中文字符和英文字母，请重新输入！" << endl;
            continue;
        }
        break;
    }
    return name;
}

string inputGender() {
    string gender;
    while (true) {
        cout << "  请输入您的性别（男/女）：";
        getline(cin, gender);
        if (gender == "男" || gender == "女") break;
        cout << "  ⚠ 请输入「男」或「女」！" << endl;
    }
    return gender;
}

string inputZodiac() {
    string zodiac;
    cout << "\n  📅 十二星座列表：" << endl;
    for (int i = 0; i < 12; i++) {
        cout << "     " << i + 1 << ". " << zodiacNames[i];
        if ((i + 1) % 4 == 0) cout << endl;
    }
    if (12 % 4 != 0) cout << endl;
    
    while (true) {
        cout << "\n  请输入您的星座（或输入序号1-12）：";
        getline(cin, zodiac);
        
        // 尝试按序号匹配
        bool isNumber = true;
        for (char c : zodiac) {
            if (!isdigit(c)) { isNumber = false; break; }
        }
        if (isNumber && !zodiac.empty()) {
            int idx = stoi(zodiac);
            if (idx >= 1 && idx <= 12) {
                return zodiacNames[idx - 1];
            }
        }
        
        // 按名称匹配
        for (int i = 0; i < 12; i++) {
            if (zodiac == zodiacNames[i]) return zodiac;
        }
        cout << "  ⚠ 请输入有效的星座名称或序号（1-12）！" << endl;
    }
}

string inputPersonality() {
    string personality;
    cout << "\n  🎭 性格类型：" << endl;
    for (int i = 0; i < 9; i++) {
        cout << "     " << i + 1 << ". " << personalityTraits[i];
        if ((i + 1) % 3 == 0) cout << endl;
    }
    if (9 % 3 != 0) cout << endl;
    
    while (true) {
        cout << "\n  请选择您的性格（输入序号1-9或性格名称）：";
        getline(cin, personality);
        
        bool isNumber = true;
        for (char c : personality) {
            if (!isdigit(c)) { isNumber = false; break; }
        }
        if (isNumber && !personality.empty()) {
            int idx = stoi(personality);
            if (idx >= 1 && idx <= 9) {
                return personalityTraits[idx - 1];
            }
        }
        
        for (int i = 0; i < 9; i++) {
            if (personality == personalityTraits[i]) return personality;
        }
        cout << "  ⚠ 请输入有效的性格序号（1-9）或名称！" << endl;
    }
}

vector<string> inputHobbies() {
    vector<string> hobbies;
    cout << "\n  🎯 可选兴趣爱好（可多选）：" << endl;
    int hobbyCount = sizeof(hobbiesList) / sizeof(hobbiesList[0]);
    for (int i = 0; i < hobbyCount; i++) {
        cout << "     " << setw(2) << i + 1 << ". " << setw(6) << left << hobbiesList[i];
        if ((i + 1) % 4 == 0) cout << endl;
    }
    if (hobbyCount % 4 != 0) cout << endl;
    
    cout << "\n  请输入您选择的兴趣爱好序号，用空格或逗号分隔（至少选2个）：" << endl;
    cout << "  示例：1 3 5 8  或  1,3,5,8" << endl;
    cout << "  > ";
    
    string input;
    getline(cin, input);
    
    // 解析输入
    string num;
    for (char c : input) {
        if (isdigit(c)) {
            num += c;
        } else if (!num.empty()) {
            int idx = stoi(num);
            if (idx >= 1 && idx <= hobbyCount) {
                hobbies.push_back(hobbiesList[idx - 1]);
            }
            num.clear();
        }
    }
    if (!num.empty()) {
        int idx = stoi(num);
        if (idx >= 1 && idx <= hobbyCount) {
            hobbies.push_back(hobbiesList[idx - 1]);
        }
    }
    
    // 去重
    sort(hobbies.begin(), hobbies.end());
    hobbies.erase(unique(hobbies.begin(), hobbies.end()), hobbies.end());
    
    if (hobbies.size() < 2) {
        cout << "  ⚠ 至少选择2个兴趣爱好，已默认选择「阅读」和「音乐」" << endl;
        hobbies = {"阅读", "音乐"};
    }
    
    return hobbies;
}

string inputEducation() {
    string edu;
    cout << "\n  📚 学历选项：" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "     " << i + 1 << ". " << educationLevels[i] << endl;
    }
    
    while (true) {
        cout << "\n  请选择您的学历（输入序号1-5或学历名称）：";
        getline(cin, edu);
        
        bool isNumber = true;
        for (char c : edu) {
            if (!isdigit(c)) { isNumber = false; break; }
        }
        if (isNumber && !edu.empty()) {
            int idx = stoi(edu);
            if (idx >= 1 && idx <= 5) {
                return educationLevels[idx - 1];
            }
        }
        
        for (int i = 0; i < 5; i++) {
            if (edu == educationLevels[i]) return edu;
        }
        cout << "  ⚠ 请输入有效的学历序号（1-5）或名称！" << endl;
    }
}

string inputBirthdate() {
    string birth;
    while (true) {
        cout << "  请输入您的出生日期（格式：YYYY-MM-DD，例如 2000-01-15）：";
        getline(cin, birth);
        if (birth.length() == 10 && birth[4] == '-' && birth[7] == '-') {
            bool valid = true;
            for (int i = 0; i < 10; i++) {
                if (i == 4 || i == 7) continue;
                if (!isdigit(birth[i])) { valid = false; break; }
            }
            if (valid) {
                int year = stoi(birth.substr(0, 4));
                int month = stoi(birth.substr(5, 2));
                int day = stoi(birth.substr(8, 2));
                if (year >= 1940 && year <= 2015 && month >= 1 && month <= 12 && day >= 1 && day <= 31) {
                    return birth;
                }
            }
        }
        cout << "  ⚠ 日期格式不正确，请输入 YYYY-MM-DD 格式的有效日期！" << endl;
    }
}

// ==================== 匹配算法 ====================

// 计算星座匹配分数（0-100）
int calcZodiacScore(const string& z1, const string& z2) {
    int i1 = getZodiacIndex(z1);
    int i2 = getZodiacIndex(z2);
    if (i1 < 0 || i2 < 0) return 50;
    return zodiacCompat[i1][i2];
}

// 计算性格匹配分数（0-100）
int calcPersonalityScore(const string& p1, const string& p2) {
    int i1 = getPersonalityIndex(p1);
    int i2 = getPersonalityIndex(p2);
    if (i1 < 0 || i2 < 0) return 50;
    return personalityMatch[i1][i2];
}

// 计算兴趣爱好匹配分数（0-100）
int calcHobbyScore(const vector<string>& h1, const vector<string>& h2) {
    if (h1.empty() || h2.empty()) return 50;
    int common = 0;
    for (const auto& h : h1) {
        if (find(h2.begin(), h2.end(), h) != h2.end()) {
            common++;
        }
    }
    int total = max(h1.size(), h2.size());
    return (common * 100) / total;
}

// 计算学历匹配分数（0-100）
int calcEducationScore(const string& e1, const string& e2) {
    int i1 = getEducationIndex(e1);
    int i2 = getEducationIndex(e2);
    if (i1 < 0 || i2 < 0) return 50;
    int diff = abs(i1 - i2);
    // 学历差距越小分数越高
    switch (diff) {
        case 0: return 95;
        case 1: return 85;
        case 2: return 65;
        case 3: return 45;
        case 4: return 30;
        default: return 50;
    }
}

// 根据出生日期计算年龄
int calcAge(const string& birthdate) {
    int year = stoi(birthdate.substr(0, 4));
    return 2026 - year;
}

// ==================== 配偶生成函数 ====================

// 根据用户信息生成最佳配偶
Person generateSpouse(const Person& user) {
    Person spouse;
    
    // 1. 性别：取反
    spouse.gender = (user.gender == "男") ? "女" : "男";
    
    // 2. 随机选择配偶姓名
    srand(static_cast<unsigned int>(time(nullptr)));
    if (spouse.gender == "男") {
        int idx = rand() % (sizeof(spouseNames_male) / sizeof(spouseNames_male[0]));
        spouse.name = spouseNames_male[idx];
    } else {
        int idx = rand() % (sizeof(spouseNames_female) / sizeof(spouseNames_female[0]));
        spouse.name = spouseNames_female[idx];
    }
    
    // 3. 生成出生日期（与用户年龄相近）
    int userAge = calcAge(user.birthdate);
    int ageOffset = (rand() % 5) - 2; // -2到+2岁
    int spouseYear = 2026 - (userAge + ageOffset);
    int spouseMonth = (rand() % 12) + 1;
    int spouseDay = (rand() % 28) + 1; // 简化：1-28日
    char buf[20];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d", spouseYear, spouseMonth, spouseDay);
    spouse.birthdate = string(buf);
    
    // 4. 匹配最佳星座
    int bestZodiacIdx = 0;
    int bestZodiacScore = -1;
    int userZodiacIdx = getZodiacIndex(user.zodiac);
    for (int i = 0; i < 12; i++) {
        if (zodiacCompat[userZodiacIdx][i] > bestZodiacScore) {
            bestZodiacScore = zodiacCompat[userZodiacIdx][i];
            bestZodiacIdx = i;
        }
    }
    spouse.zodiac = zodiacNames[bestZodiacIdx];
    
    // 5. 匹配最佳性格
    int bestPersonalityIdx = 0;
    int bestPersonalityScore = -1;
    int userPersonalityIdx = getPersonalityIndex(user.personality);
    for (int i = 0; i < 9; i++) {
        if (personalityMatch[userPersonalityIdx][i] > bestPersonalityScore) {
            bestPersonalityScore = personalityMatch[userPersonalityIdx][i];
            bestPersonalityIdx = i;
        }
    }
    spouse.personality = personalityTraits[bestPersonalityIdx];
    
    // 6. 匹配兴趣爱好（选择共同爱好较多的组合）
    spouse.hobbies.clear();
    int hobbyCount = sizeof(hobbiesList) / sizeof(hobbiesList[0]);
    // 优先添加共同爱好
    for (const auto& h : user.hobbies) {
        spouse.hobbies.push_back(h);
    }
    // 补充一些随机爱好
    while (spouse.hobbies.size() < min((size_t)5, user.hobbies.size() + 2)) {
        int r = rand() % hobbyCount;
        string candidate = hobbiesList[r];
        if (find(spouse.hobbies.begin(), spouse.hobbies.end(), candidate) == spouse.hobbies.end()) {
            spouse.hobbies.push_back(candidate);
        }
    }
    
    // 7. 学历：与用户相同或差1级
    int userEduIdx = getEducationIndex(user.education);
    int eduOffset = (rand() % 3) - 1; // -1到+1
    int spouseEduIdx = userEduIdx + eduOffset;
    if (spouseEduIdx < 0) spouseEduIdx = 0;
    if (spouseEduIdx > 4) spouseEduIdx = 4;
    spouse.education = educationLevels[spouseEduIdx];
    
    return spouse;
}

// 计算综合匹配分数
int calcTotalScore(const Person& user, const Person& spouse) {
    int zodiacScore = calcZodiacScore(user.zodiac, spouse.zodiac);
    int personalityScore = calcPersonalityScore(user.personality, spouse.personality);
    int hobbyScore = calcHobbyScore(user.hobbies, spouse.hobbies);
    int educationScore = calcEducationScore(user.education, spouse.education);
    
    // 加权计算：星座15%、性格35%、兴趣爱好30%、学历20%
    int total = (zodiacScore * 15 + personalityScore * 35 + hobbyScore * 30 + educationScore * 20) / 100;
    return total;
}

// 打印心形
void printHeart() {
    cout << endl;
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 12); // 红色
#endif
    cout << R"(
         ******       ******
       **********   **********
     ************* *************
    *****************************
    *****************************
    *****************************
     ***************************
       ***********************
         *******************
           ***************
             ***********
               *******
                 ***
                  *
    )" << endl;
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
}

// ==================== 显示结果 ====================

void displayResult(const Person& user, const Person& spouse) {
    clearScreen();
    printHeart();
    
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 14); // 黄色
#endif
    cout << "\n           💝  缘分匹配结果  💝" << endl;
    cout << "    ══════════════════════════════════════" << endl;
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    
    cout << endl;
    
    // 用户信息
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 11); // 青色
#endif
    cout << "  👤 " << user.name << "（你）";
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    cout << "                ";
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 13); // 紫色
#endif
    cout << "💑 " << spouse.name << "（你的命中注定）";
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    cout << endl;
    
    printLine('-');
    
    cout << left;
    cout << "  " << setw(10) << "性别：" << setw(16) << user.gender;
    cout << "  " << "性别：" << spouse.gender << endl;
    
    cout << "  " << setw(10) << "星座：" << setw(16) << user.zodiac;
    cout << "  " << "星座：" << spouse.zodiac;
    int zScore = calcZodiacScore(user.zodiac, spouse.zodiac);
    cout << "  [匹配度: " << zScore << "%]" << endl;
    
    cout << "  " << setw(10) << "性格：" << setw(16) << user.personality;
    cout << "  " << "性格：" << spouse.personality;
    int pScore = calcPersonalityScore(user.personality, spouse.personality);
    cout << "  [匹配度: " << pScore << "%]" << endl;
    
    cout << "  " << setw(10) << "学历：" << setw(16) << user.education;
    cout << "  " << "学历：" << spouse.education;
    int eScore = calcEducationScore(user.education, spouse.education);
    cout << "  [匹配度: " << eScore << "%]" << endl;
    
    cout << "  " << setw(10) << "出生日期：" << setw(16) << user.birthdate;
    cout << "  " << "出生日期：" << spouse.birthdate << endl;
    
    // 兴趣爱好
    cout << "  " << "兴趣爱好：";
    for (size_t i = 0; i < user.hobbies.size(); i++) {
        cout << user.hobbies[i];
        if (i < user.hobbies.size() - 1) cout << "、";
    }
    cout << endl;
    
    cout << "  " << "            ";
    cout << "兴趣爱好：";
    for (size_t i = 0; i < spouse.hobbies.size(); i++) {
        bool isCommon = find(user.hobbies.begin(), user.hobbies.end(), spouse.hobbies[i]) != user.hobbies.end();
        if (isCommon) {
#ifdef _WIN32
            SetConsoleTextAttribute(hConsole, 10); // 绿色标记共同爱好
#endif
        }
        cout << spouse.hobbies[i];
#ifdef _WIN32
        SetConsoleTextAttribute(hConsole, 7);
#endif
        if (i < spouse.hobbies.size() - 1) cout << "、";
    }
    int hScore = calcHobbyScore(user.hobbies, spouse.hobbies);
    cout << "  [匹配度: " << hScore << "%]" << endl;
    
    printLine('-');
    
    // 综合评分
    int totalScore = calcTotalScore(user, spouse);
    
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 14); // 黄色
#endif
    cout << "\n  ✨ 综合匹配度：";
    
    // 根据分数显示不同颜色
    int colorCode = 10; // 绿色
    if (totalScore < 60) colorCode = 12; // 红色
    else if (totalScore < 80) colorCode = 14; // 黄色
    
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, colorCode);
#endif
    
    // 绘制进度条
    cout << "[";
    int barLen = 30;
    int filled = (totalScore * barLen) / 100;
    for (int i = 0; i < barLen; i++) {
        if (i < filled) cout << "█";
        else cout << "░";
    }
    cout << "] " << totalScore << "%";
    
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    cout << endl;
    
    // 评语
    string comment;
    if (totalScore >= 90) {
        comment = "🌟 天作之合！你们简直是天生一对，缘分指数爆表！赶紧去领证吧！";
    } else if (totalScore >= 80) {
        comment = "💖 非常般配！你们性格互补、兴趣相投，是一对非常理想的伴侣！";
    } else if (totalScore >= 70) {
        comment = "😊 相当不错！你们有很好的默契基础，相处起来会很愉快！";
    } else if (totalScore >= 60) {
        comment = "👍 还算合拍！需要多一些理解和包容，但未来可期！";
    } else {
        comment = "🤔 缘分尚需培养～不过真爱面前，数据只是参考，勇敢去追吧！";
    }
    
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 11); // 青色
#endif
    cout << "\n  " << comment << endl;
    
    printLine('=');
    
    // 配对分析
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 13); // 紫色
#endif
    cout << "\n  📋 配对分析报告：" << endl;
    cout << "  ─────────────────────────────────────────" << endl;
    
    string analysisPersonality;
    if (pScore >= 85) {
        analysisPersonality = "性格高度互补，一个" + user.personality + "，一个" + spouse.personality + "，\n  能够相互理解、彼此成就。";
    } else if (pScore >= 70) {
        analysisPersonality = "性格较为契合，" + user.personality + "与" + spouse.personality + "的\n  组合能够产生良好的化学反应。";
    } else {
        analysisPersonality = user.personality + "与" + spouse.personality + "的组合需要\n  更多磨合，但差异也能产生吸引力。";
    }
    
    string analysisZodiac;
    if (zScore >= 85) {
        analysisZodiac = user.zodiac + "和" + spouse.zodiac + "是星座学中的黄金组合，\n  天生的灵魂伴侣！";
    } else if (zScore >= 70) {
        analysisZodiac = user.zodiac + "和" + spouse.zodiac + "的配对相当和谐，\n  星象预示美好姻缘。";
    } else {
        analysisZodiac = user.zodiac + "和" + spouse.zodiac + "虽然不是传统最佳配对，\n  但缘分从不拘泥于星座。";
    }
    
    string analysisHobby;
    int commonHobbyCount = 0;
    for (const auto& h : spouse.hobbies) {
        if (find(user.hobbies.begin(), user.hobbies.end(), h) != user.hobbies.end())
            commonHobbyCount++;
    }
    if (commonHobbyCount >= 3) {
        analysisHobby = "你们有" + to_string(commonHobbyCount) + "个共同爱好，一起做喜欢的事情\n  会让感情迅速升温！";
    } else if (commonHobbyCount >= 1) {
        analysisHobby = "有" + to_string(commonHobbyCount) + "个共同爱好，你们可以互相分享兴趣，\n  探索彼此的世界。";
    } else {
        analysisHobby = "虽然目前共同爱好不多，但正是探索彼此\n  世界的好机会！";
    }
    
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    cout << "  💬 " << analysisPersonality << endl << endl;
    cout << "  ⭐ " << analysisZodiac << endl << endl;
    cout << "  🎯 " << analysisHobby << endl;
    
    printLine('=');
    cout << endl;
}

// ==================== 主函数 ====================

int main() {
#ifdef _WIN32
    // 设置控制台为UTF-8编码
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    
    clearScreen();
    
    // ===== 欢迎界面 =====
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 13); // 紫色
#endif
    cout << R"(
    ╔═══════════════════════════════════════════╗
    ║                                           ║
    ║     💕  坠 入 爱 河  💕                  ║
    ║                                           ║
    ║     🌟 AI智能配偶匹配系统 🌟             ║
    ║                                           ║
    ║  根据你的性格、星座、兴趣爱好等信息，    ║
    ║  为你匹配一位最般配的人生伴侣！          ║
    ║                                           ║
    ╚═══════════════════════════════════════════╝
    )" << endl;
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    
    cout << "  按 Enter 键开始你的缘分之旅...";
    cin.get();
    clearScreen();
    
    // ===== 信息采集 =====
    Person user;
    
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 14); // 黄色
#endif
    cout << "\n  📝 请填写以下基本信息，我们将为你寻找最佳伴侣\n" << endl;
    printLine();
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    
    // 1. 姓名
    cout << "\n  📛 第一步：基本信息" << endl;
    user.name = inputName();
    
    // 2. 性别
    user.gender = inputGender();
    
    // 3. 出生日期
    cout << "\n  🎂 第二步：出生信息" << endl;
    user.birthdate = inputBirthdate();
    
    // 4. 星座
    user.zodiac = inputZodiac();
    
    // 5. 性格
    user.personality = inputPersonality();
    
    // 6. 学历
    user.education = inputEducation();
    
    // 7. 兴趣爱好
    user.hobbies = inputHobbies();
    
    // ===== 信息确认 =====
    clearScreen();
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 11); // 青色
#endif
    cout << "\n  ✅ 信息确认" << endl;
    printLine();
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    cout << "  姓名：" << user.name << endl;
    cout << "  性别：" << user.gender << endl;
    cout << "  出生日期：" << user.birthdate << "（" << calcAge(user.birthdate) << "岁）" << endl;
    cout << "  星座：" << user.zodiac << endl;
    cout << "  性格：" << user.personality << endl;
    cout << "  学历：" << user.education << endl;
    cout << "  兴趣爱好：";
    for (size_t i = 0; i < user.hobbies.size(); i++) {
        cout << user.hobbies[i];
        if (i < user.hobbies.size() - 1) cout << "、";
    }
    cout << endl;
    printLine();
    
    cout << "\n  🔮 正在为你寻找命中注定的TA";
    for (int i = 0; i < 3; i++) {
        cout.flush();
#ifdef _WIN32
        Sleep(600);
#else
        usleep(600000);
#endif
        cout << ".";
    }
    cout << endl;
    
#ifdef _WIN32
    Sleep(800);
#else
    usleep(800000);
#endif
    
    // ===== 生成配偶 =====
    // 初始化随机种子（根据用户信息生成确定性随机，使结果可复现）
    unsigned int seed = 0;
    for (char c : user.name) seed += static_cast<unsigned int>(c);
    for (char c : user.zodiac) seed += static_cast<unsigned int>(c);
    for (char c : user.personality) seed += static_cast<unsigned int>(c);
    for (char c : user.birthdate) seed += static_cast<unsigned int>(c);
    // 混入当前时间使结果不完全固定
    seed ^= static_cast<unsigned int>(time(nullptr));
    srand(seed);
    
    Person spouse = generateSpouse(user);
    displayResult(user, spouse);
    
    // ===== 后续选项 =====
    cout << "  按 Enter 键退出...";
    cin.get();
    cin.get();
    
    clearScreen();
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 13);
#endif
    cout << R"(
    ╔═══════════════════════════════════════════╗
    ║                                           ║
    ║     💕  祝 你 幸 福  💕                  ║
    ║                                           ║
    ║     缘分天注定，珍惜眼前人               ║
    ║                                           ║
    ╚═══════════════════════════════════════════╝
    )" << endl;
#ifdef _WIN32
    SetConsoleTextAttribute(hConsole, 7);
#endif
    
    return 0;
}