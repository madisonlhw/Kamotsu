cmake_minimum_required(VERSION 3.16)
project(Kamotsu VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(exiv2 REQUIRED CONFIG NAMES exiv2)
find_package(SQLite3 REQUIRED)

if(TARGET SQLite3::SQLite3)
    set(KAMOTSU_SQLITE3_TARGET SQLite3::SQLite3)
elseif(TARGET SQLite::SQLite3)
    set(KAMOTSU_SQLITE3_TARGET SQLite::SQLite3)
else()
    message(FATAL_ERROR "FindSQLite3 did not provide a supported SQLite3 target")
endif()

add_library(Kamotsu SHARED
        include/Kamotsu/version.h
        src/version.cpp
        include/Kamotsu/definition.h
        include/Kamotsu/helpers.h
        src/helpers.cpp
        include/Kamotsu/Models/kamotsu_model.h
        include/Kamotsu/Models/type_code.h
        src/models/type_code.cpp
        include/Kamotsu/Models/type_code_variant.h
        src/models/type_code_variant.cpp
        include/Kamotsu/Models/airline.h
        src/models/airline.cpp
        include/Kamotsu/Models/special_livery.h
        src/models/special_livery.cpp
        include/Kamotsu/Models/spotting_location.h
        src/models/spotting_location.cpp
        include/Kamotsu/Models/airport.h
        src/models/airport.cpp
)

target_compile_definitions(Kamotsu PRIVATE KAMOTSU_LIBRARY)
target_compile_definitions(Kamotsu PRIVATE KAMOTSU_VERSION="${PROJECT_VERSION}")

if(WIN32)
    set_target_properties(Kamotsu PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

target_include_directories(Kamotsu PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(Kamotsu PRIVATE Exiv2::exiv2lib ${KAMOTSU_SQLITE3_TARGET})

#add_executable(KamotsuTests tests/main.cpp)
#target_link_libraries(KamotsuTests PRIVATE Kamotsu ${KAMOTSU_SQLITE3_TARGET})