#include "RailMarshal.h"
#include <iostream>
#include <sstream>
#include <algorithm>

RailMarshal::RailMarshal()
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
        departureYard[i] = TrainTrack(static_cast<Destination>(i));
}

RailMarshal::~RailMarshal()
{
    classificationYard.clear();
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        while (!departureYard[i].isEmpty())
        {
            Train* t = departureYard[i].departTrain();
            if (t) delete t;
            }
        }
    }

ClassificationYard &RailMarshal::getClassificationYard()
{
    return classificationYard;
}

TrainTrack &RailMarshal::getDepartureYard(Destination dest)
{
    int idx = static_cast<int>(dest);
    return departureYard[idx];
}

void RailMarshal::processCommand(const std::string &line)
{
    if (line.empty() || line[0] == '#')
        return;

    std::stringstream ss(line);
    std::string cmd;
    ss >> cmd;

    if (cmd == "ADD_WAGON")
    {
        int id, weight, maxLoad;
        std::string cargoStr, destStr;
        
        if (!(ss >> id >> cargoStr >> destStr >> weight >> maxLoad))
        {
            std::cout << "Error: Invalid ADD_WAGON parameters.\n";
            return;
        }

        CargoType cargo = parseCargo(cargoStr);
        Destination dest = parseDestination(destStr);

        Wagon* w = new Wagon(id, cargo, dest, weight, maxLoad);
        classificationYard.insertWagon(w);
        std::cout << "Wagon " << *w << " added to yard.\n";
    }
    else if (cmd == "ASSEMBLE_TRAIN")
    {
        std::string destStr;
        ss >> destStr;
        Destination dest = parseDestination(destStr);

        TrainTrack& track = getDepartureYard(dest);
        std::string trainName = track.generateTrainName();

        Train* t = classificationYard.assembleTrain(dest, trainName);
        if (!t)
        {
            std::cout << "No wagons to assemble for " 
                      << destinationToString(dest) << "\n";
            return;
        }

        int splitCount = 1;
        Train* newTrain = nullptr;
        while ((newTrain = t->verifyCouplersAndSplit(splitCount)))
        {
            ++splitCount;
            track.addTrain(newTrain);

            std::cout << "Train " << newTrain->getName()
                      << " assembled after split with " << newTrain->getWagons() << " wagons.\n";
        }

        track.addTrain(t);
        std::cout << "Train " << t->getName()
                  << " assembled with " << t->getWagons() << " wagons.\n";
    }
    else if (cmd == "DISPATCH_TRAIN")
    {
        std::string destStr;
        ss >> destStr;
        Destination dest = parseDestination(destStr);
        dispatchFromTrack(dest);
    }
    else if (cmd == "AUTO_DISPATCH")
    {
        std::string mode;
        ss >> mode;
        if (mode == "ON")
        {
            TrainTrack::autoDispatch = true;
            std::cout << "Auto dispatch enabled\n";
        }
        else
        {
            TrainTrack::autoDispatch = false;
            std::cout << "Auto dispatch disabled\n";
        }
    }
    else if (cmd == "PRINT_YARD")
    {
        printStatus();
    }
    else if (cmd == "PRINT_TRACK")
    {
        std::string destStr; ss >> destStr;
        Destination dest = parseDestination(destStr);
        getDepartureYard(dest).printTrack();
    }
    else if (cmd == "REMOVE_WAGON")
    {
        int id; ss >> id;
        bool removed = false;
        for (int i = 0; i < NUM_DESTINATIONS_INT && !removed; ++i)
        {
            for (int j = 0; j < NUM_CARGOTYPES_INT && !removed; ++j)
            {
                WagonList& wl = classificationYard.getBlockTrain(i, j);
                Wagon* w = wl.detachById(id);
                if (w)
                {
                    std::cout << "Wagon " << id << " removed.\n";
                    delete w;
                    removed = true;
                }
            }
        }
        if (!removed)
            std::cout << "Wagon " << id << " not found in yard.\n";
    }
    else if (cmd == "CLEAR")
    {
        classificationYard.clear();
        for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
        {
            while (!departureYard[i].isEmpty())
            {
                Train* t = departureYard[i].departTrain();
                if (t)
                {
                    std::cout << "Train " << t->getName()
                              << " departed from Track " 
                              << destinationToString(static_cast<Destination>(i)) << ".\n";
                    
                    delete t;
                }
            }
            departureYard[i] = TrainTrack(static_cast<Destination>(i));
        }
        std::cout << "System cleared.\n";
    }
    else
    {
        std::cout << "Error: Unknown command '" << cmd << "'\n";
    }
}

void RailMarshal::dispatchFromTrack(Destination dest)
{
    TrainTrack& tr = getDepartureYard(dest);

    if (tr.isEmpty())
    {
        std::cout << "Error: No trains to dispatch from track "
                  << destinationToString(dest) << ".\n";
        return;
    }

    Train* t = tr.departTrain();
    if (t)
    {
        std::cout << "Train " << t->getName()
                  << " departed from Track " << destinationToString(dest) << ".\n";
        std::cout << "Dispatching " << t->getName()
                  << " (" << t->getTotalWeight() << " tons).\n";
        delete t;
    }
}

void RailMarshal::printDepartureYard() const
{
    for (int i = 0; i < NUM_DESTINATIONS_INT; ++i)
    {
        std::cout << "Track " << i << " ("
                  << destinationToString(static_cast<Destination>(i)) << "):\n";
        departureYard[i].printTrack();
    }
}

void RailMarshal::printStatus() const
{
    std::cout << "--- classification Yard ---\n";
    classificationYard.print();
}