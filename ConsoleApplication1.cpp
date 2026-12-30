// ConsoleApplication1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

constexpr std::size_t N = 3;

struct Order {
    std::string name;
    int quantity;
    double price;
};

bool readOrders(Order* orders, std::size_t size, const char* filename) {
    std::ifstream file(filename);
    if (file.is_open() == 0) {
        return false;
    }
    for (std::size_t i = 0; i < size; i++) {
        if (!(file >> orders[i].name >> orders[i].quantity >> orders[i].price)) {
            return false;
        }
    }
    file.close();
    return true;
}

double totalSum(Order* orders, std::size_t size) {
    int sum = 0;
    for (std::size_t i = 0; i < size; i++) {
        sum += orders[i].quantity * orders[i].price;
    }
    return sum;
}

void sortOrders(Order* orders, std::size_t size) {
    if (size == 0) {
        return;

    }
    for (std::size_t i = 0; i < size - 1; i++) {
        for (std::size_t j = 0; j < size - i - 1; j++) {
            if (orders[j].quantity * orders[j].price < orders[j + 1].quantity) {
                Order temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
            }
        }
    }
}
bool writeOrders(Order* orders, std::size_t size, const char* filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    for (std::size_t i = 0; i < size; i++) {
        file << orders[i].name << " " << orders[i].quantity << " " << orders[i].price << " " << " " << orders[i].price * orders[i].quantity << "\n";


    }
    file.close();
    return true;
}
int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Order orders[N];
    if (!readOrders(orders, N, "input.txt")) {
        std::cout << "Ошибка чтения файла" << std::endl;
        return 1;
    }
    std::cout << "Общая сумма: " << totalSum(orders, N) << "\n";
    sortOrders(orders, N);
    if (!writeOrders(orders, N, "output.txt")) {
        std::cout << "Ошибка записи файла" << std::endl;
        return 1;

    }
    std::cout << "Размер массива: " << sizeof(orders) << "\n";
    std::cout << "Размер указателя" << sizeof(Order*) << "\n";
    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
