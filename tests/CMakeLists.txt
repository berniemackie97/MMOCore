mmocore_ensure_catch2()

add_executable(mmocore_tests
    main.cpp
    test_tick_rate_controller.cpp
    test_application.cpp
    test_client_subsystems.cpp
    test_window_subsystem.cpp
    test_network_manager.cpp
    test_network_protocol.cpp
    test_gameplay_protocol.cpp
)

target_link_libraries(mmocore_tests
    PRIVATE
        Catch2::Catch2WithMain
        mmocore_engine
        mmocore_game_client
        mmocore_game_server
)

include(Catch)
catch_discover_tests(mmocore_tests)
