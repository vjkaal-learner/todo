#include "./inc/taskHandler.hpp"


uint32_t todo::TaskHandler::addTask(Task t)
{
    std::lock_guard<std::mutex> lk(m_);
    t.id = nextId_++;
    tasks_.push_back(t);
    return t.id;
}

bool todo::TaskHandler::updateTask(uint32_t id, const Task &newValues)
{
    std::lock_guard<std::mutex> lk(m_);
    auto it = std::find_if(tasks_.begin(), tasks_.end(), [id](const Task &t)
                            { return t.id == id; });
    if (it == tasks_.end())
        return false;
    // Update commonly expected fields. Keep id/createdAt unchanged.
    it->title = newValues.title;
    it->description = newValues.description;
    it->completed = newValues.completed;
    it->progressing = newValues.progressing;
    it->dueDate = newValues.dueDate;
    return true;
}

bool todo::TaskHandler::startProgress(uint32_t id)
{
    std::lock_guard<std::mutex> lk(m_);
    auto it = std::find_if(tasks_.begin(), tasks_.end(), [id](const Task &t)
                            { return t.id == id; });
    if (it == tasks_.end())
        return false;
    it->startProgress();
    return true;
}

bool todo::TaskHandler::deleteTask(uint32_t id)
{
    std::lock_guard<std::mutex> lk(m_);
    auto it = std::remove_if(tasks_.begin(), tasks_.end(), [id](const Task &t)
                                { return t.id == id; });
    if (it == tasks_.end())
        return false;
    tasks_.erase(it, tasks_.end());
    return true;
}

bool todo::TaskHandler::setCompleted(uint32_t id, bool completed)
{
    std::lock_guard<std::mutex> lk(m_);
    auto it = std::find_if(tasks_.begin(), tasks_.end(), [id](const Task &t)
                            { return t.id == id; });
    if (it == tasks_.end())
        return false;
    if(completed)
        it->markCompleted();
    else
        it->markIncomplete();
    return true;
}

std::optional<todo::Task> todo::TaskHandler::getTask(uint32_t id) const
{
    std::lock_guard<std::mutex> lk(m_);
    auto it = std::find_if(tasks_.begin(), tasks_.end(), [id](const Task &t)
                            { return t.id == id; });
    if (it == tasks_.end())
        return std::nullopt;
    return *it;
}

std::vector<todo::Task> todo::TaskHandler::listTasks() const
{
    std::lock_guard<std::mutex> lk(m_);
    return tasks_;
}

std::vector<todo::Task> todo::TaskHandler::listCompletedTasks() const
{
    std::lock_guard<std::mutex> lk(m_);
    std::vector<Task> result;
    std::copy_if(tasks_.begin(), tasks_.end(), std::back_inserter(result),
                 [](const Task &t) { return t.isCompleted(); });
    return result;
}

std::vector<todo::Task> todo::TaskHandler::listIncompleteTasks() const
{
    std::lock_guard<std::mutex> lk(m_);
    std::vector<Task> result;
    std::copy_if(tasks_.begin(), tasks_.end(), std::back_inserter(result),
                 [](const Task &t) { return !t.isCompleted(); });
    return result;
}

void todo::TaskHandler::clear()
{
    std::lock_guard<std::mutex> lk(m_);
    tasks_.clear();
    nextId_ = 1;
}