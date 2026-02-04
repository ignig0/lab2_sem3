#pragma once
#include "decision_node.hpp"
#include "sequences/array_sequence.hpp"
#include "new/sorted_sequence.hpp"
class hotel_solver {
private:
    sorted_sequence<Room> available_rooms;
    array_sequence<Person> all_people;
    int max_solutions;
    int solutions_found;
    int search_strategy;

    bool can_place_together(const Person& p1, const Person& p2) const {
        if (p1.true_for_male != p2.true_for_male) {
            return (p1.spouse_id.has_value() && p1.spouse_id.value() == p2.id) ||
                   (p2.spouse_id.has_value() && p2.spouse_id.value() == p1.id);
        }
        
        for (const auto& enemy_id : p1.enemy_ids) {
            if (enemy_id == p2.id) return false;
        }
        for (const auto& enemy_id : p2.enemy_ids) {
            if (enemy_id == p1.id) return false;
        }
        return true;
    }
    
    bool can_place_in_room(const Person& person, const Room& room, 
                       const hash_table<Room, i_set<Person>>& placement) const {
        if (!placement.contains_key(room)) {
            return true; 
        }
        
        i_set<Person> occupants = placement.get(room);
        if (occupants.size() >= static_cast<size_t>(room.capacity)) {
            return false; 
        }
        
       
        for (size_t i = 0; i < occupants.size(); ++i) {
            if (!can_place_together(person, occupants[i])) {
                return false;
            }
        }
        return true;
    }
    
    Person select_next_person(const i_set<Person>& unplaced) const {
        if (search_strategy == 2) {
            return unplaced[0];
        }
        
        for (size_t i = 0; i < unplaced.size(); ++i) {
            if (unplaced[i].spouse_id.has_value()) {
                for (size_t j = 0; j < unplaced.size(); ++j) {
                    if (unplaced[j].id == unplaced[i].spouse_id.value()) {
                        return unplaced[i];
                    }
                }
            }
        }
        
       
        for (size_t i = 0; i < unplaced.size(); ++i) {
            if (unplaced[i].friend_ids.get_length() > 0) {
                return unplaced[i];
            }
        }
        
        
        return unplaced[0];
    }
    
    void generate_solutions(decision_node  node, 
                      array_sequence<hash_table<Room, i_set<Person>>>& solutions) {
        if (solutions_found >= max_solutions) return;
        
        if (node.unplaced_people.empty()) {
            solutions.append(node.current_placement);
            solutions_found++;
            return;
        }
        
        Person next_person = select_next_person(node.unplaced_people);
        
       
        Person* spouse = nullptr;
        if (next_person.spouse_id.has_value()) {
            for (size_t i = 0; i < node.unplaced_people.size(); ++i) {
                if (node.unplaced_people[i].id == next_person.spouse_id.value()) {
                    spouse = &node.unplaced_people[i];
                    break;
                }
            }
        }
        
        for (const auto& room : available_rooms) {
            if (can_place_in_room(next_person, room, node.current_placement)) {
                if (spouse != nullptr) {
                    i_set<Person> temp_occupants;
                    if (node.current_placement.contains_key(room)) {
                        temp_occupants = node.current_placement.get(room);
                    }
                    
                    if (temp_occupants.size() + 2 > static_cast<size_t>(room.capacity)) {
                        continue;
                    }
                }
                
                decision_node  new_node = node;
                
                i_set<Person> occupants;
                if (new_node.current_placement.contains_key(room)) {
                    occupants = new_node.current_placement.get(room);
                }
                
                bool is_new_room = occupants.empty();

                occupants.add(next_person);
                new_node.unplaced_people.remove(next_person);
                
                if (spouse != nullptr) {
                    occupants.add(*spouse);
                    new_node.unplaced_people.remove(*spouse);
                }
            
                new_node.current_placement.add(room, occupants);
            
                if (is_new_room) {
                    new_node.total_cost += room.cost;
                }
                
                generate_solutions(new_node, solutions);
            }
        }
    }

    

public:
    hotel_solver(const array_sequence<Room>& rooms, 
            const array_sequence<Person>& people, 
            int max_sol,
            int strategy = 1)
    : all_people(people), max_solutions(max_sol), solutions_found(0), search_strategy(strategy) {
        available_rooms = sorted_sequence<Room>([](const Room& a, const Room& b) {
            return a.cost < b.cost;
        });
        
        for (size_t i = 0; i < rooms.get_length(); ++i) {
            available_rooms.add(rooms[i]);
        }
    }
    
    array_sequence<hash_table<Room, i_set<Person>>> solve() {
        array_sequence<hash_table<Room, i_set<Person>>> solutions;
        solutions_found = 0;
        
        hash_table<Room, i_set<Person>> empty_placement([](const Room& r) { return r.id; });
        i_set<Person> all_unplaced;
        for (const auto& person : all_people) {
            all_unplaced.add(person);
        }
        
        decision_node  root(empty_placement, all_unplaced, 0);
        generate_solutions(root, solutions);
        
        return solutions;
    }
};
