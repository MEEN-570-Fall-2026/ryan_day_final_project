file(GLOB MATERIALS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/materials/*.cpp"
)

file(GLOB MATERIALS_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/materials/*.hpp"
)

file(GLOB LOADS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/loads/*.cpp"
)

file(GLOB LOADS_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/loads/*.hpp"
)

file(GLOB_RECURSE CONSTRAINTS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/constraints/*.cpp"
)

file(GLOB_RECURSE CONSTRAINTS_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/constraints/*.hpp"
)

file(GLOB_RECURSE SOLUTIONS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/solutions/*.cpp"
)

file(GLOB_RECURSE SOLUTIONS_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/solutions/*.hpp"
)

add_library(Solvers STATIC)
target_sources(Solvers
    PRIVATE
        Solver.cpp
        SolverHelpers.cpp
        StructuralSolverHelpers.cpp
        StructuralSolver.cpp
        ${LOADS_SOURCES}
        ${CONSTRAINTS_SOURCES}
        ${MATERIALS_SOURCES}
        ${SOLUTIONS_SOURCES}
    PUBLIC
        Solver.hpp
        SolverHelpers.hpp
        StructuralSolverHelpers.hpp
        StructuralSolver.hpp
        ${LOADS_HEADERS}
        ${CONSTRAINTS_HEADERS}
        ${MATERIALS_HEADERS}
        ${SOLUTIONS_SOURCES}
        UnassignedMaterialException.hpp
        UnboundedPointException.hpp
        OverlappingConstraintException.hpp
        UnassignedConstraintException.hpp
)
target_compile_features(Solvers PRIVATE cxx_std_20)

target_link_libraries(Solvers
    PUBLIC
        Mesher
        MathHelpers
        Eigen3::Eigen
)

target_include_directories(Solvers
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)