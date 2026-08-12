add_library(task_library
    task.cpp
    taskHandler.cpp
    ./inc/taskHandler.hpp
)

target_include_directories(task_library PUBLIC ./inc)
