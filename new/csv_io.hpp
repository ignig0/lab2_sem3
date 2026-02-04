#pragma once
#include "person.hpp"
#include "room.hpp"
#include "../sequences/array_sequence.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <ctime>

// Чтение комнаты: id,capacity,cost
static inline bool read_room_csv(std::istream& in, Room& r) {
    std::string line;
    if (!std::getline(in, line)) return false;
    if (line.empty()) return false;
    
    std::istringstream ss(line);
    std::string tok;
    int vals[3]; 
    int i = 0;
    
    while (std::getline(ss, tok, ',')) {
        if (tok.empty()) tok = "0";
        vals[i++] = std::stoi(tok);
        if (i == 3) break;
    }
    
    if (i < 3) throw std::runtime_error("Bad Room CSV (need 3 ints): " + line);
    
    r.id = vals[0];
    r.capacity = vals[1];
    r.cost = vals[2];
    return true;
}


static inline bool read_person_csv(std::istream& in, Person& p) {//CSV: id,gender,spouse_id,friends,enemies
    std::string line;
    if (!std::getline(in, line)) return false;
    if (line.empty()) return false;
    
    std::istringstream ss(line);
    std::string tok;
    

    std::getline(ss, tok, ',');
    p.id = std::stoi(tok);

    std::getline(ss, tok, ',');
    p.true_for_male = (std::stoi(tok) == 1);

    std::getline(ss, tok, ',');
    int spouse = std::stoi(tok);
    if (spouse >= 0) {
        p.spouse_id = spouse;
    }
    
    std::getline(ss, tok, ',');
    if (!tok.empty() && tok != "-1") {
        std::istringstream friends(tok);
        std::string fid;
        while (std::getline(friends, fid, ';')) {
            p.friend_ids.append(std::stoi(fid));
        }
    }

    std::getline(ss, tok, ',');
    if (!tok.empty() && tok != "-1") {
        std::istringstream enemies(tok);
        std::string eid;
        while (std::getline(enemies, eid, ';')) {
            p.enemy_ids.append(std::stoi(eid));
        }
    }
    
    return true;
}

static inline array_sequence<Room> load_rooms_csv(const std::string& filename) {
    array_sequence<Room> rooms;
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("Cannot open: " + filename);
    
    Room r;
    while (read_room_csv(file, r)) {
        rooms.append(r);
    }
    return rooms;
}

static inline array_sequence<Person> load_people_csv(const std::string& filename) {
    array_sequence<Person> people;
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("Cannot open: " + filename);
    
    Person p;
    while (read_person_csv(file, p)) {
        people.append(p);
    }
    return people;
}

static inline void save_solution_txt(std::ofstream& out, 
                                      const hash_table<Room, i_set<Person>>& solution,
                                      int solution_num) {
    out << "=== Solution " << solution_num << " ===\n";
    int total_cost = 0;
    
    for (auto it = solution.begin(); it != solution.end(); ++it) {
        const Room& room = (*it).key;
        const i_set<Person>& guests = (*it).value;
        
        out << "Room " << room.id << " (capacity:" << room.capacity 
            << ", cost:" << room.cost << "): ";
        
        for (size_t i = 0; i < guests.size(); ++i) {
            out << "Person" << guests[i].id;
            if (i < guests.size() - 1) out << ", ";
        }
        out << "\n";
        total_cost += room.cost;
    }
    
    out << "Total cost: " << total_cost << "\n\n";
}


static inline void save_solution_csv(std::ofstream& out,
                                      const hash_table<Room, i_set<Person>>& solution,
                                      int solution_num) {
    for (auto it = solution.begin(); it != solution.end(); ++it) {
        const Room& room = (*it).key;
        const i_set<Person>& guests = (*it).value;
        
        out << solution_num << "," << room.id << "," << room.capacity 
            << "," << room.cost << ",";
        
        for (size_t i = 0; i < guests.size(); ++i) {
            out << guests[i].id;
            if (i < guests.size() - 1) out << ";";
        }
        out << "\n";
    }
}

