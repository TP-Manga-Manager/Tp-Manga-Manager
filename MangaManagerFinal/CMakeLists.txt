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

option(MANGA_GUI "Construire l'interface graphique Qt 6" ON)
if(MANGA_GUI)
    find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets Multimedia MultimediaWidgets Network)
    add_executable(manga_graphique WIN32
        main_graphique.cpp InterfaceGraphique.cpp InterfaceLecture.cpp ProfilLecture.cpp InterfaceApi.cpp ApiManga.cpp InterfaceAmbiance.cpp
        Manga.cpp Personnage.cpp Bibliotheque.cpp JsonManager.cpp MediaService.cpp
    )
    target_link_libraries(manga_graphique PRIVATE Qt6::Widgets Qt6::Multimedia Qt6::MultimediaWidgets Qt6::Network)
    if(WIN32)
        target_link_libraries(manga_graphique PRIVATE shell32)
    endif()
    if(MSVC)
        target_compile_options(manga_graphique PRIVATE /utf-8)
    endif()
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(test_profils tests/test_profils.cpp ProfilLecture.cpp Manga.cpp Personnage.cpp)
    add_test(NAME profils_et_lecture COMMAND test_profils)
endif()

if(BUILD_TESTING)
    add_executable(test_api tests/test_api.cpp ApiManga.cpp Manga.cpp Personnage.cpp)
    add_test(NAME api_et_cache COMMAND test_api)
endif()

if(BUILD_TESTING)
    add_executable(test_catalogue_complet tests/test_catalogue_complet.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp JsonManager.cpp MediaService.cpp)
    if(WIN32)
        target_link_libraries(test_catalogue_complet PRIVATE shell32)
    endif()
    add_test(NAME catalogue_reel COMMAND test_catalogue_complet "${CMAKE_CURRENT_SOURCE_DIR}/mangas.json")
    set_tests_properties(catalogue_reel PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endif()
