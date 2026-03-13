#pragma once
#include <iostream>
#include <string>
using namespace std;

// Узел списка
struct Node {
    string data;
    void* list;// список предметов для студента или список студентов для предметов

    Node* next;

    Node(const string& value) {
        data = value, next = nullptr, list = nullptr;
    }
};

// Класс списка
class CMyList {
private:
    //указатель на первый элемент списка
    Node* head;
    //указатель на "хвост" списка
    Node* tail;

public:
    CMyList() : head(nullptr), tail(nullptr) {}

    // Добавить элемент в конец списка
    void push_back(const string& value);

    // Удалить элемент по значению
    bool remove(const string& value);

    // Проверить, есть ли элемент в списке
    bool contains(const string& value) const; // const - функция не изменяет объект класса

    //получить указатель на элемент списка
    Node* get_node(const string& value) const;

    // Вывести список
    void print() const;

    // Получить начало списка
    Node* getHead() const { return head; }

    // Проверить, пуст ли список
    bool empty() const { return head == nullptr; }

    // Очистить список
    void clear();

    //получить количество элементов в списке
    int Get_list_count();
};


// Класс управления списками
class CListManager {
private:
    CMyList students_list;
    CMyList disciplines_list;

public:
    // Добавить студента
    void add_student(const string& name);

    // Добавить дисциплину
    void add_discipline(const string& name);

    // Удалить студента
    void delete_student(const string& name);

    // Удалить дисциплину
    void delete_discipline(const string& name);

    // Записать студента на дисциплину (в простом случае - просто добавляем в списки)
    void enroll_student_in_discipline(const string& student_name, const string& discipline_name);

    // Вывести список студентов с дисциплинами
    void show_students_with_disciplines();

    // Показать все студентов
    void show_students();

    // Показать все дисциплины
    void show_disciplines();

    //определение и вывод дисциплины с наибольшим количеством студентов
    void print_pop_discipline();

};


