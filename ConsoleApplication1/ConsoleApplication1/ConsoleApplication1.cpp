// AK_L11.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//


#include <iostream>
#include <string>

#include "MyList.h"
using namespace std;


int main() {

    setlocale(LC_ALL, "Russian");

    //выполнение задания лабораторной работы
    cout << "--------------Лабораторная работа 11------------- " << endl;
    cout << endl;

    //создаем объект управления списками
    CListManager manager;

    cout << "Добавляем студентов в список:" << endl;
    //добавляем студентов
    manager.add_student("Иванов");
    manager.add_student("Петров");
    manager.add_student("Сидоров");
    manager.add_student("Кузнецов");
    manager.add_student("Смирнов");
    manager.add_student("Краснов");
    manager.show_students();
    cout << endl;

    cout << "Добавляем предметы в список дисциплин:" << endl;
    manager.add_discipline("Математика");
    manager.add_discipline("Физика");
    manager.add_discipline("Информатика");
    manager.add_discipline("География");
    manager.show_disciplines();
    cout << endl;

    // Записываем студентов на дисциплины
    cout << "Записываем студентов на дисциплины:" << endl;
    manager.enroll_student_in_discipline("Иванов", "Математика");
    manager.enroll_student_in_discipline("Иванов", "Физика");

    manager.enroll_student_in_discipline("Петров", "Математика");

    manager.enroll_student_in_discipline("Сидоров", "Математика");
    manager.enroll_student_in_discipline("Сидоров", "География");

    manager.enroll_student_in_discipline("Кузнецов", "Математика");
    manager.enroll_student_in_discipline("Кузнецов", "Информатика");

    manager.enroll_student_in_discipline("Смирнов", "Математика");

    manager.enroll_student_in_discipline("Краснов", "Математика");
    manager.enroll_student_in_discipline("Краснов", "Физика");
    manager.enroll_student_in_discipline("Краснов", "Информатика");
    cout << endl;

    manager.show_students_with_disciplines();
    cout << endl;
    manager.print_pop_discipline();

    //Удаляем студентов
    cout << "Удаляем студентов из списка:" << endl;

    manager.delete_student("Сидоров");
    cout << "Студент Сидоров удален..." << endl;
    manager.delete_student("Иванов");
    cout << "Студент Иванов удален..." << endl;
    cout << endl;
    //Удаляем дисциплины
    cout << "Удаляем дисциплины из списка:" << endl;
    manager.delete_discipline("Информатика");
    cout << "Информатика удалена..." << endl;
    cout << endl;

    //Выводим обновленный список 
    cout << "Выводим обновленный список:" << endl;
    manager.show_students_with_disciplines();
    cout << endl;
    manager.print_pop_discipline();
    return 0;
}


//((MyList*)student_node->list)->push_back(discipline_name);
