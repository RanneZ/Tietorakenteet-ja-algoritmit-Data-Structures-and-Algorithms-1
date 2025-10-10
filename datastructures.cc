// Datastructures.cc
// TESTIPALAUTUS
#include "datastructures.hh"

#include <random>

std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}

// Modify the code below to implement the functionality of the class.
// Also remove comments from the parameter names when you implement
// an operation (Commenting out parameter name prevents compiler from
// warning about unused parameters on operations you haven't yet implemented.)

Datastructures::Datastructures()
{
    // Write any initialization you need here

}

Datastructures::~Datastructures()
{
    // Write any cleanup you need here

}

bool Datastructures::add_beacon(BeaconID id, const Name& name, Coord xy, Color color)
{
    // check if id exist
    if(beaconMap.find(id) != beaconMap.end()) {
        return false;
    }

    Beacon newBeacon;
    newBeacon.name = name;
    newBeacon.coord = xy;
    newBeacon.color = color;
    newBeacon.brightness = calculated_brightness(color);
    newBeacon.combineColor = color;

    // if new beacon is dimmest so far store it
    if(dimmest.brightness > newBeacon.brightness || dimmest.brightness == -1) {
        dimmest.id = id;
        dimmest.brightness = newBeacon.brightness;
    }

    // if new beacon is brightest so far store it
    if(brightest.brightness < newBeacon.brightness) {
        brightest.id = id;
        brightest.brightness = newBeacon.brightness;
    }

    // add beacon
    beaconMap[id] = newBeacon;
    beaconMapPointers.push_back(&*beaconMap.find(id));
    return true;
}

// function for add_beacon to calculate brightness for color
double Datastructures::calculated_brightness(Color color)
{
    double result = (3*color.r) + (6*color.g) + color.b;
    return result;
}

int Datastructures::beacon_count()
{
    return static_cast<int>(beaconMap.size());
}

void Datastructures::clear_beacons()
{
    beaconMap.clear();

    dimmest.brightness = -1;
    brightest.brightness = -1;
}

std::vector<BeaconID> Datastructures::all_beacons()
{
    std::vector<BeaconID> resultVector;

    for (auto& beaconPair : beaconMap){
        resultVector.push_back(beaconPair.first);
    }
    return resultVector;
}

Name Datastructures::get_name(BeaconID id)
{
    if(beaconMap.find(id) != beaconMap.end()){
        return beaconMap.at(id).name;
    }
    return NO_NAME;
}

Coord Datastructures::get_coordinates(BeaconID id)
{
    if(beaconMap.find(id) != beaconMap.end()){
        return beaconMap.at(id).coord;
    }
    return NO_COORD;
}

Color Datastructures::get_color(BeaconID id)
{
    if(beaconMap.find(id) != beaconMap.end()){
        return beaconMap.at(id).color;
    }
    return NO_COLOR;
}


std::vector<BeaconID> Datastructures::beacons_alphabetically()
{
    std::vector<BeaconID> resultVector;
    if(beaconMap.empty()) return resultVector;

    std::sort(beaconMapPointers.begin(), beaconMapPointers.end(), [](auto* a, auto* b){
        return a->second.name < b->second.name;
    });

    for (auto& pointer : beaconMapPointers){
        resultVector.push_back(pointer->first);
    }
    return resultVector;
}

std::vector<BeaconID> Datastructures::beacons_brightness_increasing()
{
    std::vector<BeaconID> resultVector;
    if(beaconMap.empty()) return resultVector;

    std::sort(beaconMapPointers.begin(), beaconMapPointers.end(), [](auto* a, auto* b){
        return a->second.brightness < b->second.brightness;
    });

    for (auto& pointer : beaconMapPointers){
        resultVector.push_back(pointer->first);
    }
    return resultVector;
}

BeaconID Datastructures::min_brightness()
{
    if(dimmest.brightness == -1){
        return NO_BEACON;
    }

    return dimmest.id;
}

BeaconID Datastructures::max_brightness()
{
    if(brightest.brightness == -1){
        return NO_BEACON;
    }

    return brightest.id;
}

