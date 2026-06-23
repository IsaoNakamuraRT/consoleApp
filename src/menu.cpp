#include "menu.hpp"
#include <iostream>
#include <random>
#include <iomanip>

Menu::Menu(StudentRepository& r) :
    repo(r)
{
}

void Menu::printMenu() {
    std::cout << "1. 生徒一覧を表示\n"
        << "2. 生徒情報を追加する\n"
        << "3. 生徒情報をすべて消去する\n"
        << "4. 国語の平均点を表示する\n"
        << "5. 数学の平均点を表示する\n"
        << "6. 生徒情報を変更する\n"
        << "7. ファイルに出力する\n"
        << "8. ファイルから生徒情報を入力する\n"
        << "9. テストデータを100名自動生成する\n"
        << "10. 国語80点以上 かつ 数学80点以上の生徒を抽出する\n"
        << "11. 年齢層ごとの人数を集計する\n"
        << "0. アプリケーションを終了する\n"
        << "番号を入力してください\n";
}

void Menu::printStudents() {
    const auto& list = repo.getAll();
    for (int i = 0; i < list.size(); i++) { //生徒の人数
        std::cout << i << ": "
            << list[i].getName() << " "
            << list[i].getAge() << " ";
        for (int j = 0; j < list[i].getScores().size(); j++) {//科目数
            std::cout << " " << subjects[j] << ": " << list[i].getScore(j);
        }
        std::cout  << "\n";
    }
}

void Menu::addStudents() {
    inputStuInfoAdd();
}
void Menu::inputStuInfoAdd() {
    Student stu;
    std::string input;
    std::cout << "生徒情報を追加します。\n生徒の名前を入力してください: ";

    // ★ 前の cin >> の残りを消す 
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::getline(std::cin, input);
    stu.setName(input);

    stu.setAge(inputNumber("年齢を入力してください: "));
    for(int i=0; i < subjects.size(); i++)
        //stu.scores[i] = inputScore(subjects[i]);
        stu.setScore(i, inputScore(subjects[i]));
 
    repo.add(stu);
}
void Menu::inputStuInfoUpdate() {
    Student stu;
    std::string input;
    std::cout << "生徒情報を更新します。\n生徒の名前を入力してください: ";
    // ★ 前の cin >> の残りを消す 
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::getline(std::cin, input);
    stu.setName(input);

    const auto& list = repo.getAll();
    int index = -1;
    for (int i = 0; i < list.size(); i++) {
        if (list[i].getName() == stu.getName()) { // 名前が一致する行があるか
            index = i;
            break;
        }
    }
    if (index == -1) return;

    std::cout << "現年齢：" << list[index].getAge() << "\n";
    stu.setAge(inputNumber("年齢を入力してください: "));

    for (int i = 0; i < subjects.size(); i++) { // i:何科目目
        std::cout << subjects[i] << "の現点数：" << list[index].getScore(i) << "\n";
        stu.setScore(i, inputScore(subjects[i]));
    }
    repo.update(index, stu);
}

void Menu::studentsRemove() {
    int index = inputNumber("削除する番号: ");
    repo.remove(index);
}

void Menu::japAveDisp() {
    std::cout << "国語平均: " << repo.calcAverageJapanese() << "\n";
}

void Menu::mathAveDisp() {
    std::cout << "数学平均: " << repo.calcAverageMath() << "\n";
}

void Menu::exportStudents() {
    repo.saveToFile("students.txt");
}

void Menu::loadStudents() {
    repo.loadFromFile("students.txt");
}
void Menu::creStudents() {
    Student stu;
    static std::random_device rd; 
    static std::mt19937 mt(rd()); 
    static std::uniform_int_distribution<int> dist(0, 100);
    for (int i = 0; i < 100; i++) {
        stu.setName( "生徒" + std::to_string(i + 1));
        stu.setAge( dist(mt)); // age
        for (int i = 0; i < subjects.size(); i++)
            stu.setScore(i, dist(mt));
        repo.add(stu);
    }
}

void Menu::extractStudens() {
    auto list = repo.extractHighScores();
    int cnt = 0;
    for (auto& s : repo.getAll()) {
        if (s.getScore(0) >= 80 && s.getScore(1) >= 80) {

            std::cout << "名前:" << s.getName() 
                << ",年齢:" << s.getAge() ;
            for (int j = 0; j < s.getScores().size(); j++) {//科目数
                std::cout << "," << subjects[j] << ": " << s.getScore(j);
            }
            std::cout << "\n";
            cnt++;
/*
            std::cout << "名前:" << s.getName()
                << ",年齢:" << s.getAge()
                << ",国語:" << s.getScore(0)
                << ",数学:" << s.getScore(1) << "\n";
            cnt++;
 */
        }
    }
    if (cnt == 0) std::cout << "該当する生徒はいませんでした\n";
}

void Menu::aggregateStudents() {
    if (repo.empty()) {
        std::cout << "生徒情報がありません。\n";
        return;
    }
    calcAggregate(0, 0, 20);
    calcAggregate(1, 20, 30);
    calcAggregate(2, 30, 40);
    calcAggregate(3, 40, 200);
}

void Menu::calcAggregate(int index, int low, int high) {
    int cnt = 0, jap = 0, math = 0;
    Student stu;
    std::vector<int> subj_p(subjects.size(),0); //科目数に応じて動的に確保

    for (auto& s : repo.getAll()) {
        if (s.getAge() >= low && s.getAge() < high) {
            cnt++;
            for(int i=0; i < subjects.size(); i++) {
                subj_p[i] += s.getScore(i);
            }
            //jap += s.getScore(0);
            //math += s.getScore(1);
        }
    }

    const char* labels[] = {
        "20歳未満 :", "20代　　 :", "30代　　 :"
      , "40代以上 :"
    };

    if (cnt > 0) {
        std::cout << labels[index] << cnt << "名[";
        for (int j = 0; j < stu.getScores().size(); j++) {//科目数
            std::cout <<  subjects[j] << "平均:" << std::fixed << std::setprecision(1)
                << (double)subj_p[j]/cnt << "点 ";
        }
        std::cout << "]\n";

/*
        std::cout << labels[index] << cnt
            << "名[" <<  国語 <<  "平均:" 
            << (double)jap / cnt
            << " 数学平均:" << (double)math / cnt
            << "]\n";
*/
    }
    else {
        std::cout << labels[index] << "0名\n";
    }
}
int Menu::inputNumber(const std::string& msg) {
    int num;
    std::string input;
    while (true) {
        std::cout << msg;
        // まず getline で1行まるごと読む
        std::getline(std::cin, input);

        try {
            num = std::stoi(input);
            if (num >= 0) return num;
        }
        catch (...) {}
        std::cout << "エラー: 整数を入力してください。\n";
    }
}

int Menu::inputScore(const std::string& subj) {
    int score;
    std::string input;
    while (true) {
        std::cout << subj << "の点数を入力してください（0〜100）: ";
    
        std::getline(std::cin, input);

        try {
            score = std::stoi(input);
            if (score >= 0 && score <= 100) return score;
        }
        catch (...) {}
        std::cout << "0〜100 の範囲で入力してください。\n";
    }
}
void Menu::infChange() {
    inputStuInfoUpdate();
}