static inline void save_all_solutions(const array_sequence<hash_table<Room, i_set<Person>>>& solutions) {
    std::ofstream txt("solutions.txt");
    if (txt) {
        for (size_t i = 0; i < solutions.get_length(); ++i) {
            save_solution_txt(txt, solutions[i], i + 1);
        }
        std::cout << "Saved to solutions.txt\n";
    }
    
    std::ofstream csv("solutions.csv");
    if (csv) {
        csv << "solution_num,room_id,capacity,cost,person_ids\n";
        for (size_t i = 0; i < solutions.get_length(); ++i) {
            save_solution_csv(csv, solutions[i], i + 1);
        }
        std::cout << "Saved to solutions.csv\n";
    }
}

static inline array_sequence<Room> generate_random_rooms(int count) {
    array_sequence<Room> rooms;
    int base_id = 0;
    
    for (int i = 0; i < count; ++i) {
        int capacity = 1 + (std::rand() % 4);  // 1-4 
        int cost = capacity * 500 + (std::rand() % 1000);  // 500-5500
        rooms.append(Room(base_id + i, capacity, cost));
    }
    return rooms;
}

static inline array_sequence<Person> generate_random_people(int count) {
    array_sequence<Person> people;
    
    for (int i = 0; i < count; ++i) {
        Person p(i + 1, std::rand() % 2 == 0);  // Случайный пол
        
       
        if (i > 0 && std::rand() % 100 < 30) { // 30%
            for (int j = 0; j < i; ++j) {
                if (people[j].true_for_male != p.true_for_male && 
                    !people[j].spouse_id.has_value()) {
                    p.spouse_id = people[j].id;
                    people[j].spouse_id = p.id;
                    break;
                }
            }
        }
        
        
        if (i > 0 && std::rand() % 100 < 40) {// 40%
            int friend_count = 1 + (std::rand() % 2);
            for (int f = 0; f < friend_count && i > 0; ++f) {
                int friend_id = 1 + (std::rand() % i);
                if (friend_id != p.id) {
                    p.friend_ids.append(friend_id);
                }
            }
        }
        
       
        if (i > 0 && std::rand() % 100 < 20) { // 20%
            int enemy_id = 1 + (std::rand() % i);
            if (enemy_id != p.id) {
                p.enemy_ids.append(enemy_id);
            }
        }
        
        people.append(p);
    }
    
    return people;
}

static inline void save_input_data(const array_sequence<Room>& rooms, 
                                    const array_sequence<Person>& people) {
    std::ofstream rf("rooms.csv");
    if (rf) {
        for (size_t i = 0; i < rooms.get_length(); ++i) {
            rf << rooms[i].id << "," << rooms[i].capacity << "," << rooms[i].cost << "\n";
        }
    }
    
    std::ofstream pf("people.csv");
    if (pf) {
        for (size_t i = 0; i < people.get_length(); ++i) {
            const Person& p = people[i];
            pf << p.id << "," << (p.true_for_male ? 1 : 0) << ","
               << (p.spouse_id.has_value() ? p.spouse_id.value() : -1) << ",";
            
            if (p.friend_ids.get_length() > 0) {
                for (size_t j = 0; j < p.friend_ids.get_length(); ++j) {
                    pf << p.friend_ids[j];
                    if (j < p.friend_ids.get_length() - 1) pf << ";";
                }
            } else {
                pf << "-1";
            }
            pf << ",";
            
            if (p.enemy_ids.get_length() > 0) {
                for (size_t j = 0; j < p.enemy_ids.get_length(); ++j) {
                    pf << p.enemy_ids[j];
                    if (j < p.enemy_ids.get_length() - 1) pf << ";";
                }
            } else {
                pf << "-1";
            }
            pf << "\n";
        }
    }
    std::cout << "Saved to rooms.csv and people.csv\n";
}