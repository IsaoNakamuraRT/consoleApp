#include <iostream>
#include <vector>
#include <functional>
#include <limits>

#include "menu.hpp"

int main() {
    //Menu mm;
    StudentRepository repo; // ここで repo に生徒を追加していく 
 
    Menu mm(repo); // ★ 同じ repo を参照で渡す

    // Java の Action[] に相当
    std::vector<std::function<void()>> actions = {
        [&]() { mm.printStudents(); },
        [&]() { mm.addStudents(); },
        [&]() { mm.studentsRemove(); },
        [&]() { mm.japAveDisp(); },
        [&]() { mm.mathAveDisp(); },
        [&]() { mm.infChange(); },
        [&]() { mm.exportStudents(); },
        [&]() { mm.loadStudents(); },
        [&]() { mm.creStudents(); },
        [&]() { mm.extractStudens(); },
        [&]() { mm.aggregateStudents(); }
    };

    while (true) {
        mm.printMenu();
        std::cout << "番号を入力: ";

        int input;
        if (!(std::cin >> input)) {
            std::cout << "数字を入力してください。\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (input == 0) {
            break;
        }
        if (input < 0 || input > actions.size()) {
            std::cout << "0 から " << actions.size() << " の数字を入れてね！\n";
            continue;
        }
        if((input -1)>=0 && (input - 1)< actions.size())
            actions[(input - 1)](); //関数の実行
    }

    return 0;
}