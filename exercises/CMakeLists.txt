add_executable(exercise 
    main.cpp 
    lifetime.cpp
    copy_move.cpp
    unique_ownership.cpp
    shared_ownership.cpp
    stl_algorithms.cpp
    polymorphism.cpp
    templates.cpp
)

target_link_libraries(exercise PRIVATE parser analyzer)