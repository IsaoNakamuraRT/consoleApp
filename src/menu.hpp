#pragma once
#include <string>
#include <vector> 
#include "student.hpp"
#include "student_repository.hpp"

class Menu {
private:
    StudentRepository repo;
public:
    Menu(StudentRepository& r);

    void printMenu();
    void printStudents();
    void addStudents();
    void inputStuInfoAdd();
    void inputStuInfoUpdate();

    int inputNumber(const std::string& msg);
    int inputScore(const std::string& subj);

    void studentsRemove();
    void japAveDisp();
    void mathAveDisp();
    void infChange();

    void exportStudents();
    void loadStudents();

    void creStudents();
    void extractStudens();

    void aggregateStudents();
    void calcAggregate(int index, int low, int high);
};
