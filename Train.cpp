#include "Train.h"
#include <iostream>

Train::Train() : name(""), destination(Destination::OTHERS), totalWeight(0), nextLocomotive(nullptr) {}
Train::Train(const std::string &_name, Destination _dest) : name(_name), destination(_dest), totalWeight(0), nextLocomotive(nullptr) {}
Train::~Train() { clear(); }

void Train::appendWagonList(WagonList &&wl)
{
    wagons.appendList(std::move(wl));
    totalWeight = wagons.getTotalWeight();
}

void Train::addWagonToRear(Wagon *w)
{
    wagons.addWagonToRear(w);
    totalWeight = wagons.getTotalWeight();
}

void Train::clear()
{ 
    wagons.clear();
    totalWeight = 0;
    nextLocomotive = nullptr;
}

void Train::print() const
{
    std::cout << "Train " << name << " (" << totalWeight << " tons): ";
    std::cout << wagons << std::endl;
}

Train *Train::verifyCouplersAndSplit(int splitCounter)
{
    Wagon* cur = wagons.getRear();
    int trailingWeight = 0;

    while (cur)
    {
        if (trailingWeight > cur->getMaxCouplerLoad())
        {
            Wagon* startNew = cur->getNext();
            if (startNew == nullptr)
            {
                return nullptr;
            }

            WagonList rearSegment = wagons.splitAtById(startNew->getID());

            std::string newName = name + "_split_" + std::to_string(splitCounter);
            Train* newTrain = new Train(newName, destination);
            newTrain->appendWagonList(std::move(rearSegment));

            totalWeight = wagons.getTotalWeight();

            std::cout << "Train " << name
                      << " split due to coupler overload before Wagon "
                      << startNew->getID() << std::endl;
            std::cout << newTrain->wagons << std::endl;

            return newTrain;
        }

        trailingWeight += cur->getWeight();
        cur = cur->getPrev();
    }

    return nullptr;
}