#pragma once
#include <vector>
#include <string>
#include "student.hpp"
typedef struct { int count; int japanese; int math; }Aggregate;
class StudentRepository {
private:
    std::vector<Student> students;

public:
    // データ取得
    const std::vector<Student>& getAll() const;
 
     // CRUD
    void add(const Student& stu);
    bool empty();
    void remove(int index);
    void update(int index, const Student& stu);

    // ファイル入出力
    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename);

    // 集計
    double calcAverageJapanese() const;
    double calcAverageMath() const;
    std::vector<Student> extractHighScores() const;
    Aggregate aggregateByAge(int low, int high) const;
};
