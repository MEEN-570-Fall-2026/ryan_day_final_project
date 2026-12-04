
add_library(MathHelpers STATIC)
target_sources(MathHelpers
    PRIVATE
        StandardVectorToEigenHelpers.cpp
        StandardVectorMath.cpp
    PUBLIC
        StandardVectorToEigenHelpers.hpp
        StandardVectorMath.hpp
)
target_compile_features(MathHelpers PRIVATE cxx_std_20)

target_link_libraries(MathHelpers
    PUBLIC
        Modeler
        Eigen3::Eigen
)

target_include_directories(MathHelpers
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)