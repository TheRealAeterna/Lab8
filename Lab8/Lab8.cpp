#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Stop {
    string name;
    Stop* next;
    int price_to_next; 
};

vector<Stop*> heads; 

void initRoutes() {

    Stop* a = new Stop{ "A", nullptr, 10 };
    Stop* b = new Stop{ "B", nullptr, 15 };
    Stop* c = new Stop{ "C", nullptr, 0 };
    a->next = b;
    b->next = c;
    heads.push_back(a);

    Stop* x = new Stop{ "X", nullptr, 20 };
    Stop* y = new Stop{ "Y", nullptr, 0 };
    x->next = y;
    heads.push_back(x);

    Stop* m = new Stop{ "М", nullptr, 0 };
    heads.push_back(m);
}

void showAllStops() {
    for (int i = 0; i < heads.size(); i++) {
        cout << "Ветка " << i + 1 << ": ";
        Stop* current = heads[i];
        while (current != nullptr) {
            cout << current->name;
            if (current->next != nullptr) {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << endl;
    }
}

void findPathAndCost(string start, string end) {
    for (int branch = 0; branch < heads.size(); branch++) {
        Stop* current = heads[branch];
        Stop* startPtr = nullptr;


        while (current != nullptr && startPtr == nullptr) {
            if (current->name == start) {
                startPtr = current;
            }
            else {
                current = current->next;
            }
        }

        if (startPtr != nullptr) {

            Stop* traveler = startPtr;
            int totalCost = 0;
            cout << "Путь: " << traveler->name;
            bool found = false;

            while (traveler != nullptr && !found) {
                if (traveler->name == end) {
                    found = true;
                    break;
                }
                if (traveler->next == nullptr) {
                    break; 
                }
                totalCost += traveler->price_to_next;
                traveler = traveler->next;
                cout << " -> " << traveler->name;
            }

            if (found) {
                cout << "\nОбщая стоимость: " << totalCost << " руб." << endl;
                if (traveler->next == nullptr) {
                    cout << "Это конечная остановка, автобус дальше не идет." << endl;
                }
            }
            else {
                cout << "\nОстановка '" << end << "' не найдена на этом маршруте после '" << start << "'." << endl;
            }
            return;
        }
    }
    cout << "Стартовая остановка '" << start << "' не найдена ни в одной ветке." << endl;
}

void addStopToEnd(int branchIndex, string name, int price_from_last) {
    if (branchIndex < 0 || branchIndex >= heads.size()) {
        cout << "Неверный номер ветки." << endl;
        return;
    }
    Stop* current = heads[branchIndex];
    if (current == nullptr) {
        heads[branchIndex] = new Stop{ name, nullptr, 0 };
        return;
    }

    while (current->next != nullptr) {
        current = current->next;
    }

    current->price_to_next = price_from_last;

    current->next = new Stop{ name, nullptr, 0 };
    cout << "Остановка добавлена." << endl;
}

int main() {
    setlocale(LC_ALL, "rus");
    initRoutes();
    int choice;

    bool running = true;

    while (running) {
        cout << "\nМеню:\n";
        cout << "1. Показать все остановки\n";
        cout << "2. Найти путь и стоимость\n";
        cout << "3. Добавить остановку в конец ветки\n";
        cout << "4. Выход\n";
        cout << "Выберите пункт: ";
        cin >> choice;

        string start, end;
        string name;

        switch (choice) {
            case 1:
                showAllStops();
                break;
            case 2:
                
                cout << "Введите начальную остановку: ";
                cin >> start;
                cout << "Введите конечную остановку: ";
                cin >> end;
                findPathAndCost(start, end);
                break;
            case 3:
                int branch;
                
                int price;
                cout << "Номер ветки (1.." << heads.size() << "): ";
                cin >> branch;
                cout << "Название новой остановки: ";
                cin >> name;
                cout << "Цена проезда от предыдущей остановки до новой: ";
                cin >> price;
                addStopToEnd(branch - 1, name, price);
                break;
            case 4:
                running = false;
                break;
            default:
                cout << "unknown command" << endl;
        }
    }



    return 0;
}