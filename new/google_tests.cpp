#include <gtest/gtest.h>
#include "person.hpp"
#include "room.hpp"
#include "new/i_set.hpp"
#include "new/i_dictionary.hpp"

template<typename T>
array_sequence<T> make_seq(std::initializer_list<T> list) {
    array_sequence<T> seq;
    for (const T& item : list) {
        seq.append(item);
    }
    return seq;
}

// ========================
// Тесты для Person
// ========================

TEST(PersonTest, Constructor_Default) {
    Person p(1, true);
    EXPECT_EQ(p.id, 1);
    EXPECT_TRUE(p.true_for_male);
    EXPECT_FALSE(p.spouse_id.has_value());
    EXPECT_EQ(p.friend_ids.get_length(), 0);
    EXPECT_EQ(p.enemy_ids.get_length(), 0);
}

TEST(PersonTest, Constructor_WithSpouse) {
    Person p(2, false, {}, {}, 3);
    EXPECT_EQ(p.id, 2);
    EXPECT_FALSE(p.true_for_male);
    ASSERT_TRUE(p.spouse_id.has_value());
    EXPECT_EQ(p.spouse_id.value(), 3);
}

TEST(PersonTest, Constructor_WithFriendsAndEnemies) {
    auto friends = make_seq<int>({10, 20});
    auto enemies = make_seq<int>({30});
    Person p(5, true, friends, enemies);
    
    EXPECT_EQ(p.id, 5);
    EXPECT_EQ(p.friend_ids.get_length(), 2);
    EXPECT_EQ(p.enemy_ids.get_length(), 1);
    EXPECT_FALSE(p.spouse_id.has_value());
}

TEST(PersonTest, Constructor_Full) {
    auto friends = make_seq<int>({1, 2, 3});
    auto enemies = make_seq<int>({4, 5});
    Person p(10, false, friends, enemies, 11);
    
    EXPECT_EQ(p.id, 10);
    EXPECT_FALSE(p.true_for_male);
    EXPECT_EQ(p.friend_ids.get_length(), 3);
    EXPECT_EQ(p.enemy_ids.get_length(), 2);
    ASSERT_TRUE(p.spouse_id.has_value());
    EXPECT_EQ(p.spouse_id.value(), 11);
}

TEST(PersonTest, proj_id) {
    Person p(42, true);
    EXPECT_EQ(proj_id(p), 42);
}

TEST(PersonTest, proj_gender) {
    Person p1(1, true);
    Person p2(2, false);
    EXPECT_EQ(proj_gender(p1), 1);
    EXPECT_EQ(proj_gender(p2), 0);
}

TEST(PersonTest, proj_spouse_id) {
    Person p1(1, true, {}, {}, 2);
    Person p2(3, false);
    EXPECT_EQ(proj_spouse_id(p1), 2);
    EXPECT_EQ(proj_spouse_id(p2), -1);
}

TEST(PersonTest, proj_friend_count) {
    auto friends = make_seq<int>({1, 2, 3, 4});
    Person p(1, true, friends);
    EXPECT_EQ(proj_friend_count(p), 4);
}

TEST(PersonTest, proj_enemy_count) {
    auto enemies = make_seq<int>({10, 20});
    Person p(1, true, {}, enemies);
    EXPECT_EQ(proj_enemy_count(p), 2);
}

TEST(PersonTest, projector_from_attr_AllValid) {
    auto friends = make_seq<int>({1, 2});
    auto enemies = make_seq<int>({3});
    Person p(99, false, friends, enemies, 100);
    
    EXPECT_EQ(projector_from_attr("id")(p), 99);
    EXPECT_EQ(projector_from_attr("gender")(p), 0);
    EXPECT_EQ(projector_from_attr("has_spouse")(p), 100);
    EXPECT_EQ(projector_from_attr("friend_count")(p), 2);
    EXPECT_EQ(projector_from_attr("enemy_count")(p), 1);
}

TEST(PersonTest, projector_from_attr_Invalid) {
    EXPECT_THROW(projector_from_attr("invalid"), std::invalid_argument);
}

// ========================
// Тесты для Room
// ========================

TEST(RoomTest, Constructor) {
    Room r(1, 2, 1500);
    EXPECT_EQ(r.id, 1);
    EXPECT_EQ(r.capacity, 2);
    EXPECT_EQ(r.cost, 1500);
}

TEST(RoomTest, Constructor_SingleRoom) {
    Room r(10, 1, 800);
    EXPECT_EQ(r.id, 10);
    EXPECT_EQ(r.capacity, 1);
    EXPECT_EQ(r.cost, 800);
}

