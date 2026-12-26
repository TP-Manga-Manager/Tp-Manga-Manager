cmake_minimum_required(VERSION 3.15)
project(MangaManager LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(manga_etape12
    main.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp Application.cpp
    MediaService.cpp AudioService.cpp ConsoleService.cpp InterfaceConsole.cpp
    JsonManager.cpp
)
if(WIN32)
    target_link_libraries(manga_etape12 PRIVATE shell32 winmm)
endif()
