
#include <iostream>
#include <clocale>
#include "PetriNet.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    // Создаем сеть: 3 позиции, 2 перехода
    PetriNet net(3, 2);

    // Создаем входные дуги
    net.addInputArc(0, 0, 2);
    net.addInputArc(1, 1);

    // Создаем выходные дуги
    net.addOutputArc(0, 1);
    net.addOutputArc(1, 2);

    // Начальная маркировка
    net.setMarking({ 2, 0, 0 });

    cout << "Начальная маркировка:\n";
    net.printMarking();
    net.printEnabledTransitions();

    cout << "\nВыполняем переход t0:\n";

    if (net.fire(0))
        net.printMarking();
    else
        cout << "Переход не разрешен\n";

    net.printEnabledTransitions();

    cout << "\nВыполняем переход t1:\n";

    if (net.fire(1))
        net.printMarking();
    else
        cout << "Переход не разрешен\n";

    net.printEnabledTransitions();

    if (net.isDeadlock())
        cout << "\nОбнаружена тупиковая маркировка\n";

    cout << "\nВозвращение к начальной маркировке:\n";

    net.reset();
    net.printMarking();

    return 0;
}
