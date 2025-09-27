set(mmocore_game_client_sources
    client/audio_system.cpp
    client/game_client_application.cpp
    client/input_system.cpp
    client/render_system.cpp
    network/protocol.cpp
)

add_library(mmocore_game_client STATIC ${mmocore_game_client_sources})

target_link_libraries(mmocore_game_client
    PUBLIC
        mmocore_engine
)

target_include_directories(mmocore_game_client
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_features(mmocore_game_client PUBLIC cxx_std_23)

if(MSVC)
    target_compile_options(mmocore_game_client PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(mmocore_game_client PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_library(mmocore::game::client ALIAS mmocore_game_client)

set(mmocore_game_server_sources
    server/game_server_application.cpp
    network/protocol.cpp
)

add_library(mmocore_game_server STATIC ${mmocore_game_server_sources})

target_link_libraries(mmocore_game_server
    PUBLIC
        mmocore_engine
)

target_include_directories(mmocore_game_server
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_features(mmocore_game_server PUBLIC cxx_std_23)

if(MSVC)
    target_compile_options(mmocore_game_server PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(mmocore_game_server PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_library(mmocore::game::server ALIAS mmocore_game_server)
