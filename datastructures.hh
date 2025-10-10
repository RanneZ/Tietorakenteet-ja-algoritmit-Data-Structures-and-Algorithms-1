// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <utility>
#include <limits>
#include <source_location>

#include <unordered_map>
#include <memory_resource>
#include <iostream>
#include <optional>
#include <algorithm>
#include <queue>

// Type for beacon IDs
using BeaconID = std::string;
using Name = std::string;

// Return value for cases where required beacon was not found
BeaconID const NO_BEACON= "--NO_BEACON--";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "-- NO_NAME --";

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for color (RGB)
struct Color
{
    int r = NO_VALUE;
    int g = NO_VALUE;
    int b = NO_VALUE;
};

// Equality and non-equality comparisons for Colors
inline bool operator==(Color c1, Color c2) { return c1.r == c2.r && c1.g == c2.g && c1.b == c2.b; }
inline bool operator!=(Color c1, Color c2) { return !(c1==c2); }

// Return value for cases where color was not found
Color const NO_COLOR = {NO_VALUE, NO_VALUE, NO_VALUE};

// Type for light transmission cost (used only in the second assignment)
using Cost = int;

// Return value for cases where cost is unknown
Cost const NO_COST = NO_VALUE;

// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

enum statusColor{
    WHITE,
    GRAY,
    BLACK
};

// This is the class you are supposed to implement