std::vector<BeaconID> Datastructures::find_beacons(Name const& name)
{
    std::vector<BeaconID> resultVector;

    // find all the beacons with specific name in beacon map
    std::vector<std::pair<const BeaconID, Beacon>*> sameNameBeacons;
    for (auto& beaconPair : beaconMap){
        if(beaconPair.second.name == name){
            sameNameBeacons.push_back(&beaconPair);
        }
    }

    std::sort(sameNameBeacons.begin(), sameNameBeacons.end(), [](auto a, auto b){
        return a->first < b->first;
    });

    // store id only for return
    for (auto& beaconPair : sameNameBeacons){
        resultVector.push_back(beaconPair->first);
    }

    return resultVector;
}

bool Datastructures::change_beacon_name(BeaconID id, const Name& newname)
{
    auto beacon = beaconMap.find(id);
    if(beacon == beaconMap.end()){
        return false;
    }

    beacon->second.name = newname;
    return true;
}

bool Datastructures::add_lightbeam(BeaconID sourceid, BeaconID targetid)
{
    auto source = beaconMap.find(sourceid);
    auto target = beaconMap.find(targetid);

    // check if source and target exist
    if(source == beaconMap.end() || target == beaconMap.end()){
        return false;
    }

    source->second.beamTarget = targetid;
    target->second.beamSources.push_back(sourceid);

    // calculate the combine color for all beacon connected by lightbeam to the target
    combine_Colors(targetid);
    return true;
}

// recursive function for the add_lightbeam to calculate combine light beam color
void Datastructures::combine_Colors(BeaconID current)
{
    auto beacon = beaconMap.find(current);
    Beacon& currentBeacon = beacon->second;
    Color totalColor = currentBeacon.color;

    // why is this not zero? fucking good question. next
    int count = 1;

    // for each light beam sourse add the sourse combine color to the total color
    for (const auto& sourceID : currentBeacon.beamSources){
        auto source = beaconMap.find(sourceID);
        Color sourceCombineColor = source->second.combineColor;
        totalColor.r += sourceCombineColor.r;
        totalColor.g += sourceCombineColor.g;
        totalColor.b += sourceCombineColor.b;
        count++;
    }

    // divade total color by amount of sources
    if(count > 1){
        totalColor.r /= count;
        totalColor.g /= count;
        totalColor.b /= count;
    }

    currentBeacon.combineColor = totalColor;
    BeaconID targetID = currentBeacon.beamTarget;
    auto target = beaconMap.find(targetID);

    // if target exist call the function using target id
    if(target == beaconMap.end()){
        return;
    }
    combine_Colors(targetID);
}

std::vector<BeaconID> Datastructures::get_lightsources(BeaconID id)
{
    std::vector<BeaconID> resultVector;

    // return NO_BEACON if no beacon with this id
    auto beacon = beaconMap.find(id);
    if(beacon == beaconMap.end()){
        resultVector.push_back(NO_BEACON);
        return resultVector;
    }

    // return empty vector if beacon don't have beam sources
    if (beacon->second.beamSources.empty()){
        return resultVector;
    }

    // return vector with all the sources from this beacon
    resultVector = beacon->second.beamSources;
    std::sort(resultVector.begin(), resultVector.end());
    return resultVector;
}

std::vector<BeaconID> Datastructures::path_outbeam(BeaconID id)
{
    std::vector<BeaconID> resultVector;

    // if no beacon with id return vector with NO_BEACON
    auto beacon = beaconMap.find(id);
    if(beacon == beaconMap.end()){
        resultVector.push_back(NO_BEACON);
        return resultVector;
    }

    // add id and all the
    resultVector.push_back(id);
    if(beacon->second.beamTarget != ""){
        resultVector = find_all_beam_targets(resultVector, beacon->second.beamTarget);
    }
    return resultVector;

}

// recursive function for the path_outbeam
std::vector<BeaconID> Datastructures::find_all_beam_targets(std::vector<BeaconID> allTargetIds, BeaconID current)
{
    // return vector if no beacon with id
    auto beacon = beaconMap.find(current);
    if(beacon == beaconMap.end()){
        return allTargetIds;
    }

    allTargetIds.push_back(current);

    // if the current beacon has target then call this function again with target id
    if(beacon->second.beamTarget != ""){
        allTargetIds = find_all_beam_targets(allTargetIds, beacon->second.beamTarget);
    }
    return allTargetIds;
}

