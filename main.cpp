#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <string>

using namespace std;

struct Student {
    string id;
    string name;
    int score;
    int order;
};

class StudentManager {
private:
    vector<Student> students;
    unordered_map<string, int> idMap;
    unordered_map<string, int> nameMap;
    int orderCounter;

public:
    StudentManager() : orderCounter(0) {}

    void addStudent(const string& id, const string& name, int score) {
        if (idMap.find(id) != idMap.end()) {
            cout << "FAILED" << endl;
            return;
        }
        
        Student s = {id, name, score, orderCounter++};
        students.push_back(s);
        idMap[id] = students.size() - 1;
        nameMap[name] = students.size() - 1;
        cout << "SUCCESS" << endl;
    }

    void displayAll() {
        for (const auto& s : students) {
            cout << s.id << " " << s.name << " " << s.score << endl;
        }
    }

    void queryById(const string& id) {
        int idx = idMap[id];
        const Student& s = students[idx];
        cout << s.id << " " << s.name << " " << s.score << endl;
    }

    void queryByName(const string& name) {
        int idx = nameMap[name];
        const Student& s = students[idx];
        cout << s.id << " " << s.name << " " << s.score << endl;
    }

    void sortById() {
        vector<Student> sorted = students;
        sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
            return a.id < b.id;
        });
        for (const auto& s : sorted) {
            cout << s.id << " " << s.name << " " << s.score << endl;
        }
    }

    void sortByScore() {
        vector<Student> sorted = students;
        sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
            if (a.score != b.score) {
                return a.score > b.score;
            }
            return a.order < b.order;
        });
        for (const auto& s : sorted) {
            cout << s.id << " " << s.name << " " << s.score << endl;
        }
    }
};

int main() {
    StudentManager manager;
    int cmd;
    
    while (cin >> cmd) {
        if (cmd == 1) {
            string id, name;
            int score;
            cin >> id >> name >> score;
            manager.addStudent(id, name, score);
        } else if (cmd == 2) {
            manager.displayAll();
        } else if (cmd == 3) {
            string id;
            cin >> id;
            manager.queryById(id);
        } else if (cmd == 4) {
            string name;
            cin >> name;
            manager.queryByName(name);
        } else if (cmd == 5) {
            manager.sortById();
        } else if (cmd == 6) {
            manager.sortByScore();
        } else if (cmd == 7) {
            cout << "END" << endl;
            break;
        }
    }
    
    return 0;
}
