#include <iostream>
#include <vector>
#include <string>
using namespace std;
int g_totalSteps = 0;
void recordStep(const string& action) {
    g_totalSteps++;
    cout << "[Қадам " << g_totalSteps << "] " << action << endl;
}
vector<int> inputScores() {
    recordStep("Балдар пернетақтадан енгізілді");
    int count;
    cout << "Неше балл енгізесіз? ";
    cin >> count;
    vector<int> scores;
    if (count < 0) {
        cout << "Қате: балдар саны теріс сан болмауы керек!" << endl;
        return scores;
    }
    if (count == 0) {
        return scores;
    }
    for (int i = 0; i < count; i++) {
        int val;
        cout << (i + 1) << "-баллды енгізіңіз: ";
        cin >> val;
        if (val < 0) {
            cout << "Қате: балл теріс сан болмауы керек! Қайта енгізіңіз." << endl;
            i--;
            continue;
        }
        scores.push_back(val);
    }
    return scores;
}
void printScores(const string& title, const vector<int>& scores) {
    recordStep("Тізім шығарылды: " + title);
    cout << "--- " << title << " (саны: " << scores.size() << ") ---" << endl;
    if (scores.empty()) {
        cout << "Тізім бос." << endl;
        return;
    }
    for (int s : scores) {
        cout << s << " ";
    }
    cout << endl;
}
double calculateAverage(const vector<int>& scores) {
    recordStep("Орташа балл есептелді");
    if (scores.empty()) {
        return 0.0;
    }
    int sum = 0;
    for (int s : scores) {
        sum += s;
    }
    return static_cast<double>(sum) / scores.size();
}
int findMax(const vector<int>& scores) {
    recordStep("Ең жоғары балл анықталды");
    int maxVal = scores[0];
    for (int s : scores) {
        if (s > maxVal) {
            maxVal = s;
        }
    }
    return maxVal;
}
int findMin(const vector<int>& scores) {
    recordStep("Ең төменгі балл анықталды");
    int minVal = scores[0];
    for (int s : scores) {
        if (s < minVal) {
            minVal = s;
        }
    }
    return minVal;
}
vector<int> filterPassed(const vector<int>& scores, int passingScore) {
    recordStep("Өту балы бойынша сүзгіден өткізілді");
    vector<int> passed;
    for (int s : scores) {
        if (s >= passingScore) {
            passed.push_back(s);
        }
    }
    return passed;
}
void sortDescending(vector<int>& scores) {
    recordStep("Балдар кему ретімен сұрыпталды");
    for (size_t i = 0; i < scores.size(); i++) {
        for (size_t j = i + 1; j < scores.size(); j++) {
            if (scores[j] > scores[i]) {
                int temp = scores[i];
                scores[i] = scores[j];
                scores[j] = temp;
            }
        }
    }
}
void printSummary(const vector<int>& scores, int passingScore) {
    if (scores.empty()) {
        cout << "Талдау жасау үшін дерек жоқ." << endl;
        return;
    }
    printScores("Барлық балдар", scores);
    cout << "Орташа балл: " << calculateAverage(scores) << endl;
    cout << "Максимум: " << findMax(scores) << endl;
    cout << "Минимум: " << findMin(scores) << endl;
    vector<int> passed = filterPassed(scores, passingScore);
    printScores("Өткен балдар", passed);
    vector<int> sorted = scores;
    sortDescending(sorted);
    printScores("Кему ретімен сұрыпталған балдар", sorted);
}
int main() {
    vector<int> studentScores = inputScores();
    if (studentScores.empty()) {
        cout << "Балдар енгізілмеді. Бағдарлама аяқталды." << endl;
        return 0;
    }
    int passingScore;
    do {
        cout << "Өту балын енгізіңіз: ";
        cin >> passingScore;
        if (passingScore < 0) {
            cout << "Қате: өту балы теріс сан болмауы керек! Қайта енгізіңіз." << endl;
        }
    } while (passingScore < 0);
    printSummary(studentScores, passingScore);
    cout << "\nЖалпы орындалған операция саны: " << g_totalSteps << endl;
    return 0;
}
