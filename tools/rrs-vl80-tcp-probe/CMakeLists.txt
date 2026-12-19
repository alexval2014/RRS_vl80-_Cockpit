add_executable(rrs-vl80-tcp-probe main.cpp)
target_link_libraries(rrs-vl80-tcp-probe PRIVATE network Qt6::Network)
