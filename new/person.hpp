#pragma once
#include <string>
#include <stdexcept>
#include <optional>
#include "../sequences/array_sequence.hpp"

struct Person {
    int id;
    bool true_for_male;//is
    array_sequence<int> friend_ids;
    array_sequence<int> enemy_ids;
    std::optional<int> spouse_id;
    
    Person() : id(0), true_for_male(false) {}
    
    Person(int id_, bool gender, 
           array_sequence<int> friends = array_sequence<int>(), 
           array_sequence<int> enemies = array_sequence<int>(),
           std::optional<int> spouse = {})
        : id(id_), true_for_male(gender), friend_ids(friends), enemy_ids(enemies), spouse_id(spouse) {}

    bool operator==(const Person& other) const {
        return id == other.id;
    }
    
    bool operator<(const Person& other) const {
        return id < other.id;
    }
};

inline int proj_id(const Person& p) {
    return p.id;
}

inline int proj_gender(const Person& p) {
    return p.true_for_male ? 1 : 0;
}

inline int proj_spouse_id(const Person& p) {
    return p.spouse_id.value_or(-1);
}

inline int proj_friend_count(const Person& p) {
    return p.friend_ids.get_length();
}

inline int proj_enemy_count(const Person& p) {
    return p.enemy_ids.get_length();
}

inline int (*projector_from_attr(const std::string& attr))(const Person&) {
    if (attr == "id")              return &proj_id;
    if (attr == "gender")          return &proj_gender;
    if (attr == "has_spouse")      return &proj_spouse_id;
    if (attr == "friend_count")    return &proj_friend_count;
    if (attr == "enemy_count")     return &proj_enemy_count;
    throw std::invalid_argument("Unknown attribute: " + attr);
}