std::vector<BeaconID> Datastructures::path_inbeam_longest(BeaconID id)
{
    std::vector<BeaconID> resultVector;
    std::vector<BeaconID> currentPath;

    // if no beacon with id return vector with NO_BEACON
    auto beacon = beaconMap.find(id);
    if(beacon == beaconMap.end()){
        resultVector.push_back(NO_BEACON);
        return resultVector;
    }

    // find lonest light beam path from this beacon
    find_longest_beam_path(resultVector, currentPath, id);

    if(resultVector.size() > 1){
        std::reverse(resultVector.begin(), resultVector.end());
    }
    return resultVector;
}

// recursive function for the path_inbeam_longest
void Datastructures::find_longest_beam_path(std::vector<BeaconID>& longestPath, std::vector<BeaconID> currentPath, BeaconID current)
{
    // return if no beacon with id
    auto beacon = beaconMap.find(current);
    if(beacon == beaconMap.end()){
        return;
    }

    currentPath.push_back(beacon->first);

    // if beacon has no lightbeam sources check if the path longer than previusly longest
    // if longer store it
    // if beacon has lightbeam source call this function with the id of the sources
    if(beacon->second.beamSources.empty()){
        if(longestPath.size() < currentPath.size()){
            longestPath = currentPath;
        }
    } else {
        for (const auto& nextBeacon : beacon->second.beamSources){
            find_longest_beam_path(longestPath, currentPath, nextBeacon);
        }
    }
}

Color Datastructures::total_color(BeaconID id)
{
    auto beacon = beaconMap.find(id);
    if(beacon == beaconMap.end()){
        return NO_COLOR;
    }
    return beacon->second.combineColor;
}

bool Datastructures::add_fibre(Coord xpoint1, Coord xpoint2, Cost cost)
{
    // get_Xpoint_pointer check if coordinates exist if no it create xpoint
    // in both cases return pointer
    Xpoint* ptrXP1 = get_Xpoint_pointer(xpoint1);
    Xpoint* ptrXP2 = get_Xpoint_pointer(xpoint2);

    if (ptrXP1 == ptrXP2){
        return false;
    }
    if(ptrXP1->fibres.find(ptrXP2) != ptrXP1->fibres.end()){
        return false;
    }

    // make fiber connection
    ptrXP1->fibres[ptrXP2] = {cost, xpoint2};
    ptrXP2->fibres[ptrXP1] = {cost, xpoint1};
    return true;
}

// function to the add_fibre
Datastructures::Xpoint *Datastructures::get_Xpoint_pointer(Coord coord)
{
    auto& xpoint = xpoints[coord];
    xpoint.coord = coord;
    return &xpoint;
}

std::vector<Coord> Datastructures::all_xpoints()
{
    std::vector<Coord> resultVector;

    for (auto& xpoint : xpoints){
        resultVector.push_back(xpoint.first);
    }

    std::sort(resultVector.begin(), resultVector.end());
    return resultVector;
}

std::vector<std::pair<Coord, Cost> > Datastructures::get_fibres_from(Coord xpoint)
{
    // return empty vector if no Xpoint with coordinates
    std::vector<std::pair<Coord, Cost>> resultVector;
    auto pointI = xpoints.find(xpoint);
    if(pointI == xpoints.end()){
        return resultVector;
    }
    // return empty vector if Xpoint don't have fibers
    Xpoint* pointP = &pointI->second;
    if(pointP->fibres.empty()){
        return resultVector;
    }

    // get allthe fibers and sort them. then return vector
    for (auto& target : pointP->fibres){
        resultVector.push_back(std::make_pair(target.second.targetCoord, target.second.cost));
    }

    std::sort(resultVector.begin(), resultVector.end());
    return resultVector;
}

