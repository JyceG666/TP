cmake_minimum_required(VERSION 3.28)
project(CMakeSFMLProject LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(main main.cpp
        vecteur.h
        matrix.h
        WordSearch.cpp
        WordSearch.h
        Letter.cpp
        Letter.h
        Word.cpp
        Word.h
        Drawable.cpp
        Drawable.h
        UserInput.cpp
        UserInput.h
        Button.cpp
        Button.h
        Assets.cpp
        Assets.h
        LoadButton.cpp
        LoadButton.h
        LoadDialog.cpp
        LoadDialog.h
        TextInput.cpp
        TextInput.h
        SolveButton.cpp
        SolveButton.h
        MatrixPosition.cpp
        MatrixPosition.h
        ResetButton.cpp
        ResetButton.h)
target_compile_features(main PRIVATE cxx_std_17)
target_link_libraries(main PRIVATE SFML::Graphics)