TEST(RoomTest, Constructor_TripleRoom) {
    Room r(20, 3, 2500);
    EXPECT_EQ(r.id, 20);
    EXPECT_EQ(r.capacity, 3);
    EXPECT_EQ(r.cost, 2500);
}

TEST(RoomTest, proj_room_id) {
    Room r(7, 2, 1200);
    EXPECT_EQ(proj_room_id(r), 7);
}

TEST(RoomTest, proj_room_capacity) {
    Room r(1, 3, 2000);
    EXPECT_EQ(proj_room_capacity(r), 3);
}

TEST(RoomTest, proj_room_cost) {
    Room r(5, 1, 950);
    EXPECT_EQ(proj_room_cost(r), 950);
}

TEST(RoomTest, room_projector_from_attr_AllValid) {
    Room r(15, 2, 1800);
    EXPECT_EQ(room_projector_from_attr("id")(r), 15);
    EXPECT_EQ(room_projector_from_attr("capacity")(r), 2);
    EXPECT_EQ(room_projector_from_attr("cost")(r), 1800);
}

TEST(RoomTest, room_projector_from_attr_Invalid) {
    EXPECT_THROW(room_projector_from_attr("price"), std::invalid_argument);
    EXPECT_THROW(room_projector_from_attr("invalid"), std::invalid_argument);
}

// ========================
// Тесты для i_set
// ========================

TEST(i_set_test, Constructor_Empty) {
    i_set<int> set;
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.size(), 0);
}

TEST(i_set_test, add_SingleElement) {
    i_set<int> set;
    set.add(5);
    EXPECT_FALSE(set.empty());
    EXPECT_EQ(set.size(), 1);
    EXPECT_TRUE(set.contains(5));
}

TEST(i_set_test, add_MultipleElements) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    set.add(3);
    EXPECT_EQ(set.size(), 3);
    EXPECT_TRUE(set.contains(1));
    EXPECT_TRUE(set.contains(2));
    EXPECT_TRUE(set.contains(3));
}

TEST(i_set_test, add_Duplicate) {
    i_set<int> set;
    set.add(10);
    set.add(10);
    set.add(10);
    EXPECT_EQ(set.size(), 1);
    EXPECT_TRUE(set.contains(10));
}

TEST(i_set_test, Contains_NotFound) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    EXPECT_FALSE(set.contains(3));
    EXPECT_FALSE(set.contains(0));
}

TEST(i_set_test, remove_ExistingElement) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    set.add(3);
    set.remove(2);
    EXPECT_EQ(set.size(), 2);
    EXPECT_TRUE(set.contains(1));
    EXPECT_FALSE(set.contains(2));
    EXPECT_TRUE(set.contains(3));
}

TEST(i_set_test, remove_FirstElement) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    set.add(3);
    set.remove(1);
    EXPECT_EQ(set.size(), 2);
    EXPECT_FALSE(set.contains(1));
    EXPECT_TRUE(set.contains(2));
    EXPECT_TRUE(set.contains(3));
}

TEST(i_set_test, remove_LastElement) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    set.add(3);
    set.remove(3);
    EXPECT_EQ(set.size(), 2);
    EXPECT_TRUE(set.contains(1));
    EXPECT_TRUE(set.contains(2));
    EXPECT_FALSE(set.contains(3));
}

TEST(i_set_test, remove_NonExistingElement) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    set.remove(5);
    EXPECT_EQ(set.size(), 2);
    EXPECT_TRUE(set.contains(1));
    EXPECT_TRUE(set.contains(2));
}

TEST(i_set_test, remove_UntilEmpty) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    set.remove(1);
    set.remove(2);
    EXPECT_TRUE(set.empty());
    EXPECT_EQ(set.size(), 0);
}

TEST(i_set_test, OperatorBracket_Access) {
    i_set<int> set;
    set.add(10);
    set.add(20);
    set.add(30);
    EXPECT_EQ(set[0], 10);
    EXPECT_EQ(set[1], 20);
    EXPECT_EQ(set[2], 30);
}

TEST(i_set_test, OperatorBracket_Modify) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    set[0] = 100;
    EXPECT_EQ(set[0], 100);
}

TEST(i_set_test, add_remove_sequence) {
    i_set<int> set;
    set.add(1);
    set.add(2);
    set.add(3);
    set.remove(2);
    set.add(4);
    set.remove(1);
    
    EXPECT_EQ(set.size(), 2);
    EXPECT_FALSE(set.contains(1));
    EXPECT_FALSE(set.contains(2));
    EXPECT_TRUE(set.contains(3));
    EXPECT_TRUE(set.contains(4));
}

