add_library(Mesher STATIC)
target_sources(Mesher
    PRIVATE
        Mesher.cpp
        Mesh.cpp
        Tetrahedron.cpp
        TetrahedraCube.cpp
    PUBLIC
        Mesher.hpp
        Mesh.hpp
        Tetrahedron.hpp
        TetrahedraCube.hpp
        DegenerateTetrahedronException.hpp
)
target_compile_features(Mesher PRIVATE cxx_std_20)

target_link_libraries(Mesher
    PUBLIC
        Modeler
        Interpreter
        MathHelpers
        Eigen3::Eigen
        
)

target_include_directories(Mesher
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)