project(RickAndMortyExplorerLib LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Core)
find_package(Qt5 REQUIRED COMPONENTS Core)
find_package(Qt5 REQUIRED COMPONENTS Core)
find_package(Qt5 REQUIRED COMPONENTS Network)

add_library(
  ${PROJECT_NAME} SHARED
  include/dto/characterdto.h
  src/dto/characterdto.cpp
  include/dto/episodedto.h
  src/dto/episodedto.cpp
  include/service/episodeservice.h
  src/service/episodeservice.cpp
  include/service/characterservice.h
  src/service/characterservice.cpp
  include/service/api/rickandmortyapi.h src/service/api/rickandmortyapi.cpp)

target_link_libraries(RickAndMortyExplorerLib PRIVATE Qt5::Core)
target_link_libraries(RickAndMortyExplorerLib PRIVATE Qt5::Core)
target_link_libraries(RickAndMortyExplorerLib PRIVATE Qt5::Core)
target_link_libraries(RickAndMortyExplorerLib PRIVATE Qt5::Network)

target_include_directories(${PROJECT_NAME}
                           PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_definitions(${PROJECT_NAME} PRIVATE RME_LIBRARY)