TEST(i_set_test, StringType) {
    i_set<std::string> set;
    set.add("hello");
    set.add("world");
    set.add("hello");
    
    EXPECT_EQ(set.size(), 2);
    EXPECT_TRUE(set.contains("hello"));
    EXPECT_TRUE(set.contains("world"));
    EXPECT_FALSE(set.contains("test"));
}

// ========================
// Тесты для hash_table
// ========================

TEST(hash_tableTest, Constructor_InvalidCapacity) {
    EXPECT_THROW((hash_table<int, int>(0)), std::invalid_argument);
    EXPECT_THROW((hash_table<int, int>(-5)), std::invalid_argument);
}

TEST(hash_tableTest, Constructor_WithCapacity) {
    hash_table<int, std::string> ht(32);
    EXPECT_EQ(ht.get_count(), 0);
    EXPECT_EQ(ht.get_capacity(), 32);
}

TEST(hash_tableTest, Constructor_WithHashFunction) {
    auto hash_func = [](const std::string& key) { return key.length(); };
    hash_table<std::string, int> ht(hash_func, 8);
    EXPECT_EQ(ht.get_count(), 0);
    EXPECT_EQ(ht.get_capacity(), 8);
}

TEST(hash_tableTest, add_SingleElement) {
    hash_table<int, std::string> ht;
    ht.add(1, "one");
    EXPECT_EQ(ht.get_count(), 1);
    EXPECT_TRUE(ht.contains_key(1));
    EXPECT_EQ(ht.get(1), "one");
}

TEST(hash_tableTest, add_MultipleElements) {
    hash_table<int, std::string> ht;
    ht.add(1, "one");
    ht.add(2, "two");
    ht.add(3, "three");
    
    EXPECT_EQ(ht.get_count(), 3);
    EXPECT_TRUE(ht.contains_key(1));
    EXPECT_TRUE(ht.contains_key(2));
    EXPECT_TRUE(ht.contains_key(3));
    EXPECT_EQ(ht.get(1), "one");
    EXPECT_EQ(ht.get(2), "two");
    EXPECT_EQ(ht.get(3), "three");
}

TEST(hash_tableTest, add_UpdateExisting) {
    hash_table<int, std::string> ht;
    ht.add(1, "one");
    ht.add(1, "ONE");
    
    EXPECT_EQ(ht.get_count(), 1);
    EXPECT_EQ(ht.get(1), "ONE");
}

TEST(hash_tableTest, contains_key_Found) {
    hash_table<std::string, int> ht;
    ht.add("key1", 100);
    ht.add("key2", 200);
    
    EXPECT_TRUE(ht.contains_key("key1"));
    EXPECT_TRUE(ht.contains_key("key2"));
}

TEST(hash_tableTest, contains_key_NotFound) {
    hash_table<std::string, int> ht;
    ht.add("key1", 100);
    
    EXPECT_FALSE(ht.contains_key("key2"));
    EXPECT_FALSE(ht.contains_key("nonexistent"));
}

TEST(hash_tableTest, get_ExistingKey) {
    hash_table<std::string, int> ht;
    ht.add("test", 42);
    
    EXPECT_EQ(ht.get("test"), 42);
}

TEST(hash_tableTest, get_NonExistentKey) {
    hash_table<std::string, int> ht;
    ht.add("test", 42);
    
    EXPECT_THROW(ht.get("missing"), std::runtime_error);
}

TEST(hash_tableTest, remove_ExistingKey) {
    hash_table<int, std::string> ht;
    ht.add(1, "one");
    ht.add(2, "two");
    ht.add(3, "three");
    
    ht.remove(2);
    
    EXPECT_EQ(ht.get_count(), 2);
    EXPECT_TRUE(ht.contains_key(1));
    EXPECT_FALSE(ht.contains_key(2));
    EXPECT_TRUE(ht.contains_key(3));
}

TEST(hash_tableTest, remove_NonExistentKey) {
    hash_table<int, std::string> ht;
    ht.add(1, "one");
    
    EXPECT_THROW(ht.remove(999), std::runtime_error);
    EXPECT_EQ(ht.get_count(), 1);
}

