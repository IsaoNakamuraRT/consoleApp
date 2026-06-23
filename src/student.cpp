#include "student.hpp"

std::vector<std::string> subjects = {
    "国語", "数学", "英語", "理科", "社会"
};
// コンストラクタ
Student::Student(const std::string& name, int age,const std::vector<int>& sc)
    : name(name), age(age),  scores(sc){}

Student::Student() : name(""), age(0), scores() {
    scores.resize(subjects.size());
}

// getter
std::string Student::getName() const {
    return name;
}

int Student::getAge() const {
    return age;
}
int Student::getScore(int index) const {
    return scores[index]; 
}
const std::vector<int>& Student::getScores() const {
    return scores; 
}

// setter
void Student::setName(const std::string& name) {
    this->name = name;
}

void Student::setAge(int age) {
    this->age = age;
}
void Student::setScore(int index, int value) {
    scores[index] = value;
}
void Student::setScores(const std::vector<int>& sc) {
    scores = sc; 
}

std::string Student::toString() const {
    std::string result = "名前: " + name +
        ", 年齢: " + std::to_string(age);

    result += ", Scores: [";
    for (size_t i = 0; i < scores.size(); i++) {
        result += std::to_string(scores[i]);
        if (i + 1 < scores.size())
            result += ", ";
    } 
    result += "]";
    return result;
}

