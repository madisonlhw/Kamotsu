cmake_minimum_required(VERSION 3.16)
project(Kamotsu VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(exiv2 REQUIRED CONFIG NAMES exiv2)
find_package(nlohmann_json 3.12.0 REQUIRED)
find_package(SQLite3 REQUIRED)

add_library(Kamotsu SHARED
	"include/Kamotsu/version.h"
	"src/version.cpp"
	"include/Kamotsu/Models/type_code.h"
	"src/models/type_code.cpp" "include/Kamotsu/Models/model.h" "include/Kamotsu/Helpers/helpers.h" "src/helpers/helpers.cpp" "include/Kamotsu/Models/type_variant.h" "src/models/type_variant.cpp" "include/Kamotsu/Models/airport.h" "src/models/airport.cpp" "include/Kamotsu/Models/airport_spotting_location.h" "src/models/airport_spotting_location.cpp")

target_compile_definitions(Kamotsu PRIVATE KAMOTSU_LIBRARY)
target_compile_definitions(Kamotsu PRIVATE KAMOTSU_VERSION="${PROJECT_VERSION}")

if(WIN32)
    set_target_properties(Kamotsu PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

target_include_directories(Kamotsu PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_link_libraries(Kamotsu PRIVATE Exiv2::exiv2lib nlohmann_json::nlohmann_json SQLite::SQLite3)

add_executable(KamotsuTests tests/main.cpp)
target_link_libraries(KamotsuTests PRIVATE Kamotsu SQLite::SQLite3)
