#ifndef QUEUE_H
#define QUEUE_H

struct QueueNode
{   //номер вершины графа
    int data;
    //адрес следующего узла
    QueueNode* next;
};
//класс собственной очереди
class LinkedQueue
{
//указатели только внутри класса
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
//функции вне класса
public:
    LinkedQueue();

    bool empty() const;
    //Добавляет элемент в конец очереди
    void push(int value);
    //Удаляет первый элемент очереди и возвращает его значение
    int pop();

    void clear();
    //Деструктор классаы
    ~LinkedQueue();
    //запрет копирования очереди
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;
};

#endif
