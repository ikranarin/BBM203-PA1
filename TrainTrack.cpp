#include "TrainTrack.h"
#include <iostream>

bool TrainTrack::autoDispatch = false;

TrainTrack::TrainTrack()
    : firstLocomotive(nullptr),
      lastLocomotive(nullptr),
      destination(Destination::OTHERS),
      totalWeight(0), trainCounter(0)
{
}

TrainTrack::TrainTrack(Destination _dest)
    : firstLocomotive(nullptr),
      lastLocomotive(nullptr),
      destination(_dest),
      totalWeight(0), trainCounter(0)
{
}

TrainTrack::~TrainTrack()
{
    while (firstLocomotive)
    {
        Train* t = departTrain();
        if (t) delete t;
    }
    totalWeight = 0;
    lastLocomotive = nullptr;
}

std::string TrainTrack::generateTrainName()
{
    ++trainCounter;
    return "Train_" + destinationToString(destination) + "_" + std::to_string(trainCounter);
}

void TrainTrack::addTrain(Train *train)
{
    if (!train) return; 

    if (firstLocomotive == nullptr)
    {
        firstLocomotive = lastLocomotive = train;
    }
    else
    {
        lastLocomotive->setNext(train);
        lastLocomotive = train;
    }

    totalWeight += train->getTotalWeight();

    while (autoDispatch && totalWeight > AUTO_DISPATCH_LIMIT && !isEmpty())
    {
        Train* departed = departTrain();
        if (departed)
        {
            std::cout << "Train " << departed->getName() 
                      << " departed from Track " << destinationToString(destination) << ".\n";
            std::cout << "Auto-dispatch: departing " << departed->getName() << " to make room.\n";
            delete departed;
        }
    }
}

Train *TrainTrack::departTrain()
{
    if (firstLocomotive == nullptr)
        return nullptr;

    Train* removed = firstLocomotive;
    firstLocomotive = removed->getNext();

    if (firstLocomotive == nullptr)
        lastLocomotive = nullptr;

    removed->setNext(nullptr);

    totalWeight -= removed->getTotalWeight();
    if (totalWeight < 0) totalWeight = 0;

    return removed;
}

bool TrainTrack::isEmpty() const
{
    return (firstLocomotive == nullptr);
}

Train *TrainTrack::findTrain(const std::string &name) const
{
    Train* cur = firstLocomotive;
    while (cur)
    {
        if (cur->getName() == name)
            return cur;
        cur = cur->getNext();
    }
    return nullptr;
}

void TrainTrack::printTrack() const
{
    if (isEmpty())
        return;

    Train *current = firstLocomotive;

    std::cout << "[Track " << static_cast<int>(firstLocomotive->destination) << "] ";
    while (current)
    {
        std::cout << current->getName() << "(" << current->getTotalWeight() << "ton)-" << current->getWagons() << " -> ";
        current = current->getNext();
    }
    std::cout << std::endl;
    return;
}