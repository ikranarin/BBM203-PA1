#include "WagonList.h"
#include <iostream>

WagonList::~WagonList() { clear(); }

void WagonList::clear()
{
    Wagon* current = front;
    while (current)
    {
        Wagon* next = current->getNext();
        delete current;
        current = next;
    }

    front = nullptr;
    rear = nullptr;
    totalWeight = 0;
}

WagonList::WagonList(WagonList &&other) noexcept
{
    this->front = other.front;
    this->rear = other.rear;
    this->totalWeight = other.totalWeight;

    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
}

WagonList &WagonList::operator=(WagonList &&other) noexcept
{
    if (this == &other)
        return *this;

    this->clear();

    this->front = other.front;
    this->rear = other.rear;
    this->totalWeight = other.totalWeight;

    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;

    return *this;
}

Wagon *WagonList::findById(int id)
{
    Wagon* current = front;
    while (current != nullptr)
    {
        if (current->getID() == id)
            return current;
        current = current->getNext();
    }
    return nullptr;
}

void WagonList::addWagonToRear(Wagon *w)
{
   if (!w) return;

    if (front == nullptr)
    {
        front = w;
        rear = w;
        w->setPrev(nullptr);
        w->setNext(nullptr);
    }
    else
    {
        rear->setNext(w);
        w->setPrev(rear);
        w->setNext(nullptr);
        rear = w;
    }

    totalWeight += w->getWeight();
}

int WagonList::getTotalWeight() const { return totalWeight; }

bool WagonList::isEmpty() const
{
    return (front == nullptr);
}

void WagonList::insertSorted(Wagon *wagon)
{
    if (!wagon) return;

    if (front == nullptr)
    {
        front = rear = wagon;
        wagon->setNext(nullptr);
        wagon->setPrev(nullptr);
    }
    else if (wagon->getWeight() > front->getWeight())
    {
        wagon->setNext(front);
        wagon->setPrev(nullptr);
        front->setPrev(wagon);
        front = wagon;
    }
    else
    {
        Wagon* current = front;
        while (current->getNext() != nullptr && current->getNext()->getWeight() >= wagon->getWeight())
        {
            current = current->getNext();
        }

        wagon->setNext(current->getNext());
        wagon->setPrev(current);
        current->setNext(wagon);

        if (wagon->getNext() != nullptr)
            wagon->getNext()->setPrev(wagon);
        else
            rear = wagon;
    }

    totalWeight += wagon->getWeight();
}

void WagonList::appendList(WagonList &&other)
{
    if (other.isEmpty())
        return;

    if (isEmpty())
    {
        front = other.front;
        rear = other.rear;
        totalWeight = other.totalWeight;
    }
    else
    {
        rear->setNext(other.front);
        other.front->setPrev(rear);
        rear = other.rear;
        totalWeight += other.totalWeight;
    }

    other.front = nullptr;
    other.rear = nullptr;
    other.totalWeight = 0;
}

Wagon *WagonList::detachById(int id)
{
    if (front == nullptr) return nullptr;

    Wagon* target = findById(id);
    if (target == nullptr) return nullptr;

    Wagon* prevNode = target->getPrev();
    Wagon* nextNode = target->getNext();

    if (prevNode)
        prevNode->setNext(nextNode);
    else
        front = nextNode;

    if (nextNode)
        nextNode->setPrev(prevNode);
    else
        rear = prevNode;

    target->setPrev(nullptr);
    target->setNext(nullptr);

    totalWeight -= target->getWeight();
    if (totalWeight < 0) totalWeight = 0;

    std::cout << "Wagon " << target->getID() << " detached from Wagon List. " << std::endl;

    return target;
}

WagonList WagonList::splitAtById(int id)
{
   WagonList newList;

    Wagon* splitPoint = findById(id);
    if (splitPoint == nullptr)
        return newList;

    if (splitPoint == front)
    {
        newList.front = front;
        newList.rear = rear;
        newList.totalWeight = totalWeight;

        front = nullptr;
        rear = nullptr;
        totalWeight = 0;
        return newList;
    }

    Wagon* beforeSplit = splitPoint->getPrev();

    beforeSplit->setNext(nullptr);
    splitPoint->setPrev(nullptr);

    newList.front = splitPoint;
    newList.rear = rear;

    int newTotal = 0;
    Wagon* temp = newList.front;
    while (temp)
    {
        newTotal += temp->getWeight();
        temp = temp->getNext();
    }
    newList.totalWeight = newTotal;

    int remainingTotal = 0;
    Wagon* temp2 = front;
    while (temp2)
    {
        remainingTotal += temp2->getWeight();
        temp2 = temp2->getNext();
    }
    totalWeight = remainingTotal;

    rear = beforeSplit;

    return newList;
}

void WagonList::print() const
{
    std::cout << *this << std::endl;
    return;
}

std::ostream &operator<<(std::ostream &os, const WagonList &list)
{
    if (list.isEmpty())
        return os;

    Wagon *current = list.front;

    while (current)
    {
        os << "W" << current->getID() << "(" << current->getWeight() << "ton)";
        if (current->getNext())
            os << " - ";
        current = current->getNext();
    }
    return os;
}