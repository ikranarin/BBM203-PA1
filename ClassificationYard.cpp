#include "ClassificationYard.h"
#include <iostream>

ClassificationYard::ClassificationYard() {}
ClassificationYard::~ClassificationYard() { clear(); }

WagonList &ClassificationYard::getBlockTrain(int destination, int cargoType)
{
    return blockTrains[destination][cargoType];
}

WagonList *ClassificationYard::getBlocksFor(Destination dest)
{
    return blockTrains[static_cast<int>(dest)];
}

void ClassificationYard::insertWagon(Wagon *w)
{
    if (!w)
        return;
    int dest = static_cast<int>(w->getDestination());
    int cargo = static_cast<int>(w->getCargoType());
    blockTrains[dest][cargo].insertSorted(w);
}

Train *ClassificationYard::assembleTrain(Destination dest, const std::string &trainName)
{
    int destIndex = static_cast<int>(dest);
    Train* train = new Train(trainName, dest);

    int blockCount = 0;
    int cargoIndices[NUM_CARGOTYPES_INT];
    int heaviestWeights[NUM_CARGOTYPES_INT];
    int hazIndex = -1;

    for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
    {
        WagonList& wl = blockTrains[destIndex][j];
        if (!wl.isEmpty())
        {
            if (static_cast<CargoType>(j) == CargoType::HAZARDOUS)
            {
                hazIndex = j;
                continue;
            }

            Wagon* frontW = wl.getFront();
            int heaviest = frontW ? frontW->getWeight() : 0;
            heaviestWeights[blockCount] = heaviest;
            cargoIndices[blockCount] = j;
            blockCount++;
        }
    }

    for (int a = 0; a < blockCount - 1; ++a)
    {
        for (int b = 0; b < blockCount - a - 1; ++b)
        {
            if (heaviestWeights[b] < heaviestWeights[b + 1])
            {
                int tempW = heaviestWeights[b];
                heaviestWeights[b] = heaviestWeights[b + 1];
                heaviestWeights[b + 1] = tempW;

                int tempIdx = cargoIndices[b];
                cargoIndices[b] = cargoIndices[b + 1];
                cargoIndices[b + 1] = tempIdx;
            }
        }
    }

    for (int i = 0; i < blockCount; ++i)
    {
        int cargoIdx = cargoIndices[i];
        WagonList& wl = blockTrains[destIndex][cargoIdx];
        train->appendWagonList(std::move(wl));
    }

    if (hazIndex != -1)
    {
        WagonList& hazList = blockTrains[destIndex][hazIndex];
        if (!hazList.isEmpty())
        {
            Wagon* hazWagon = hazList.getFront();
            if (hazWagon)
            {
                WagonList oneHazard;
                Wagon* detached = hazList.detachById(hazWagon->getID());
                if (detached)
                    oneHazard.addWagonToRear(detached);

                train->appendWagonList(std::move(oneHazard));
            }
        }
    }

    if (train->getWagons().isEmpty())
    {
        delete train;
        return nullptr;
    }

    return train;
}

bool ClassificationYard::isEmpty() const
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
        for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
            if (!blockTrains[i][j].isEmpty())
                return false;
    return true;
}

void ClassificationYard::clear()
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
        for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
            blockTrains[i][j].clear();
}

void ClassificationYard::print() const
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        std::cout << "Destination " 
                  << destinationToString(static_cast<Destination>(i)) 
                  << ":\n";

        for (int j = 0; j < NUM_CARGOTYPES_INT; ++j)
        {
            if (!blockTrains[i][j].isEmpty())
            {
                std::cout << "  CargoType " 
                          << cargoTypeToString(static_cast<CargoType>(j)) 
                          << ": ";
                blockTrains[i][j].print();
            }
        }
    }
}