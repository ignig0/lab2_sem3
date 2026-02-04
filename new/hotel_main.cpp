#include <iostream>
#include <limits>
#include <chrono>
#include "hotel_solver.hpp"
#include "csv_io.hpp"

array_sequence<Room> rooms;
array_sequence<Person> people;
array_sequence<hash_table<Room, i_set<Person>>> solutions;

void clear_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printData() {
    std::cout << "\n=== ROOMS ===\n";
    for (size_t i = 0; i < rooms.get_length(); ++i) {
        std::cout << "Room" << rooms[i].id << ": cap=" << rooms[i].capacity 
                  << ", cost=" << rooms[i].cost << "\n";
    }
    
    std::cout << "\n=== PEOPLE ===\n";
    for (size_t i = 0; i < people.get_length(); ++i) {
        const Person& p = people[i];
        std::cout << "P" << p.id << "(" << (p.true_for_male ? "M" : "F") << ")";
        if (p.spouse_id.has_value()) std::cout << " spouse=" << p.spouse_id.value();
        if (p.friend_ids.get_length() > 0) {
            std::cout << " friends=";
            for (size_t j = 0; j < p.friend_ids.get_length(); ++j) {
                std::cout << p.friend_ids[j];
                if (j < p.friend_ids.get_length() - 1) std::cout << ",";
            }
        }
        if (p.enemy_ids.get_length() > 0) {
            std::cout << " enemies=";
            for (size_t j = 0; j < p.enemy_ids.get_length(); ++j) {
                std::cout << p.enemy_ids[j];
                if (j < p.enemy_ids.get_length() - 1) std::cout << ",";
            }
        }
        std::cout << "\n";
    }
}

void printSolution(const hash_table<Room, i_set<Person>>& sol, int num) {
    std::cout << "\n--- Solution " << num << " ---\n";
    int total = 0;
    for (auto it = sol.begin(); it != sol.end(); ++it) {
        const Room& r = (*it).key;
        const i_set<Person>& g = (*it).value;
        std::cout << "Room" << r.id << "(cap:" << r.capacity << ",cost:" << r.cost << "): ";
        for (size_t i = 0; i < g.size(); ++i) {
            std::cout << "P" << g[i].id;
            if (i < g.size() - 1) std::cout << ",";
        }
        std::cout << "\n";
        total += r.cost;
    }
    std::cout << "Total: " << total << "\n";
}
void compare_algorithms() {
    if (rooms.get_length() == 0) {
        std::cout << "Load data first!\n";
        return;
    }
    
    while (true) {
        try {
            int max_sol;
            std::cout << "Max solutions for comparison: "; 
            std::cin >> max_sol;
            if (std::cin.fail() || max_sol <= 0) 
                throw std::runtime_error("Invalid input");
            
            std::cout << "\n=== COMPARING ALGORITHMS ===\n";
            std::cout << "Running on same data: " << rooms.get_length() 
                      << " rooms, " << people.get_length() << " people\n\n";
            
            std::cout << "Algorithm 1: Spouses priority...\n";
            auto start1 = std::chrono::high_resolution_clock::now();
            hotel_solver solver1(rooms, people, max_sol, 1);
            auto solutions1 = solver1.solve();
            auto end1 = std::chrono::high_resolution_clock::now();
            double time1 = std::chrono::duration<double, std::milli>(end1 - start1).count();
            
            std::cout << "Algorithm 2: Cost priority...\n";
            auto start2 = std::chrono::high_resolution_clock::now();
            hotel_solver solver2(rooms, people, max_sol, 2);
            auto solutions2 = solver2.solve();
            auto end2 = std::chrono::high_resolution_clock::now();
            double time2 = std::chrono::duration<double, std::milli>(end2 - start2).count();
            
            std::cout << "\n=== COMPARISON RESULTS ===\n";
            std::cout << "Algorithm 1 (Spouses priority):\n";
            std::cout << "  Time: " << time1 << " ms\n";
            std::cout << "  Solutions found: " << solutions1.get_length() << "\n";
            
            std::cout << "\nAlgorithm 2 (Cost priority):\n";
            std::cout << "  Time: " << time2 << " ms\n";
            std::cout << "  Solutions found: " << solutions2.get_length() << "\n";
            
            std::cout << "\nSpeed difference: ";
            if (time1 < time2) {
                std::cout << "Spouses priority is " << (time2/time1) << "x faster\n";
            } else {
                std::cout << "Cost priority is " << (time1/time2) << "x faster\n";
            }
            
            std::ofstream csv("comparison.csv", std::ios::app);
            if (csv) {
                csv << rooms.get_length() << "," << people.get_length() << ","
                    << time1 << "," << time2 << "," 
                    << solutions1.get_length() << "," << solutions2.get_length() << "\n";
            }
            std::cout << "\nComparison data appended to comparison.csv\n";
            
            return;
        } catch (const std::exception& e) {
            clear_input();
            std::cout << "Error: " << e.what() << ". Try again.\n";
        }
    }
}