std::vector<std::pair<Coord, Coord> > Datastructures::all_fibres()
{
    std::vector<std::pair<Coord, Coord>> resultVector;

    // reset all xpoints status
    for(auto& xpoint : xpoints){
        xpoint.second.status = WHITE;
    }

    // add all the fibers from all the xpoints
    for (auto& xpoint : xpoints){
        for (const auto& fiber : xpoint.second.fibres){
            if(fiber.first->status == WHITE){

                Coord currentCoord = xpoint.first;
                Coord targetCoord = fiber.second.targetCoord;

                if(currentCoord < targetCoord){
                    resultVector.push_back({currentCoord, targetCoord});
                } else {
                    resultVector.push_back({targetCoord, currentCoord});
                }
            }
        }
        xpoint.second.status = BLACK;
    }

    // sort the all the fibers based on vectors pair coordinates
    std::sort(resultVector.begin(), resultVector.end(),
        [](const auto& a, const auto& b){
        if(a.first == b.first){
            return a.second < b.second;
        }
        return a.first < b.first;
    });

    return resultVector;
}

bool Datastructures::remove_fibre(Coord xpoint1, Coord xpoint2)
{
    // return false if any xpoint dosen't exist
    auto pointI1 = xpoints.find(xpoint1);
    auto pointI2 = xpoints.find(xpoint2);
    if(pointI1 == xpoints.end() || pointI2 == xpoints.end()){
        return false;
    }

    // return false if fiber between the xpoints dosen't exist
    Xpoint* ptrXP1 = &pointI1->second;
    Xpoint* ptrXP2 = &pointI2->second;
    if(ptrXP1->fibres.find(ptrXP2) == ptrXP1->fibres.end()){
        return false;
    }

    // remove the fiber and return true
    ptrXP1->fibres.erase(ptrXP2);
    ptrXP2->fibres.erase(ptrXP1);
    return true;
}

void Datastructures::clear_fibres()
{
    for (auto& xpoint : xpoints){
        xpoint.second.fibres.clear();
    }
}

std::vector<std::pair<Coord, Cost> > Datastructures::route_any(Coord fromxpoint, Coord toxpoint)
{
    std::vector<std::pair<Coord, Cost>> resultVector;

    // check if start xpoint exists
    auto xpointI = xpoints.find(fromxpoint);
    if(xpointI == xpoints.end()){
        return resultVector;
    }
    // check if end xpoint exists
    auto targetXpointI = xpoints.find(toxpoint);
    if(targetXpointI == xpoints.end()){
        return resultVector;
    }

    std::vector<std::pair<Coord, Cost>> path;
    path.push_back({fromxpoint, 0});

    if(fromxpoint == toxpoint){
        return path;
    }

    // reset all xpoints status
    for(auto& xpoint : xpoints){
        xpoint.second.status = WHITE;
    }

    Xpoint* xpointP = &xpointI->second;
    xpointP->status = BLACK;

    // for all the start xpoints fibers make dfs to find target xpoint
    for(auto fiber : xpointP->fibres){
        auto childpointI = xpoints.find(fiber.second.targetCoord);
        if(childpointI != xpoints.end()){
            if(dfs(path, fiber.second.cost, resultVector, childpointI->first, toxpoint)) break;
        }
    }

    return resultVector;
}

