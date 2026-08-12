#include "./inc/taskHandler.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <ctime>

std::vector<std::string> tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

int main() {
    std::string input;
    std::cout << "Custom C++ Terminal Interface Started.\n";
    std::cout << "Type 'help' for a list of available commands or 'exit' to quit.\n\n";
    todo::TaskHandler taskHandler;

    // The core Read-Eval-Print Loop (REPL)
    while (true) {
        std::cout << "TODO> "; // Terminal command prompt
        if (!std::getline(std::cin, input)) break; // Handle Ctrl+D (EOF) SAFELY

        std::vector<std::string> args = tokenize(input);
        if (args.empty()) continue; // Ignore empty inputs

        std::string command = args[0];

        // Command Evaluation Logic
        if (command == "exit") {
            std::cout << "Goodbye!\n";
            break;
        } 
        else if (command == "help") {
            std::cout << "Available commands:\n";
            std::cout << "  help                 - Display this menu\n";
            std::cout << "  add \"text\"           - Add text to the todo's list\n";
            std::cout << "  update [id] \"text\"   - Update the todo item with the given id\n";
            std::cout << "  start [id]           - Start progress on the todo item with the given id\n";
            std::cout << "  delete [id]          - Delete the todo item with the given id\n";
            std::cout << "  complete [id]        - Mark the todo item with the given id as complete\n";
            std::cout << "  incomplete [id]      - Mark the todo item with the given id as incomplete\n";
            std::cout << "  show [id]             - Show details of the todo item with the given id\n";
            std::cout << "  list                 - Display the todo's list\n";
            std::cout << "  list completed       - Display completed tasks\n";
            std::cout << "  list incomplete      - Display incomplete tasks\n";
            std::cout << "  clear                - Clear the terminal screen\n";
            std::cout << "  clear list           - Clear the todo's list\n";
            std::cout << "  date                 - Display the current date and time\n";
            std::cout << "  echo [text]          - Echo the provided text\n";
            std::cout << "  exit                 - Close this terminal session\n";
        } 
        else if (command == "add") {
            // Implementation for adding a new todo item
            if (args.size() < 2) {
                std::cout << "Error: 'add' command requires a text argument.\n";
            } else {
                std::string todoText = input.substr(input.find(" ") + 1); // Get the full text after 'add'
                uint32_t taskId = taskHandler.addTask(todo::Task(todoText));
                printf("Task %s added with ID: %u\n", todoText.c_str(), taskId);
                // Here you would typically add the todoText to your task management system
            }
        }
        else if (command == "update") {
            // Implementation for updating a todo item
            if (args.size() < 3) {
                std::cout << "Error: 'update' command requires an ID and new text.\n";
            } else {
                uint32_t taskId = std::stoi(args[1]);
                std::string newText = input.substr(input.find(args[2])); // Get the full text after the ID
                auto taskOpt = taskHandler.getTask(taskId);
                if (taskOpt) {
                    taskHandler.updateTask(taskId, todo::Task(newText));
                    std::cout << "Task updated successfully.\n";
                } else {
                    std::cout << "Error: Task with ID " << taskId << " not found.\n";
                }
            }
        }
        else if (command == "start") {
            // Implementation for starting progress on a todo item
            if (args.size() < 2) {
                std::cout << "Error: 'start' command requires an ID.\n";
            } else {
                uint32_t taskId = std::stoi(args[1]);
                if (taskHandler.startProgress(taskId)) {
                    std::cout << "Task with ID " << taskId << " is now in progress.\n";
                } else {
                    std::cout << "Error: Task with ID " << taskId << " not found.\n";
                }
            }
        }
        else if (command == "delete") {
            // Implementation for deleting a todo item
            if (args.size() < 2) {
                std::cout << "Error: 'delete' command requires an ID.\n";
            } else {
                uint32_t taskId = std::stoi(args[1]);
                if (taskHandler.deleteTask(taskId)) {
                    std::cout << "Task with ID " << taskId << " deleted successfully.\n";
                } else {
                    std::cout << "Error: Task with ID " << taskId << " not found.\n";
                }
            }
        }
        else if (command == "complete") {
            // Implementation for marking a todo item as complete
            if (args.size() < 2) {
                std::cout << "Error: 'complete' command requires an ID.\n";
            } else {
                uint32_t taskId = std::stoi(args[1]);
                if (taskHandler.setCompleted(taskId, true)) {
                    std::cout << "Task with ID " << taskId << " marked as complete.\n";
                } else {
                    std::cout << "Error: Task with ID " << taskId << " not found.\n";
                }
            }
        }
        else if (command == "incomplete") {
            // Implementation for marking a todo item as incomplete
            if (args.size() < 2) {
                std::cout << "Error: 'incomplete' command requires an ID.\n";
            } else {
                uint32_t taskId = std::stoi(args[1]);
                if (taskHandler.setCompleted(taskId, false)) {
                    std::cout << "Task with ID " << taskId << " marked as incomplete.\n";
                } else {
                    std::cout << "Error: Task with ID " << taskId << " not found.\n";
                }
            }
        }
        else if (command == "show") {
            // Implementation for showing details of a specific todo item
            if (args.size() < 2) {
                std::cout << "Error: 'show' command requires an ID.\n";
            } else {
                uint32_t taskId = std::stoi(args[1]);
                auto taskOpt = taskHandler.getTask(taskId);
                if (taskOpt) {
                    std::cout << *taskOpt << "\n";
                } else {
                    std::cout << "Error: Task with ID " << taskId << " not found.\n";
                }
            }
        }
        else if (command == "list" && args.size() == 1) {
            // Implementation for displaying the todo list
            printf("Current todo list:\n");
            for (const auto &t : taskHandler.listTasks()) {
                std::cout << t << "\n";
            }
        }
        else if (command == "list" && args.size() > 1 && args[1] == "completed") {
            // Implementation for displaying completed tasks
            printf("Completed tasks:\n");
            for (const auto &t : taskHandler.listCompletedTasks()) {
                std::cout << t << "\n";
            }
        }
        else if (command == "list" && args.size() > 1 && args[1] == "incomplete") {
            // Implementation for displaying incomplete tasks
            printf("Incomplete tasks:\n");
            for (const auto &t : taskHandler.listIncompleteTasks()) {
                std::cout << t << "\n";
            }
        }
        else if (command == "clear" && args.size() > 1 && args[1] == "list") {
            // Implementation for clearing the todo list
            taskHandler.clear();
            std::cout << "Todo list cleared.\n";
        }
        else if(command == "clear" && args.size() == 1) {
            // Implementation for clearing the terminal screen
            std::cout << "\033[2J\033[H\033[3J" << std::flush; // ANSI escape code to clear screen
        } 
        else if (command == "date") {
            // Implementation for displaying the current date and time
            std::time_t now = std::time(nullptr);
            std::cout << "Current date and time: " << std::ctime(&now);
        }
        else if (command == "echo") {
            for (size_t i = 1; i < args.size(); ++i) {
                std::cout << args[i] << " ";
            }
            std::cout << "\n";
        } 
        else {
            std::cout << "Error: Unknown command '" << command << "'. Type 'help' for options.\n";
        }
    }
    return 0;
}
