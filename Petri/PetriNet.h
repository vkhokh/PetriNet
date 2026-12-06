#pragma once
#include <iostream>
#include <vector>
#include <stdexcept>

class PetriNet {
private:
    int placesCount;
    int transitionsCount;

    // Текущая маркировка
    std::vector<int> marking;

    // Начальная маркировка
    std::vector<int> initialMarking;

    // Матрица входных дуг
    std::vector<std::vector<int>> pre;

    // Матрица выходных дуг
    std::vector<std::vector<int>> post;

    void checkPlace(int place) const {
        if (place < 0 || place >= placesCount)
            throw std::out_of_range("Некорректный номер позиции");
    }

    void checkTransition(int transition) const {
        if (transition < 0 || transition >= transitionsCount)
            throw std::out_of_range("Некорректный номер перехода");
    }

public:
    PetriNet(int places, int transitions) {
        if (places <= 0 || transitions <= 0)
            throw std::invalid_argument("Некорректный размер сети");

        placesCount = places;
        transitionsCount = transitions;

        marking.resize(places, 0);
        initialMarking.resize(places, 0);

        pre.resize(
            places,
            std::vector<int>(transitions, 0)
        );

        post.resize(
            places,
            std::vector<int>(transitions, 0)
        );
    }

    // Добавление входной дуги: позиция -> переход
    void addInputArc(int place, int transition,
        int weight = 1) {
        checkPlace(place);
        checkTransition(transition);

        if (weight <= 0)
            throw std::invalid_argument("Некорректный вес дуги");

        pre[place][transition] += weight;
    }

    // Добавление выходной дуги: переход -> позиция
    void addOutputArc(int transition, int place,
        int weight = 1) {
        checkPlace(place);
        checkTransition(transition);

        if (weight <= 0)
            throw std::invalid_argument("Некорректный вес дуги");

        post[place][transition] += weight;
    }

    // Установка начальной маркировки
    void setMarking(const std::vector<int>& newMarking) {
        if (newMarking.size() != marking.size())
            throw std::invalid_argument("Некорректный размер маркировки");

        for (int tokens : newMarking) {
            if (tokens < 0)
                throw std::invalid_argument(
                    "Количество фишек не может быть отрицательным"
                );
        }

        marking = newMarking;
        initialMarking = newMarking;
    }

    // Проверка разрешенности перехода
    bool isEnabled(int transition) const {
        checkTransition(transition);

        for (int i = 0; i < placesCount; i++) {
            if (marking[i] < pre[i][transition])
                return false;
        }

        return true;
    }

    // Срабатывание перехода
    bool fire(int transition) {
        if (!isEnabled(transition))
            return false;

        for (int i = 0; i < placesCount; i++) {
            marking[i] = marking[i]
                - pre[i][transition]
                + post[i][transition];
        }

        return true;
    }

    // Получение всех разрешенных переходов
    std::vector<int> getEnabledTransitions() const {
        std::vector<int> result;

        for (int j = 0; j < transitionsCount; j++) {
            if (isEnabled(j))
                result.push_back(j);
        }

        return result;
    }

    // Проверка тупикового состояния
    bool isDeadlock() const {
        return getEnabledTransitions().empty();
    }

    // Получение текущей маркировки
    const std::vector<int>& getMarking() const {
        return marking;
    }

    // Возвращение к начальной маркировке
    void reset() {
        marking = initialMarking;
    }

    // Вывод текущей маркировки
    void printMarking() const {
        std::cout << "Маркировка M = (";

        for (int i = 0; i < placesCount; i++) {
            std::cout << marking[i];

            if (i != placesCount - 1)
                std::cout << ", ";
        }

        std::cout << ")\n";
    }

    // Вывод разрешенных переходов
    void printEnabledTransitions() const {
        std::cout << "Разрешенные переходы: ";

        std::vector<int> enabled = getEnabledTransitions();

        if (enabled.empty()) {
            std::cout << "отсутствуют";
        }
        else {
            for (int t : enabled)
                std::cout << "t" << t << " ";
        }

        std::cout << "\n";
    }

    // Получение матрицы инцидентности
    std::vector<std::vector<int>>
        getIncidenceMatrix() const {
        std::vector<std::vector<int>> matrix(
            placesCount,
            std::vector<int>(transitionsCount)
        );

        for (int i = 0; i < placesCount; i++) {
            for (int j = 0; j < transitionsCount; j++) {
                matrix[i][j] = post[i][j] - pre[i][j];
            }
        }

        return matrix;
    }
};
