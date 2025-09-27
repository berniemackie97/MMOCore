include(FetchContent)

option(MMOCore_ENABLE_VULKAN "Build MMOCore with Vulkan renderer support" ON)
option(MMOCore_ENABLE_SDL "Build MMOCore with SDL2 window backend" ON)

function(mmocore_ensure_catch2)
    if(TARGET Catch2::Catch2WithMain)
        return()
    endif()

    FetchContent_Declare(
        catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.0
    )

    FetchContent_MakeAvailable(catch2)

    set(mmocore_catch2_module_path "${CMAKE_MODULE_PATH};${catch2_SOURCE_DIR}/extras")
    set(CMAKE_MODULE_PATH "${mmocore_catch2_module_path}" PARENT_SCOPE)
    set(CMAKE_MODULE_PATH "${mmocore_catch2_module_path}")
endfunction()

function(mmocore_configure_vulkan)
    if(MMOCore_ENABLE_VULKAN)
        find_package(Vulkan QUIET)
        if(Vulkan_FOUND)
            set(MMOCORE_HAS_VULKAN TRUE PARENT_SCOPE)
            set(MMOCORE_HAS_VULKAN TRUE)
        else()
            set(MMOCORE_HAS_VULKAN FALSE PARENT_SCOPE)
            set(MMOCORE_HAS_VULKAN FALSE)
            message(WARNING "Vulkan support requested but Vulkan SDK not found. Falling back to null renderer.")
        endif()
    else()
        set(MMOCORE_HAS_VULKAN FALSE PARENT_SCOPE)
        set(MMOCORE_HAS_VULKAN FALSE)
    endif()
endfunction()

function(mmocore_configure_sdl)
    if(MMOCore_ENABLE_SDL)
        find_package(SDL2 QUIET)
        if(NOT SDL2_FOUND)
            FetchContent_Declare(
                SDL2
                GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
                GIT_TAG release-2.30.9
            )
            FetchContent_MakeAvailable(SDL2)
            if(TARGET SDL2::SDL2)
                set(SDL2_FOUND TRUE)
            endif()
        endif()

        if(SDL2_FOUND OR TARGET SDL2::SDL2)
            set(MMOCORE_HAS_SDL TRUE PARENT_SCOPE)
            set(MMOCORE_HAS_SDL TRUE)
        else()
            message(WARNING "SDL2 requested but could not be located. Falling back to null window backend.")
            set(MMOCORE_HAS_SDL FALSE PARENT_SCOPE)
            set(MMOCORE_HAS_SDL FALSE)
        endif()
    else()
        set(MMOCORE_HAS_SDL FALSE PARENT_SCOPE)
        set(MMOCORE_HAS_SDL FALSE)
    endif()
endfunction()
