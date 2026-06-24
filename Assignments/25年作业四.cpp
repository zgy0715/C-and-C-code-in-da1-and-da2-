#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <climits>
#include <fstream>
using namespace std;

class student {
public:
    string name;
    string ID;
    string Class;
    vector<string> classname;
    vector<double> score;

    student(string name, string ID, string Class) : name(name), ID(ID), Class(Class) {}

    void addscore(string c, double s) {
        classname.push_back(c);
        score.push_back(s);
    }

    double getTotalScore() {
        double total = 0;
        for (double s : score) {
            total += s;
        }
        return total;
    }
};

vector<student> Student;

void readFromFile() {
    ifstream inFile("students.txt");
    if (inFile.is_open()) {
        string name, id, studentClass;
        while (inFile >> name >> id >> studentClass) {
            student s(name, id, studentClass);
            int coursenum;
            inFile >> coursenum;
            for (int i = 0; i < coursenum; ++i) {
                string course;
                double score;
                inFile >> course >> score;
                s.addscore(course, score);
            }
            Student.push_back(s);
        }
        inFile.close();
    }
}

void writeToFile() {
    ofstream outFile("students.txt");
    if (outFile.is_open()) {
        for (const auto& s : Student) {
            outFile << s.name << " " << s.ID << " " << s.Class << " ";
            outFile << s.classname.size() << " ";
            for (size_t i = 0; i < s.classname.size(); ++i) {
                outFile << s.classname[i] << " " << s.score[i] << " ";
            }
            outFile << endl;
        }
        outFile.close();
    }
}

void addstudent() {
    string name, id, studentclass;
    cout << "输入姓名、学号、班级：";
    cin >> name >> id >> studentclass;
    student s(name, id, studentclass);
    int coursenum;
    cout << "输入课程数量：";
    cin >> coursenum;
    for (int i = 0; i < coursenum; ++i) {
        string course;
        double score;
        cout << "课程名和成绩：";
        cin >> course >> score;
        s.addscore(course, score);
    }
    Student.push_back(s);
    writeToFile();
    cout << "插入成功\n";
}

void deletestudent() {
    string ID;
    cout << "输入要删除的学号：";
    cin >> ID;
    for (auto it = Student.begin(); it != Student.end(); ++it) {
        if (it->ID == ID) {
            Student.erase(it);
            writeToFile();
            cout << "删除成功\n";
            return;
        }
    }
    cout << "未找到该学生\n";
}

void changestudent() {
    string ID;
    cout << "输入要修改的学号：";
    cin >> ID;
    for (auto it = Student.begin(); it != Student.end(); ++it) {
        if (it->ID == ID) {
            cout << "输入新姓名、班级（学号不变）：";
            string name, Class;
            cin >> name >> Class;
            it->name = name;
            it->Class = Class;
            writeToFile();
            cout << "修改成功\n";
            return;
        }
    }
    cout << "未找到该学生\n";
}

void writeSearchResultToFile(const string& result) {
    ofstream outFile("search_results.txt", ios::app);
    if (outFile.is_open()) {
        outFile << result << endl;
        outFile.close();
    }
}

void namesearch() {
    string name;
    cout << "输入需要查询的学生姓名: ";
    cin >> name;
    string result;
    for (auto it = Student.begin(); it != Student.end(); ++it) {
        if (it->name == name) {
            result += "学号：" + it->ID + " 班级：" + it->Class + "\n";
            for (size_t i = 0; i < it->classname.size(); ++i) {
                result += it->classname[i] + ": " + to_string(it->score[i]) + "\n";
            }
            writeSearchResultToFile(result);
            cout << result;
            return;
        }
    }
    result = "未找到该学生";
    writeSearchResultToFile(result);
    cout << result << endl;
}

void IDsearch() {
    string ID;
    cout << "输入需要查询的学生学号: ";
    cin >> ID;
    string result;
    for (auto it = Student.begin(); it != Student.end(); ++it) {
        if (it->ID == ID) {
            result += "姓名: " + it->name + " 班级：" + it->Class + "\n";
            for (size_t i = 0; i < it->classname.size(); ++i) {
                result += it->classname[i] + ": " + to_string(it->score[i]) + "\n";
            }
            writeSearchResultToFile(result);
            cout << result;
            return;
        }
    }
    result = "未找到该学生";
    writeSearchResultToFile(result);
    cout << result << endl;
}

void Classsearch() {
    string Class;
    cout << "输入需要查询的学生班级: ";
    cin >> Class;
    string result;
    for (auto it = Student.begin(); it != Student.end(); ++it) {
        if (it->Class == Class) {
            result += "姓名: " + it->name + " 学号: " + it->ID + "\n";
            for (size_t i = 0; i < it->classname.size(); ++i) {
                result += it->classname[i] + ": " + to_string(it->score[i]) + "\n";
            }
            writeSearchResultToFile(result);
            cout << result;
            return;
        }
    }
    result = "未找到该学生";
    writeSearchResultToFile(result);
    cout << result << endl;
}

void classnameSearch() {
    string classname;
    cout << "输入需要查询的课程名称: ";
    cin >> classname;
    string result;
    bool found = false;
    for (auto it = Student.begin(); it != Student.end(); ++it) {
        for (size_t i = 0; i < it->classname.size(); ++i) {
            if (it->classname[i] == classname) {
                result += "姓名: " + it->name + " 学号: " + it->ID + " 班级: " + it->Class + "\n";
                result += "课程: " + it->classname[i] + " 成绩: " + to_string(it->score[i]) + "\n";
                found = true;
            }
        }
    }
    if (!found) {
        result = "未找到选该课程的学生";
    }
    writeSearchResultToFile(result);
    cout << result << endl;
}