// recursive dfs function for route_any
bool Datastructures::dfs(std::vector<std::pair<Coord, Cost> >& path, Cost cost, std::vector<std::pair<Coord, Cost> > &result, Coord currentxpoint, Coord &target)
{
    auto pointI = xpoints.find(currentxpoint);
    Xpoint* pointP = &pointI->second;

    // add current coordinates and current cost
    // if current coordinates are target coordinates store path and return true
    const Coord& currentCoord = pointI->first;
    path.push_back({currentCoord, cost});
    if(currentCoord == target){
        result = path;
        return true;
    }

    // change status of current xpoint as visited
    pointP->status = BLACK;

    // for each fiber target check if exist and if it is not viseted
    // then call this dfs function recursivily to that target
    for(auto fiber : pointP->fibres){
        auto childpointI = xpoints.find(fiber.second.targetCoord);
        if(childpointI == xpoints.end()){
            continue;
        }
        Xpoint* childP = &childpointI->second;

        if(childP->status == BLACK){
            continue;
        }

        if(dfs(path, fiber.second.cost + cost, result, childpointI->first, target)) return true;
    }

    path.pop_back();
    return false;
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_least_xpoints(Coord fromxpoint, Coord toxpoint)
{
    std::vector<std::pair<Coord, Cost>> resultVector;

    // check if start xpoint exists
    auto xpointI = xpoints.find(fromxpoint);
    if(xpointI == xpoints.end()){
        return resultVector;
    }
    // check if end xpoint exists
    auto targetXpointI = xpoints.find(toxpoint);
    if(targetXpointI == xpoints.end()){
        return resultVector;
    }

    std::vector<std::pair<Coord, Cost>> path;
    path.push_back({fromxpoint, 0});

    if(fromxpoint == toxpoint){
        return path;
    }

    // reset xpoints
    for(auto& xpoint : xpoints){
        xpoint.second.status = WHITE;
        xpoint.second.distance = -1;
        xpoint.second.costFrom = -1;
        xpoint.second.xpointFrom = nullptr;
    }

    // BFS start here
    Xpoint* target = &targetXpointI->second;

    Xpoint* targetPointer = nullptr;
    Xpoint* currentPointer = &xpointI->second;
    std::queue<Xpoint*> queue;

    currentPointer->status = GRAY;
    currentPointer->distance = 0;
    currentPointer->costFrom = 0;
    queue.push(currentPointer);


    while (!queue.empty()){
        currentPointer = queue.front();
        queue.pop();

        for(auto fiber : currentPointer->fibres){
            Xpoint* visitedXpoint = fiber.first;
            if(visitedXpoint->status == WHITE){
                visitedXpoint->status = GRAY;
                visitedXpoint->distance = currentPointer->distance +1;
                visitedXpoint->costFrom = currentPointer->costFrom + fiber.second.cost;
                visitedXpoint->xpointFrom = currentPointer;
                if (visitedXpoint == target) {
                    targetPointer = visitedXpoint;
                    break;
                }
                queue.push(visitedXpoint);
            }
        }
        if(targetPointer != nullptr) break;
        currentPointer->status = BLACK;
    }

    // if target has been found. trace the path and store it in vector
    if(targetPointer != nullptr){
        trace_path(resultVector, targetPointer);
    }
    return resultVector;
}

std::vector<std::pair<Coord, Cost>> Datastructures::route_fastest(Coord fromxpoint, Coord toxpoint)
{
    std::vector<std::pair<Coord, Cost>> resultVector;

    // check if start xpoint exists
    auto xpointI = xpoints.find(fromxpoint);
    if(xpointI == xpoints.end()){
        return resultVector;
    }
    // check if end xpoint exists
    auto targetXpointI = xpoints.find(toxpoint);
    if(targetXpointI == xpoints.end()){
        return resultVector;
    }

    std::vector<std::pair<Coord, Cost>> path;
    path.push_back({fromxpoint, 0});

    if(fromxpoint == toxpoint){
        return path;
    }

    // reset xpoints
    for(auto& xpoint : xpoints){
        xpoint.second.status = WHITE;
        xpoint.second.costFrom = -1;
        xpoint.second.xpointFrom = nullptr;
    }

    // Dijkstran start here
    Xpoint* target = &targetXpointI->second;
    Xpoint* targetPointer = nullptr;
    Xpoint* currentPointer = &xpointI->second;

    using QueueElem = std::pair<Cost, Xpoint*>;
    std::priority_queue<QueueElem, std::vector<QueueElem>, std::greater<QueueElem>> priorityQueue;

    currentPointer->status = GRAY;
    currentPointer->costFrom = 0;
    priorityQueue.push({0, currentPointer});


    while (!priorityQueue.empty()){
        auto [cost, currentPointer] = priorityQueue.top();
        priorityQueue.pop();

        if(currentPointer == target){
            targetPointer = currentPointer;
            break;
        }
        if(currentPointer->status == BLACK) continue;

        for(auto fiber : currentPointer->fibres){
            Xpoint* visitedXpoint = fiber.first;
            // Relax
            if(visitedXpoint->costFrom == -1 || visitedXpoint->costFrom > cost + fiber.second.cost){
                visitedXpoint->costFrom = cost + fiber.second.cost;
                visitedXpoint->xpointFrom = currentPointer;
                priorityQueue.push({visitedXpoint->costFrom, visitedXpoint});
            }
        }
        currentPointer->status = BLACK;
    }

    // if target has been found. trace the path and store it in vector
    if(targetPointer != nullptr){
        trace_path(resultVector, targetPointer);
    }
    return resultVector;
}

// recursive function for route_least_xpoints and  route_fastest
void Datastructures::trace_path(std::vector<std::pair<Coord, Cost> > &resultVector, Xpoint *xpoint)
{
    if (xpoint == nullptr) {
        return;
    }
    std::cout << xpoint->coord.x << ", " << xpoint->coord.y << std::endl;
    if(xpoint->xpointFrom == nullptr){
        resultVector.push_back({xpoint->coord, xpoint->costFrom});
        return;
    } else {
        trace_path(resultVector, xpoint->xpointFrom);
    }
    resultVector.push_back({xpoint->coord, xpoint->costFrom});
    return;
}

std::vector<Coord> Datastructures::route_fibre_cycle(Coord startxpoint)
{
    // loop vector
    std::vector<Coord> resultVector;

    // check if start xpoint exists
    auto xpointI = xpoints.find(startxpoint);
    if(xpointI == xpoints.end()){
        return resultVector;
    }

    // reset xpoints
    for(auto& xpoint : xpoints){
        xpoint.second.status = WHITE;
        xpoint.second.distance = -1;
        xpoint.second.xpointFrom = nullptr;
    }

    Xpoint* xpoint = &xpointI->second;
    Xpoint* splitXpoint = nullptr;

    // recursivly find loop
    find_loop(resultVector, xpoint, splitXpoint, true);

    // check if second last coordinate is smaller than the second one if true reverse vectors order
    if(resultVector.size() > 3){
        if( resultVector[resultVector.size() - 2] < resultVector[1] ){
            std::reverse(resultVector.begin(), resultVector.end());
        }
    }

    return resultVector;
}

//
bool Datastructures::find_loop(std::vector<Coord> &loopVector, Xpoint *currentXpoint, Xpoint* &splitXpoint, bool first)
{
    currentXpoint->status = BLACK;

    // set distance to zero for the first xpoint
    // rest are previus distance plus one
    if(first){
        currentXpoint->distance = 0;
    } else {
        currentXpoint->distance = currentXpoint->xpointFrom->distance + 1;
    }

    for(auto fiber : currentXpoint->fibres){

        // if loop point is found exit the for loop
        if(splitXpoint != nullptr){
            break;
        }

        auto childpointI = xpoints.find(fiber.second.targetCoord);
        if(childpointI == xpoints.end())continue;

        Xpoint* childXpoint = &childpointI->second;
        // check that we don't go back same fiber that we have enter to this xpoint
        if(childXpoint == currentXpoint->xpointFrom)continue;

        // check if we have found xpoint thats status is black (we have found loop!)
        if(childXpoint->status == BLACK){
            splitXpoint = childXpoint;
            loopVector.push_back(childXpoint->coord);
            return true;
        }

        // if status is white then it is unvisited xpoint and we continnue search
        if(childXpoint->status == WHITE){
            childXpoint->xpointFrom = currentXpoint;

            // if find_loop returns true we have found loop from one of the connected xpoint
            if (find_loop(loopVector, childXpoint, splitXpoint, false)){

                loopVector.push_back(childXpoint->coord);

                // posibly first is unnecessarily here.
                // but add the loop point last time and no others afther that
                if( first || currentXpoint == splitXpoint){
                    loopVector.push_back(currentXpoint->coord);
                    return false;
                }
                return true;
            }
        }
    }
    return false;
}

/*
double Datastructures::calculated_brightness(Color color)
{
    double result = (3*color.r) + (6*color.g) + color.b;
    return result;
}
*/
/*
std::vector<BeaconID> Datastructures::find_all_beam_targets(std::vector<BeaconID> allTargetIds, BeaconID current)
{
    auto beacon = beaconMap.find(current);

    if(beacon == beaconMap.end()){
        return allTargetIds;
    }
    allTargetIds.push_back(current);
    if(beacon->second.beamTarget != ""){
        allTargetIds = find_all_beam_targets(allTargetIds, beacon->second.beamTarget);
    }
    return allTargetIds;
}
*/

// pitää parannella
/*
void Datastructures::find_longest_beam_path(std::vector<BeaconID>& longestPath, std::vector<BeaconID> currentPath, BeaconID current)
{
    auto beacon = beaconMap.find(current);

    if(beacon == beaconMap.end()){
        return;
    }

    currentPath.push_back(beacon->first);

    if(beacon->second.beamSources.empty()){
        if(longestPath.size() < currentPath.size()){
            longestPath = currentPath;
        }
    } else {
        for (const auto& nextBeacon : beacon->second.beamSources){
            find_longest_beam_path(longestPath, currentPath, nextBeacon);
        }
    }
}
*/
/*
void Datastructures::combine_Colors(BeaconID current)
{
    auto beacon = beaconMap.find(current);
    Beacon& currentBeacon = beacon->second;
    Color totalColor = currentBeacon.color;
    int count = 1;

    for (const auto& sourceID : currentBeacon.beamSources){
        auto source = beaconMap.find(sourceID);
        Color sourceCombineColor = source->second.combineColor;
        totalColor.r += sourceCombineColor.r;
        totalColor.g += sourceCombineColor.g;
        totalColor.b += sourceCombineColor.b;
        count++;
    }

    if(count > 1){
        totalColor.r /= count;
        totalColor.g /= count;
        totalColor.b /= count;
    }

    currentBeacon.combineColor = totalColor;
    BeaconID targetID = currentBeacon.beamTarget;
    auto target = beaconMap.find(targetID);

    if(target == beaconMap.end()){
        return;
    }
    combine_Colors(targetID);
}
*/
/*
Datastructures::Xpoint *Datastructures::get_Xpoint_pointer(Coord coord)
{
    auto& xpoint = xpoints[coord];
    xpoint.coord = coord;
    return &xpoint;
}
*/
/*
bool Datastructures::dfs(std::vector<std::pair<Coord, Cost> >& path, Cost cost, std::vector<std::pair<Coord, Cost> > &result, Coord currentxpoint, Coord &target)
{
    auto pointI = xpoints.find(currentxpoint);
    Xpoint* pointP = &pointI->second;

    path.push_back({pointI->first, cost});

    if(pointI->first == target){
        result = path;
        return true;
    }

    pointP->status = BLACK;
    for(auto fiber : pointP->fibres){
        auto childpointI = xpoints.find(fiber.second.targetCoord);
        if(childpointI == xpoints.end()){
            continue;
        }
        Xpoint* childP = &childpointI->second;

        if(childP->status == BLACK){
            continue;
        }

        if(dfs(path, fiber.second.cost + cost, result, childpointI->first, target)) return true;
    }

    path.pop_back();
    return false;
}
*/
/*
void Datastructures::trace_path(std::vector<std::pair<Coord, Cost> > &resultVector, Xpoint *xpoint)
{
    if (xpoint == nullptr) {
        std::cerr << "ERROR: xpoint is null!" << std::endl;
        return;
    }
    std::cout << xpoint->coord.x << ", " << xpoint->coord.y << std::endl;
    if(xpoint->xpointFrom == nullptr){
        resultVector.push_back({xpoint->coord, xpoint->costFrom});
        return;
    } else {
        trace_path(resultVector, xpoint->xpointFrom);
    }
    resultVector.push_back({xpoint->coord, xpoint->costFrom});
    return;
}
*/
/*
bool Datastructures::find_loop(std::vector<Coord> &loopVector, Xpoint *currentXpoint, Xpoint* &splitXpoint, bool first)
{
    currentXpoint->status = BLACK;

    if(first){
        currentXpoint->distance = 0;
    } else {
        currentXpoint->distance = currentXpoint->xpointFrom->distance + 1;
    }

    for(auto fiber : currentXpoint->fibres){
        auto childpointI = xpoints.find(fiber.second.targetCoord);
        if(childpointI == xpoints.end())continue;

        Xpoint* childXpoint = &childpointI->second;
        if(childXpoint == currentXpoint->xpointFrom)continue;

        if(childXpoint->status == BLACK){
            splitXpoint = childXpoint;
            loopVector.push_back(childXpoint->coord);
            return true;
        }

        if(childXpoint->status == WHITE){
            childXpoint->xpointFrom = currentXpoint;
            if (find_loop(loopVector, childXpoint, splitXpoint, false)){

                loopVector.push_back(childXpoint->coord);

                if( first || currentXpoint == splitXpoint){
                    loopVector.push_back(currentXpoint->coord);
                    return false;
                }
                return true;
            }
        }
    }
    return false;
}
*/