class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // A operations

    // Estimate of performance: average O(1)
    // Short rationale for estimate: add new element is O(1) for both maps and same to the min and max brightness
    bool add_beacon(BeaconID id, Name const& name, Coord xy, Color color);

    // Estimate of performance: O(1)
    // Short rationale for estimate: .size() is constant
    int beacon_count();

    // Estimate of performance: O(n)
    // Short rationale for estimate: .clear() complexity O(n) rest of the operations are O(1)
    void clear_beacons();

    // Estimate of performance: O(n)
    // Short rationale for estimate: loops the beaconMap once
    std::vector<BeaconID> all_beacons();

    // Estimate of performance: average O(1)
    // Short rationale for estimate: value check is constant from map
    Name get_name(BeaconID id);

    // Estimate of performance: average O(1)
    // Short rationale for estimate: value check is constant from map
    Coord get_coordinates(BeaconID id);

    // Estimate of performance: average O(1)
    // Short rationale for estimate: value check is constant from map
    Color get_color(BeaconID id);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: uses the sort that is n log n
    std::vector<BeaconID> beacons_alphabetically();

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: uses the sort that is n log n
    std::vector<BeaconID> beacons_brightness_increasing();

    // Estimate of performance: O(1)
    // Short rationale for estimate: value check is constant
    BeaconID min_brightness();

    // Estimate of performance: O(1)
    // Short rationale for estimate: value check is constant
    BeaconID max_brightness();

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: sorting makes it in O(n log n) while the for loop for beaconMap is O(n)
    std::vector<BeaconID> find_beacons(Name const& name);

    // Estimate of performance: average O(1)
    // Short rationale for estimate: change value in Name is constant so is the finding the element with id
    bool change_beacon_name(BeaconID id, Name const& newname);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: average O(lightbeam chain) in absolute worst case O(n^2) if all the light beams are linket each other
    // Short rationale for estimate: orginaly the the function is O(1) but i did sacrifice this by adding the light total color calculation here
    bool add_lightbeam(BeaconID sourceid, BeaconID targetid);

    // Estimate of performance: O(n)
    // Short rationale for estimate: if all the lightbeams point this one beacon. in average run much faster
    std::vector<BeaconID> get_lightsources(BeaconID id);

    // Estimate of performance: O(n)
    // Short rationale for estimate: if all the lightbeams make one route that go through all the beacons
    std::vector<BeaconID> path_outbeam(BeaconID id);

    // B operations

    // Estimate of performance: average? but worst case is O(n)
    // Short rationale for estimate: if all the beacons froms one big chain then we will go through all the beacons O(n)
    std::vector<BeaconID> path_inbeam_longest(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: simple operation to check value. total color is already calculated in add_lightbeam
    Color total_color(BeaconID id);

    // Estimate of performance: O(1)
    // Short rationale for estimate: finding the xoints and adding the connection between them is constant
    bool add_fibre(Coord xpoint1, Coord xpoint2, Cost cost);

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: using sort() will make it n log n
    std::vector<Coord> all_xpoints();

    // Estimate of performance: O(n log n)
    // Short rationale for estimate: using sort() will make it n log n
    std::vector<std::pair<Coord, Cost>> get_fibres_from(Coord xpoint);

    // Estimate of performance: O(n log n)
    // Short rationale for estimate:
    std::vector<std::pair<Coord, Coord>> all_fibres();

    // Estimate of performance: O(1)
    // Short rationale for estimate: relatively simple operation
    bool remove_fibre(Coord xpoint1, Coord xpoint2);

    // Estimate of performance: O(n)
    // Short rationale for estimate:
    void clear_fibres();

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: average O(n) worst ~O(n^2)
    // Short rationale for estimate: use recurvive call to move through graph to find the
    std::vector<std::pair<Coord, Cost>> route_any(Coord fromxpoint, Coord toxpoint);

    // C operations

    // Estimate of performance: O(n)?
    // Short rationale for estimate: honestly i am not sure last 3 functions are way to complate for me to analyze them
    // reseting all the xpoint is O(n) same as visitind all once, in BFS visit every xpoint once O(n) and trace back worst case visit all of them O(n)
    std::vector<std::pair<Coord, Cost>> route_least_xpoints(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance: O(n log n)?
    // Short rationale for estimate: similar than just before but uses priority queue that is maybe O(n log n)
    // in cpprefrence priority_queue push, Logarithmic number of comparisons plus the complexity of Container::push_back
    std::vector<std::pair<Coord, Cost>> route_fastest(Coord fromxpoint, Coord toxpoint);

    // Estimate of performance: O(n)???
    // Short rationale for estimate: reseting all the xpoint is O(n) same as visitind all once, in DFS worst case visits every xpoint once O(n)
    // and trace back worst case visit all of them O(n)
    std::vector<Coord> route_fibre_cycle(Coord startxpoint);

private:
    // Explain below your rationale for choosing the data structures you use in this class.

    // Add stuff needed for your class implementation below

    // Beacon struct was chosen to store beacon data
    struct Beacon
    {
        Name name;
        Coord coord;
        Color color;
        Color combineColor;
        Cost cost;
        double brightness;
        std::vector<BeaconID> beamSources;
        BeaconID beamTarget;
    };

    // unordered_map was chosen becose it has fast find and add, also do not break pointers if add new elements (iterator will break)
    std::pmr::unordered_map<BeaconID, Beacon> beaconMap;
    // unordered_map cannot be sorted so thats why use vector for those times
    std::vector<std::pair<const BeaconID, Beacon>*> beaconMapPointers;



    // BrightnessId struct to store id and brightness data
    struct BrightnessId
    {
        BeaconID id;
        double brightness = -1;
    };

    // dimmest and brightest are stored separately for quick access
    BrightnessId dimmest;
    BrightnessId brightest;



    double calculated_brightness(Color);

    std::vector<BeaconID> find_all_beam_targets(std::vector<BeaconID> allTargetIds, BeaconID current);

    void find_longest_beam_path(std::vector<BeaconID>& longestPath, std::vector<BeaconID> currentPath, BeaconID current);

    void combine_Colors(BeaconID current);


    // fiber struct to store fiber data
    struct fiber{
        Cost cost;
        Coord targetCoord;
    };

    // xpoint struct store xpoint data
    struct Xpoint{
        Coord coord;
        statusColor status = WHITE;
        std::unordered_map<Xpoint*, fiber> fibres;

        int distance = -1;
        int costFrom = -1;
        Xpoint* xpointFrom;
    };

    // unordered_map was chosen becose it has fast find and add, also do not break pointers if add new elements (iterator will break)
    std::unordered_map<Coord, Xpoint, CoordHash> xpoints;




    Xpoint* get_Xpoint_pointer(Coord coord);

    bool dfs(std::vector<std::pair<Coord, Cost>>& path, Cost cost, std::vector<std::pair<Coord, Cost>>& result, Coord currentxpoint, Coord& target);

    void trace_path( std::vector<std::pair<Coord, Cost>>& resultVector, Xpoint* xpoint);

    bool find_loop(std::vector<Coord>& loopVector, Xpoint* currentXpoint, Xpoint* &splitXpoint, bool first);
};

#endif // DATASTRUCTURES_HH
