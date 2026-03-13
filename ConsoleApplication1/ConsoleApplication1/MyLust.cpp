
#include <iostream>
#include <string>

#include "MyList.h"
using namespace std;


//Определение функций класса списка СMyList
//

// Добавить элемент в конец списка
void CMyList::push_back(const string& value) {
    //создаем новый элемент списка
    Node* newNode = new Node(value);
    //если список пуст?  
    if (head == nullptr) {
        //устанавливаем указатель на первый элемент списка
        head = tail = newNode;
    }
    else {
        //добавляем новый элемент в хвост списка
        tail->next = newNode;
        tail = newNode;
    }
}

// Удалить элемент по значению
bool  CMyList::remove(const string& value) {
    if (head == nullptr) return false;

    // если удаляем первый элемент
    if (head->data == value) {
        //сохранием указатель на первый элемент в temp
        Node* temp = head;
        //переписываем указатель 
        //второй элемент списка становится первым 
        head = head->next;
        //очищаем память занятую удаленным элементом 
        delete temp;
        //если второй элемент списка был пуст - список пуст
        if (!head) tail = nullptr;
        return true;
    }

    // Ищем элемент в списке
    Node* current = head;
    //проводим проверку всех элементов списка на искомое значение
    while (current->next && current->next->data != value) {
        current = current->next;
    }
    //если элемент найден, т.е. указатель на него не равен nullptr
    if (current->next) {
        Node* temp = current->next;
        current->next = current->next->next;
        if (!current->next) tail = current;
        delete temp;
        return true;
    }

    return false;
}

// Проверить, есть ли элемент в списке
bool  CMyList::contains(const string& value) const {
    Node* current = head;
    while (current) {
        if (current->data == value) return true;
        current = current->next;
    }
    return false;
}

//получить указатель на элемент списка
Node* CMyList::get_node(const string& value) const {
    Node* current = head;
    while (current) {
        if (current->data == value) return current;
        current = current->next;
    }
    //если такого элемента не существует - возвращаем nullptr
    return nullptr;
}


// Вывести список
void CMyList::print() const {
    //список пуст?
    if (head == nullptr) cout << "Список пуст!!!";

    Node* current = head;
    //выводим содержимое поля data каждого элемента из списка 
    while (current) {
        cout << current->data;
        if (current->next) cout << ",";
        cout << " ";
        current = current->next;
    }
    cout << endl;
}

// Очистить список
void CMyList::clear() {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}
//получить количество элементов в списке
int CMyList::Get_list_count() {
    int counter = 0;
    Node* current = head;
    while (current) {
        current = current->next;
        counter++;
    }
    return counter;
}




//Определение функций класса управления списками CListManager
//

// Добавить студента
void CListManager::add_student(const string& name) {
    students_list.push_back(name);
    //получаем указатель на элемент списка студента
    Node* student_node = students_list.get_node(name);
    //добавляем список дисциплин для каждого студента
    CMyList* student_disciplines_list = new CMyList;

    student_node->list = (void*)student_disciplines_list;
}

// Добавить дисциплину
void CListManager::add_discipline(const string& name) {
    disciplines_list.push_back(name);
    //получаем указатель на элемент списка дисциплин 
    Node* discipline_node = disciplines_list.get_node(name);
    //добавляем список студентов для каждой дисциплины
    CMyList* discipline_students_list = new CMyList;

    discipline_node->list = (void*)discipline_students_list;
}

// Удалить студента
void CListManager::delete_student(const string& name) {
    //сначала удаляем список дисциплин
    Node* student_node = students_list.get_node(name);
    CMyList* student_disciplines_list = (CMyList*)student_node->list;
    student_disciplines_list->clear();
    //затем удаляем студента из списка
    students_list.remove(name);
    //в реальной жизни, после удаления студента необходимо 
    //в дисциплинах проверить списки студентов и удалить из них.
    Node* discipline_node = disciplines_list.getHead();
    while (discipline_node) {
        //получаем указатель на список дисциплин студента
        CMyList* discipline_students_list = (CMyList*)discipline_node->list;
        //убираем студента из списка дисциплины
        discipline_students_list->remove(name);
        //переходим к обработке следующего элемента списка
        discipline_node = discipline_node->next;

    }

}