TEST(hash_tableTest, rehash_automatic_expansion) {
    hash_table<int, int> ht(4);
    
    ht.add(1, 10);
    ht.add(2, 20);
    ht.add(3, 30);
    ht.add(4, 40);
    
    EXPECT_EQ(ht.get_count(), 4);
    EXPECT_EQ(ht.get_capacity(), 8);
    
    EXPECT_EQ(ht.get(1), 10);
    EXPECT_EQ(ht.get(2), 20);
    EXPECT_EQ(ht.get(3), 30);
    EXPECT_EQ(ht.get(4), 40);
}

TEST(hash_tableTest, copy_constructor) {
    hash_table<int, std::string> ht1;
    ht1.add(1, "one");
    ht1.add(2, "two");
    
    hash_table<int, std::string> ht2(ht1);
    
    EXPECT_EQ(ht2.get_count(), 2);
    EXPECT_EQ(ht2.get(1), "one");
    EXPECT_EQ(ht2.get(2), "two");
    
    ht2.add(3, "three");
    EXPECT_EQ(ht1.get_count(), 2);
    EXPECT_EQ(ht2.get_count(), 3);
}

TEST(hash_tableTest, assignment_operator) {
    hash_table<int, std::string> ht1;
    ht1.add(1, "one");
    ht1.add(2, "two");
    
    hash_table<int, std::string> ht2;
    ht2.add(99, "ninety-nine");
    
    ht2 = ht1;
    
    EXPECT_EQ(ht2.get_count(), 2);
    EXPECT_EQ(ht2.get(1), "one");
    EXPECT_EQ(ht2.get(2), "two");
    EXPECT_FALSE(ht2.contains_key(99));
}

TEST(hash_tableTest, self_assignment) {
    hash_table<int, std::string> ht;
    ht.add(1, "one");
    
    ht = ht;
    
    EXPECT_EQ(ht.get_count(), 1);
    EXPECT_EQ(ht.get(1), "one");
}

TEST(hash_tableTest, string_keys) {
    hash_table<std::string, int> ht;
    ht.add("apple", 1);
    ht.add("banana", 2);
    ht.add("cherry", 3);
    
    EXPECT_EQ(ht.get("apple"), 1);
    EXPECT_EQ(ht.get("banana"), 2);
    EXPECT_EQ(ht.get("cherry"), 3);
    
    ht.remove("banana");
    EXPECT_FALSE(ht.contains_key("banana"));
    EXPECT_EQ(ht.get_count(), 2);
}

TEST(hash_tableTest, collision_handling) {
    auto simple_hash = [](const int& key) { return key % 3; };
    hash_table<int, std::string> ht(simple_hash, 8);
    
    ht.add(1, "one");
    ht.add(4, "four");
    ht.add(7, "seven");
    
    EXPECT_EQ(ht.get_count(), 3);
    EXPECT_EQ(ht.get(1), "one");
    EXPECT_EQ(ht.get(4), "four");
    EXPECT_EQ(ht.get(7), "seven");
    
    ht.remove(4);
    EXPECT_FALSE(ht.contains_key(4));
    EXPECT_TRUE(ht.contains_key(1));
    EXPECT_TRUE(ht.contains_key(7));
}

// ========================
// Тесты для hotel_solver
// ========================

#include "hotel_solver.hpp"

TEST(hotel_solver_test, simple_solution_one_person_one_room) {
    array_sequence<Room> rooms;
    rooms.append(Room(1, 1, 1000));
    
    array_sequence<Person> people;
    people.append(Person(1, true));
    
    hotel_solver solver(rooms, people, 1);
    auto solutions = solver.solve();
    
    EXPECT_EQ(solutions.get_length(), 1);
    EXPECT_TRUE(solutions[0].contains_key(rooms[0]));
    EXPECT_EQ(solutions[0].get(rooms[0]).size(), 1);
}

TEST(hotel_solver_test, two_people_same_gender_no_conflicts) {
    array_sequence<Room> rooms;
    rooms.append(Room(1, 2, 1500));
    
    array_sequence<Person> people;
    people.append(Person(1, true));
    people.append(Person(2, true));
    
    hotel_solver solver(rooms, people, 1);
    auto solutions = solver.solve();
    
    EXPECT_GE(solutions.get_length(), 1);
    EXPECT_EQ(solutions[0].get(rooms[0]).size(), 2);
}

TEST(hotel_solver_test, spouses_different_gender_can_share_room) {
    array_sequence<Room> rooms;
    rooms.append(Room(1, 2, 1500));
    
    array_sequence<Person> people;
    people.append(Person(1, true, {}, {}, 2));
    people.append(Person(2, false, {}, {}, 1));
    
    hotel_solver solver(rooms, people, 1);
    auto solutions = solver.solve();
    
    EXPECT_GE(solutions.get_length(), 1);
    EXPECT_EQ(solutions[0].get(rooms[0]).size(), 2);
}

