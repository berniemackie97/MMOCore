add_executable(mmocore_client
    client/main.cpp
)

target_link_libraries(mmocore_client PRIVATE mmocore_game_client)

target_compile_features(mmocore_client PRIVATE cxx_std_23)

if(MSVC)
    target_compile_options(mmocore_client PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(mmocore_client PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(mmocore_server
    server/main.cpp
)

target_link_libraries(mmocore_server PRIVATE mmocore_game_server)

target_compile_features(mmocore_server PRIVATE cxx_std_23)

if(MSVC)
    target_compile_options(mmocore_server PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(mmocore_server PRIVATE -Wall -Wextra -Wpedantic)
endif()