// Удалить дисциплину
void CListManager::delete_discipline(const string& name) {
    //сначала удаляем список студентов записанных на эту дисциплину
    Node* discipline_node = disciplines_list.get_node(name);
    CMyList* discipline_students_list = (CMyList*)discipline_node->list;
    discipline_students_list->clear();
    //затем  дисциплину из списка
    disciplines_list.remove(name);

    //после удаления дисциплины необходимо обновить список дисциплин для каждого студента
    Node* student_node = students_list.getHead();
    while (student_node) {
        //получаем указатель на список дисциплин студента
        CMyList* student_disciplines_list = (CMyList*)student_node->list;
        //удаляем дисциплину из списка студента
        student_disciplines_list->remove(name);
        //переходим к обработке следующего элемента списка
        student_node = student_node->next;
    }

}

// Записать студента на дисциплину (в простом случае - просто добавляем в списки)
void CListManager::enroll_student_in_discipline(const string& student_name, const string& discipline_name) {
    // В данном упрощенном варианте просто проверяем существование и добавляем
    if (students_list.contains(student_name) && disciplines_list.contains(discipline_name)) {
        //добавляем дисциплину в список дисциплин для конкретного студента
        //получаем указатель на элемент списка по имени студента  
        Node* student_node = students_list.get_node(student_name);
        //получаем указатель на список дисциплин для конкретного стулента 
        CMyList* student_disciplines_list = (CMyList*)student_node->list;
        //добавляем дисциплину в список дисциплин студента
        student_disciplines_list->push_back(discipline_name);

        //записываем студента "student_name" в список дисциплины с именем "discipline_name"
        Node* discipline_node = disciplines_list.get_node(discipline_name);
        //получаем указатель на список студентов для конкретной дисциплины 
        CMyList* discipline_students_list = (CMyList*)discipline_node->list;
        //добавляем студента в список дисциплины 
        discipline_students_list->push_back(student_name);

        cout << "Студент " << student_name << " записан на дисциплину " << discipline_name << endl;
    }
    else {
        cout << "Ошибка: студент или дисциплина не найдены" << endl;
    }
}

// Вывести список студентов с дисциплинами
void CListManager::show_students_with_disciplines() {
    cout << "Студенты и их дисциплины:" << endl;
    Node* student_node = students_list.getHead();
    while (student_node) {
        cout << "Студент: " << student_node->data << endl;
        cout << "Выбранные дисциплины: ";
        //получаем указатель на список дисциплин для конкретного стулента 
        CMyList* student_disciplines_list = (CMyList*)student_node->list;
        //выводим список дисциплин студента
        student_disciplines_list->print();

        //cout << endl;
        student_node = student_node->next;
    }
}

// Показать все студентов
void CListManager::show_students() {
    cout << "Список студентов: ";
    students_list.print();
}

// Показать все дисциплины
void CListManager::show_disciplines() {
    cout << "Список дисциплин: ";
    disciplines_list.print();
}

//определение и вывод дисциплины с наибольшим количеством студентов
void CListManager::print_pop_discipline() {
    //максимальное число студентов записанных на какую-то дисциплину
    int counter_max = 0;
    //получаем указатель на первый элемент списка дисциплин
    Node* discipline_node = disciplines_list.getHead();
    //проверяем список дисциплин
    while (discipline_node) {

        //получаем указатель на список студентов этой дисциплины
        CMyList* discipline_students_list = (CMyList*)discipline_node->list;
        int counter_student = discipline_students_list->Get_list_count();
        //сохраняем максимальное значение студентов на дисциплине
        if (counter_student > counter_max) {
            counter_max = counter_student;
        }

        //меняем указатель на следующий элемент списка
        discipline_node = discipline_node->next;
    }

    //cout << "\n counter Max =  " << counter_max << "\n";
    discipline_node = disciplines_list.getHead();
    while (discipline_node) {
        CMyList* discipline_students_list = (CMyList*)discipline_node->list;
        int counter_student = discipline_students_list->Get_list_count();
        if (counter_student == counter_max) {
            cout << "самая(ые) популярная(ые) дисциплина(ы) = " << discipline_node->data << endl << endl;

        }
        //меняем указатель на следующий элемент списка
        discipline_node = discipline_node->next;

    }
}
