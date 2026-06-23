#include "student_repository.hpp"
#include <fstream>
#include <sstream>
#include <iomanip>

const std::vector<Student>& StudentRepository::getAll() const {
    return students;
}

void StudentRepository::add(const Student& stu) {
    students.push_back(stu);
}
bool StudentRepository::empty() {
    return (students.empty());
}

void StudentRepository::remove(int index) {
    if (index >= 0 && index < students.size()) {
        students.erase(students.begin() + index);
    }
}

void StudentRepository::update(int index, const Student& stu) {
    if (index >= 0 && index < students.size()) {
        students[index] = stu;
    }
}

void StudentRepository::loadFromFile(const std::string& filename) {
    Student stu; // 生徒一人分のデータ
    students.clear();
    std::ifstream ifs(filename);
    if (!ifs) return;


    std::string line;
    while (std::getline(ifs, line)) {
        std::stringstream ss(line);
        std::string input;
        std::getline(ss, input, ','); // name
        stu.setName(input);
        std::string ageStr;
        std::getline(ss, ageStr, ','); // age
        stu.setAge(std::atoi(ageStr.c_str()));

        for (int i = 0; i < stu.getScores().size(); i++) { //科目数
            std::string scoreStr; 
            if (std::getline(ss, scoreStr, ',')) { 
                stu.setScore(i,std::atoi(scoreStr.c_str())); 
            }
            else {
                stu.setScore(i, 0); // データ不足時の安全策 
            }
        }
 
        students.emplace_back(stu);
    }
}

void StudentRepository::saveToFile(const std::string& filename) {
    std::ofstream ofs(filename);
    for (const auto& s : students) {//行数分取得する
        ofs << s.getName() << ","   // name
            << s.getAge() ;         // age

        for (int i = 0; i < s.getScores().size(); i++) {
            ofs << "," << s.getScore(i);
        }
        ofs << "\n";
    }
}

double StudentRepository::calcAverageJapanese() const {
    if (students.empty()) return 0.0;
    int total = 0;
    for (const auto& s : students) total += s.getScore(0);
    return static_cast<double>(total) / students.size();
}

double StudentRepository::calcAverageMath() const {
    if (students.empty()) return 0.0;
    int total = 0;
    for (const auto& s : students) total += s.getScore(1);
    return static_cast<double>(total) / students.size();
}

std::vector<Student> StudentRepository::extractHighScores() const {
    std::vector<Student> result;
    for (const auto& s : students) {
        if (s.getScore(0) >= 80 && s.getScore(1) >= 80) {
            result.push_back(s);
        }
    }
    return result;
}

Aggregate StudentRepository::aggregateByAge(int low, int high) const {
    Aggregate ag{};
    for (const auto& s : students) {
        if (s.getAge() >= low && s.getAge() < high) {
            ag.count++;
            ag.japanese += s.getScore(0);
            ag.math += s.getScore(1);
        }
    }
    return ag;
}
