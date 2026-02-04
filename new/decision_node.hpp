#pragma once
#include "person.hpp"
#include "room.hpp"
#include "new/i_dictionary.hpp"
#include "new/i_set.hpp"

struct decision_node  {
    hash_table<Room, i_set<Person>> current_placement;
    i_set<Person> unplaced_people;
    int total_cost;
    
    decision_node () : total_cost(0) {}
    
    decision_node (const hash_table<Room, i_set<Person>>& placement, 
                 const i_set<Person>& unplaced, int cost)
        : current_placement(placement), unplaced_people(unplaced), total_cost(cost) {}
};