TEST(hotel_solver_test, enemies_cannot_share_room) {
    array_sequence<Room> rooms;
    rooms.append(Room(1, 2, 1500));
    rooms.append(Room(2, 1, 1000));
    rooms.append(Room(3, 1, 1000));
    
    auto enemies1 = make_seq<int>({2});
    auto enemies2 = make_seq<int>({1});
    
    array_sequence<Person> people;
    people.append(Person(1, true, {}, enemies1));
    people.append(Person(2, true, {}, enemies2));
    
    hotel_solver solver(rooms, people, 5);
    auto solutions = solver.solve();
    
    EXPECT_GE(solutions.get_length(), 1);
    for (size_t i = 0; i < solutions.get_length(); ++i) {
        bool in_same_room = false;
        for (auto it = solutions[i].begin(); it != solutions[i].end(); ++it) {
            const i_set<Person>& guests = (*it).value;
            if (guests.size() == 2) {
                in_same_room = true;
                break;
            }
        }
        EXPECT_FALSE(in_same_room);
    }
}

TEST(hotel_solver_test, different_gender_not_spouses_cannot_share_room) {
    array_sequence<Room> rooms;
    rooms.append(Room(1, 2, 1500));
    rooms.append(Room(2, 1, 1000));
    rooms.append(Room(3, 1, 1000));
    
    array_sequence<Person> people;
    people.append(Person(1, true));
    people.append(Person(2, false));
    
    hotel_solver solver(rooms, people, 5);
    auto solutions = solver.solve();
    
    EXPECT_GE(solutions.get_length(), 1);
    for (size_t i = 0; i < solutions.get_length(); ++i) {
        for (auto it = solutions[i].begin(); it != solutions[i].end(); ++it) {
            const i_set<Person>& guests = (*it).value;
            EXPECT_LE(guests.size(), 1);
        }
    }
}

TEST(hotel_solver_test, rooms_sorted_by_cost) {
    array_sequence<Room> rooms;
    rooms.append(Room(1, 1, 2000));
    rooms.append(Room(2, 1, 1000));
    rooms.append(Room(3, 1, 1500));
    
    array_sequence<Person> people;
    people.append(Person(1, true));
    
    hotel_solver solver(rooms, people, 1);
    auto solutions = solver.solve();
    
    EXPECT_GE(solutions.get_length(), 1);
    auto it = solutions[0].begin();
    EXPECT_EQ((*it).key.cost, 1000);
}

TEST(hotel_solver_test, max_solutions_limit) {
    array_sequence<Room> rooms;
    for (int i = 0; i < 5; ++i) {
        rooms.append(Room(i, 1, 1000 + i * 100));
    }
    
    array_sequence<Person> people;
    people.append(Person(1, true));
    
    hotel_solver solver(rooms, people, 3);
    auto solutions = solver.solve();
    
    EXPECT_LE(solutions.get_length(), 3);
}

TEST(hotel_solver_test, no_solution_insufficient_capacity) {
    array_sequence<Room> rooms;
    rooms.append(Room(1, 1, 1000));
    
    array_sequence<Person> people;
    people.append(Person(1, true));
    people.append(Person(2, true));
    people.append(Person(3, true));
    
    hotel_solver solver(rooms, people, 5);
    auto solutions = solver.solve();
    
    EXPECT_EQ(solutions.get_length(), 0);
}

TEST(hotel_solver_test, sorted_sequence_correctness) {
    array_sequence<Room> rooms;
    rooms.append(Room(5, 1, 3000));
    rooms.append(Room(1, 1, 1000));
    rooms.append(Room(3, 1, 2000));
    rooms.append(Room(2, 1, 1500));
    rooms.append(Room(4, 1, 2500));
    
    array_sequence<Person> people;
    people.append(Person(1, true));
    
    hotel_solver solver(rooms, people, 5);
    auto solutions = solver.solve();
    
    for (size_t i = 1; i < solutions.get_length(); ++i) {
        int cost_prev = 0, cost_curr = 0;
        for (auto it = solutions[i-1].begin(); it != solutions[i-1].end(); ++it) {
            cost_prev += (*it).key.cost;
        }
        for (auto it = solutions[i].begin(); it != solutions[i].end(); ++it) {
            cost_curr += (*it).key.cost;
        }
        EXPECT_LE(cost_prev, cost_curr);
    }
}
