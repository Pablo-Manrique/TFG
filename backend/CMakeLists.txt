cmake_minimum_required(VERSION 3.14)
project(NeunBackendSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Flags de optimización (sin ruta local hardcodeada)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2")

# Descarga automáticamente tu fork de neun desde GitHub al hacer 'cmake ..'
include(FetchContent)
FetchContent_Declare(
    neun
    GIT_REPOSITORY https://github.com/Pablo-Manrique/Neun.git
    GIT_TAG        paramNames
)
FetchContent_MakeAvailable(neun)

# Añade src/ y TODOS los subdirectorios de cabeceras de neun
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${neun_SOURCE_DIR}/include
    ${neun_SOURCE_DIR}/models
    ${neun_SOURCE_DIR}/integrators
    ${neun_SOURCE_DIR}/wrappers
    ${neun_SOURCE_DIR}/concepts
    ${neun_SOURCE_DIR}/archetypes
)

# Executables
# add_executable(synapse synapse/synapse.cpp)
# add_executable(chemicalSynapse synapse/chemicalSynapse.cpp)
# add_executable(linskerSynapse synapse/linskerSynapse.cpp)
# add_executable(STDPSynapse synapse/STDPSynapse.cpp)
add_executable(BistableRulkovMap src/BistableRulkovMap.cpp)
# add_executable(FerdoMap src/FerdoMap.cpp)
add_executable(HindmarshRose src/HindmarshRose.cpp)
add_executable(HodgkinHuxley src/HodgkinHuxley.cpp)
add_executable(Izhikevich src/Izhikevich.cpp)
add_executable(Matsuoka src/Matsuoka.cpp)
# add_executable(RowatSelverston src/RowatSelverston.cpp)
add_executable(RulkovMap src/RulkovMap.cpp)
# add_executable(SimpleOscillator src/SimpleOscillator.cpp)
add_executable(Vavoulis src/Vavoulis.cpp)
add_executable(VavoulisCGC src/VavoulisCGC.cpp)
add_executable(VavoulisCGCQ10 src/VavoulisCGCQ10.cpp)