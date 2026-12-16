#define _CRT_SECURE_NO_WARNINGS

#include "Queue.h"

// Конструктор
LinkedQueue::LinkedQueue()
{
    frontNode = nullptr;
    rearNode = nullptr;
}

// Проверка пустоты очереди
bool LinkedQueue::empty() const
{
    return frontNode == nullptr;
}

// Добавление элемента
void LinkedQueue::push(int value)
{
    QueueNode* newNode =
        new QueueNode{ value, nullptr };
    //если очередь была пустой, 
    //новый узел одновременно становится первым и последним
    if (empty())
    {
        frontNode = newNode;
        rearNode = newNode;
    }
    //Если очередь уже содержит элементы
    else
    {
        //новый узел присоединяется после последнего
        rearNode->next = newNode;
        rearNode = newNode;
    }
}

// Извлечение первого элемента
int LinkedQueue::pop()
{
    if (empty())
    {
        return -1;
    }
    //временный указатель на первый узел
    QueueNode* temp = frontNode;
    //Сохраняется значение первого узла
    int value = temp->data;
    //Начало очереди перемещается на следующий узел
    frontNode = frontNode->next;

    if (frontNode == nullptr)
    {
        rearNode = nullptr;
    }

    delete temp;

    return value;
}

// Очистка очереди
void LinkedQueue::clear()
{
    while (!empty())
    {
        pop();
    }
}

// Деструктор
LinkedQueue::~LinkedQueue()
{
    clear();
}