void load_data() {
    while (true) {
        try {
            std::cout << "Load CSV? (y/n): ";
            char c;
            std::cin >> c;
            if (std::cin.fail()) throw std::runtime_error("Invalid input");
            
            if (c == 'y' || c == 'Y') {
                rooms = load_rooms_csv("rooms.csv");
                people = load_people_csv("people.csv");
            } else {
                int r, p;
                std::cout << "Rooms(max 500): "; std::cin >> r;
                if (std::cin.fail() || r <= 0) throw std::runtime_error("Invalid input");
                if (r > 500) {
                    std::cout << "Limiting to 500 rooms\n";
                    r = 500;
                }
                std::cout << "People(max 200): "; std::cin >> p;
                if (std::cin.fail() || p <= 0) throw std::runtime_error("Invalid input");
                if (p > 200) {
                    std::cout << "Limiting to 200 people\n";
                    p = 200;
                }
                rooms = generate_random_rooms(r);
                people = generate_random_people(p);
                save_input_data(rooms, people);
            }
            std::cout << "Loaded " << rooms.get_length() << " rooms, " 
                      << people.get_length() << " people\n";
            return;
        } catch (const std::exception& e) {
            clear_input();
            std::cout << "Error: " << e.what() << ". Try again.\n";
        }
    }
}

void view_data() {
    if (rooms.get_length() == 0) {
        throw std::runtime_error("No data loaded");
    }
    printData();
}

void run_solver() {
    if (rooms.get_length() == 0) {
        throw std::runtime_error("Load data first");
    }
    
    while (true) {
        try {
            std::cout << "\nSelect search strategy:\n";
            std::cout << "1. Priority to spouses\n";
            std::cout << "2. Priority to room cost\n";
            std::cout << "Choice: ";
            int strategy;
            std::cin >> strategy;
            if (std::cin.fail() || (strategy != 1 && strategy != 2)) 
                throw std::runtime_error("Invalid choice");
            
            int max_sol;
            std::cout << "Max solutions: "; std::cin >> max_sol;
            if (std::cin.fail() || max_sol <= 0) 
                throw std::runtime_error("Invalid input");
            
            auto start = std::chrono::high_resolution_clock::now();
            hotel_solver solver(rooms, people, max_sol, strategy);
            solutions = solver.solve();
            auto end = std::chrono::high_resolution_clock::now();
            
            double ms = std::chrono::duration<double, std::milli>(end - start).count();
            std::cout << "\nStrategy: " << (strategy == 1 ? "Spouses priority" : "Cost priority") << "\n";
            std::cout << "Found " << solutions.get_length() << " solutions in " << ms << " ms\n";
            save_all_solutions(solutions);
            return;
        } catch (const std::exception& e) {
            clear_input();
            std::cout << "Error: " << e.what() << ". Try again.\n";
        }
    }
}

void view_solutions() {
    if (solutions.get_length() == 0) {
        throw std::runtime_error("No solutions");
    }
    for (size_t i = 0; i < solutions.get_length(); ++i) {
        printSolution(solutions[i], i + 1);
    }
}

void verify_solution() {
    if (solutions.get_length() == 0) {
        throw std::runtime_error("No solutions");
    }
    
    while (true) {
        try {
            std::cout << "Which solution? (1-" << solutions.get_length() << "): ";
            int n;
            std::cin >> n;
            if (std::cin.fail() || n < 1 || n > (int)solutions.get_length()) 
                throw std::runtime_error("Invalid input");
            
            std::cout << "\n=== CONSTRAINT CHECK ===\n";
            bool valid = true;
            const auto& sol = solutions[n - 1];
            
            for (auto it = sol.begin(); it != sol.end(); ++it) {
                const Room& r = (*it).key;
                const i_set<Person>& g = (*it).value;
                
                if (g.size() > (size_t)r.capacity) {
                   throw std::runtime_error("Room" + std::to_string(r.id) + " overcapacity");
                }
                
                for (size_t i = 0; i < g.size(); ++i) {
                    for (size_t j = i + 1; j < g.size(); ++j) {
                        if (g[i].true_for_male != g[j].true_for_male) {
                            bool spouses = (g[i].spouse_id.has_value() && 
                                          g[i].spouse_id.value() == g[j].id);
                            if (!spouses) {
                               throw std::runtime_error("P" + std::to_string(g[i].id) + " and P" + 
                                                       std::to_string(g[j].id) + " different gender, not spouses");
                            }
                        }
                        
                        for (size_t k = 0; k < g[i].enemy_ids.get_length(); ++k) {
                            if (g[i].enemy_ids[k] == g[j].id) {
                                 throw std::runtime_error("P" + std::to_string(g[i].id) + " and P" + 
                                                       std::to_string(g[j].id) + " are enemies");
                            }
                        }
                    }
                }
            }
            
            if (valid) std::cout << "All constraints satisfied!\n";
            return;
        } catch (const std::exception& e) {
            clear_input();
            std::cout << "Error: " << e.what() << ". Try again.\n";
        }
    }
}

int main() {
    std::srand(std::time(nullptr));
    
    while (true) {
        try {
            std::cout << "\n=== Hotel Solver ===\n";
            std::cout << "1. Load/Generate data\n";
            std::cout << "2. View input data\n";
            std::cout << "3. Run solver\n";
            std::cout << "4. View solutions\n";
            std::cout << "5. Verify solution\n";
            std::cout << "6. Compare algorithms\n"; 
            std::cout << "0. Exit\n";
            std::cout << "Choice: ";
            
            int choice;
            std::cin >> choice;
            
            if (std::cin.fail()) {
                throw std::runtime_error("Invalid input");
            }
            clear_input();
            
            switch (choice) {
                case 1: load_data(); break;
                case 2: view_data(); break;
                case 3: run_solver(); break;
                case 4: view_solutions(); break;
                case 5: verify_solution(); break;
                case 6: compare_algorithms(); break;
                case 0: 
                    return 0;
                default:
                    throw std::runtime_error("Invalid choice");
            }
        } catch (const std::exception& e) {
            clear_input();
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
}