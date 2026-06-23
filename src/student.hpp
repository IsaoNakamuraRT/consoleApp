#pragma once
#include <string>
#include <vector>

// student.hpp
extern std::vector<std::string> subjects;

class Student {
private:
    std::string name;
    int age;
    std::vector<int> scores;   // ★ 科目を可変にする

public:
    // コンストラクタ
    Student(const std::string& name, int age, const std::vector<int>& sc);
    Student();

    // getter
    std::string getName() const;
    int getAge() const;
    int getScore(int index) const;
    const std::vector<int>& getScores() const;

    // setter
    void setName(const std::string& name);
    void setAge(int age);
    void setScore(int index, int value);
    void setScores(const std::vector<int>& sc);

    // Java の toString() 相当
    std::string toString() const;
};
