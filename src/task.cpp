#include "./inc/taskHandler.hpp"

void todo::Task::setTitle(const std::string &newTitle)
{
    title = newTitle;
}

void todo::Task::setDescription(const std::string &newDescription)
{
    description = newDescription;
}

void todo::Task::setDueDate(time_t newDueDate)
{
    dueDate = newDueDate;
}

void todo::Task::markCompleted()
{
    completed = true;
    progressing = false;
}

void todo::Task::markIncomplete()
{
    completed = false;
    progressing = true;
}

void todo::Task::startProgress()
{
    progressing = true;
}
