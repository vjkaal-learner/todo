#ifndef TODO_HPP
#define TODO_HPP

#include <vector>
#include <optional>
#include <algorithm>
#include <mutex>
#include <string>
#include <cstdint>
#include <ctime>
#include <ostream>

namespace todo
{

    class TaskHandler; // forward declaration for friendship

    class Task
    {
        friend class TaskHandler; // lets TaskHandler assign id / mutate fields on add & update

    private:
        uint32_t id;
        std::string title;
        std::string description;
        bool progressing;
        bool completed;
        time_t createdAt;
        time_t dueDate;

    public:
        explicit Task(const std::string &title, const std::string &description = "")
            : id(0), // 0 == "unassigned"; TaskHandler assigns the real id on addTask
              title(title),
              description(description),
              progressing(false),
              completed(false),
              createdAt(std::time(nullptr)),
              dueDate(0)
        {
        }

        void setTitle(const std::string &newTitle);
        void setDescription(const std::string &newDescription);
        void setDueDate(time_t newDueDate);

        void markCompleted();
        void markIncomplete();
        void startProgress();

        uint32_t getId() const { return id; }
        std::string getTitle() const { return title; }
        std::string getDescription() const { return description; }
        bool isProgressing() const { return progressing; }
        bool isCompleted() const { return completed; }
        time_t getCreatedAt() const { return createdAt; }
        time_t getDueDate() const { return dueDate; }

        friend std::ostream &operator<<(std::ostream &os, const Task &t)
        {
            os << "[" << t.getId() << "] " << t.getTitle()
            << (t.isCompleted() ? " (done)" : t.isProgressing() ? " (in progress)" : " (todo)");
            return os;
        }

        ~Task() = default;
    };

    class TaskHandler
    {
    public:
        TaskHandler() = default;

        // Add a task. The handler always assigns a fresh unique id (any id on
        // the passed-in Task is ignored). Returns the id of the added task.
        uint32_t addTask(Task t);

        // Update fields of a task identified by id. Returns true if updated.
        bool updateTask(uint32_t id, const Task &newValues);

        // Start progress on a task identified by id. Returns true if updated.
        bool startProgress(uint32_t id);

        // Delete a task by id. Returns true if deleted.
        bool deleteTask(uint32_t id);

        // Retrieve a copy of a task by id.
        std::optional<Task> getTask(uint32_t id) const;

        // List all tasks (copy).
        std::vector<Task> listTasks() const;

        // List all completed tasks (copy).
        std::vector<Task> listCompletedTasks() const;

        // List all incomplete tasks (copy).
        std::vector<Task> listIncompleteTasks() const;

        // Mark a task complete/incomplete. Returns true if task existed.
        bool setCompleted(uint32_t id, bool completed = true);

        // Clear all tasks.
        void clear();

    private:
        mutable std::mutex m_;
        std::vector<Task> tasks_;
        uint32_t nextId_ = 1;
    };

} // namespace todo

#endif