bool compareByID(const student& a, const student& b) {
    return a.ID < b.ID;
}

void sortByID() {
    sort(Student.begin(), Student.end(), compareByID);
    writeToFile();
    cout << "排序完成（按学号）\n";
}

bool compareByName(const student& a, const student& b) {
    return a.name < b.name;
}

void sortByName() {
    sort(Student.begin(), Student.end(), compareByName);
    writeToFile();
    cout << "排序完成（按姓名）\n";
}

void findCourseMaxMin() {
    string course;
    cout << "输入要查询的课程名称: ";
    cin >> course;
    double maxScore = numeric_limits<double>::lowest();
    double minScore = numeric_limits<double>::max();
    string maxStudentName, minStudentName;
    string result;

    for (auto it = Student.begin(); it != Student.end(); ++it) {
        for (size_t i = 0; i < it->classname.size(); ++i) {
            if (it->classname[i] == course) {
                if (it->score[i] > maxScore) {
                    maxScore = it->score[i];
                    maxStudentName = it->name;
                }
                if (it->score[i] < minScore) {
                    minScore = it->score[i];
                    minStudentName = it->name;
                }
            }
        }
    }

    if (maxScore == numeric_limits<double>::lowest()) {
        result = "未找到选该课程的学生";
    }
    else {
        result = "课程 " + course + " 的最高分是 " + to_string(maxScore) + "，学生姓名是 " + maxStudentName + "\n";
        result += "课程 " + course + " 的最低分是 " + to_string(minScore) + "，学生姓名是 " + minStudentName;
    }
    writeSearchResultToFile(result);
    cout << result << endl;
}

struct ClassStats {
    string className;
    double excellentRate;
    double failRate;
};

bool compareByExcellentRate(const ClassStats& a, const ClassStats& b) {
    return a.excellentRate > b.excellentRate;
}

bool compareByFailRate(const ClassStats& a, const ClassStats& b) {
    return a.failRate > b.failRate;
}

void classCourseStats() {
    string course;
    cout << "输入要查询的课程名称: ";
    cin >> course;
    vector<ClassStats> stats;

    vector<string> classes;
    for (const auto& s : Student) {
        if (find(classes.begin(), classes.end(), s.Class) == classes.end()) {
            classes.push_back(s.Class);
        }
    }

    for (const auto& c : classes) {
        int totalStudents = 0;
        int excellentStudents = 0;
        int failStudents = 0;
        for (const auto& s : Student) {
            if (s.Class == c) {
                for (size_t i = 0; i < s.classname.size(); ++i) {
                    if (s.classname[i] == course) {
                        totalStudents++;
                        if (s.score[i] >= 90) {
                            excellentStudents++;
                        }
                        if (s.score[i] < 60) {
                            failStudents++;
                        }
                    }
                }
            }
        }
        double excellentRate = (totalStudents > 0) ? static_cast<double>(excellentStudents) / totalStudents : 0;
        double failRate = (totalStudents > 0) ? static_cast<double>(failStudents) / totalStudents : 0;
        stats.push_back({ c, excellentRate, failRate });
    }

    string result;
    sort(stats.begin(), stats.end(), compareByExcellentRate);
    result += "按优秀率排序：\n";
    for (const auto& stat : stats) {
        result += "班级: " + stat.className + " 优秀率: " + to_string(stat.excellentRate * 100) + "% 不及格率: " + to_string(stat.failRate * 100) + "%\n";
    }

    sort(stats.begin(), stats.end(), compareByFailRate);
    result += "按不及格率排序：\n";
    for (const auto& stat : stats) {
        result += "班级: " + stat.className + " 优秀率: " + to_string(stat.excellentRate * 100) + "% 不及格率: " + to_string(stat.failRate * 100) + "%\n";
    }
    writeSearchResultToFile(result);
    cout << result;
}

int main() {
    readFromFile();
    cout << "===== 学生成绩管理信息系统 =====\n";
    cout << "设计者：赵广雨\n"; 
    while (true) {
        cout << "\n菜单：\n";
        cout << "1. 插入学生\n2. 删除学生\n3. 修改学生\n";
        cout << "4. 按姓名查询\n5. 按学号查询\n6. 按班级查询\n7. 按课程查询\n";
        cout << "8. 按学号排序\n9. 按姓名排序\n";
        cout << "10. 课程最高分最低分查询\n11. 班级课程统计\n0. 退出\n";
        cout << "********************************" << endl;
        int choice;
        cin >> choice;
        switch (choice) {
        case 1: addstudent(); break;
        case 2: deletestudent(); break;
        case 3: changestudent(); break;
        case 4: namesearch(); break;
        case 5: IDsearch(); break;
        case 6: Classsearch(); break;
        case 7: classnameSearch(); break;
        case 8: sortByID(); break;
        case 9: sortByName(); break;
        case 10: findCourseMaxMin(); break;
        case 11: classCourseStats(); break;
        case 0: {
            writeToFile();
            return 0;
        }
        default: cout << "无效选择，请重新输入！\n";
        }
    }
    return 0;
}