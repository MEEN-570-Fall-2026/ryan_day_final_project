#include "gtest/gtest.h"
#include "Mesh.hpp"
#include "Mesher.hpp"
#include "Tetrahedron.hpp"
#include "SolverHelpers.hpp"
#include <Eigen/Dense>
#include "StructuralSolver.hpp"
#include "StructuralSolverHelpers.hpp"


namespace
{
    std::shared_ptr<Mesh> make_unit_cube_mesh()
    {
        Cube cube{1.0, 1.0, 1.0};
        Mesher mesher;
        return mesher.create_mesh(cube, 1.0, 1.0, 1.0);
    }
}

TEST(GlobalStiffnessMatrix, GivenTwoTetrahedraSharingNodes_WhenAssembling_ExpectContributionsToBeSummed)
{
    auto mesh = make_unit_cube_mesh();
    const auto& nodes = mesh->get_point_cloud();

    Tetrahedron tetA{std::vector<std::shared_ptr<Point>>{
        nodes[0], nodes[1], nodes[2], nodes[4]
    }};
    Tetrahedron tetB{std::vector<std::shared_ptr<Point>>{
        nodes[7], nodes[4], nodes[1], nodes[2]
    }};

    Eigen::Matrix<double, 12, 12> stiffnessA;
    stiffnessA.setZero();
    stiffnessA(3, 3) = 5.0;   
    stiffnessA(3, 6) = 2.0;  
    stiffnessA(6, 3) = 2.0;

    Eigen::Matrix<double, 12, 12> stiffnessB;
    stiffnessB.setZero();
    stiffnessB(6, 6) = 7.0; 
    stiffnessB(6, 9) = 3.0; 
    stiffnessB(9, 6) = 3.0;

    std::vector<Tetrahedron> tets{tetA, tetB};
    std::vector<Eigen::Matrix<double, 12, 12>> elementStiffnesses{
        stiffnessA, stiffnessB
    };

    const auto globalStiffness =
        StructuralSolverHelpers::assemble_global_stiffness_matrix(
            *mesh, tets, elementStiffnesses);

    EXPECT_DOUBLE_EQ(globalStiffness.coeff(3, 3), 12.0);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(3, 6), 5.0);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(6, 3), 5.0);
}

TEST(GlobalStiffnessMatrix, GivenOneTetrahedron_WhenAssembling_ExpectElementEntriesAtMappedGlobalDofs)
{
    Cube cube{1.0, 1.0, 1.0};
    Mesher mesher;
    std::shared_ptr<Mesh> mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);

    const auto& nodes = mesh->get_point_cloud();
    Tetrahedron tet{std::vector<std::shared_ptr<Point>>{
        nodes[0], nodes[1], nodes[2], nodes[4]
    }};

    Eigen::Matrix<double, 12, 12> elementStiffness;

    elementStiffness.setZero();
    elementStiffness(0, 0) = 10.0;
    elementStiffness(0, 1) = 2.0;
    elementStiffness(1, 0) = 2.0;
    elementStiffness(0, 11) = 3.0;
    elementStiffness(11, 0) = 3.0;
    elementStiffness(11, 11) = 7.0;

    std::vector<Eigen::Matrix<double, 12, 12>> elementStiffnesses{elementStiffness};
    const auto globalStiffness = StructuralSolverHelpers::assemble_global_stiffness_matrix(
        *mesh,
        std::vector<Tetrahedron>{tet},
        elementStiffnesses
    );

    ASSERT_EQ(globalStiffness.rows(), 24);
    ASSERT_EQ(globalStiffness.cols(), 24);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(0, 0), 10.0);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(0, 1), 2.0);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(1, 0), 2.0);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(0, 14), 3.0);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(14, 0), 3.0);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(14, 14), 7.0);
    EXPECT_DOUBLE_EQ(globalStiffness.coeff(9, 9), 0.0);
}

TEST(GlobalStiffnessMatrix, GivenNoTetrahedra_WhenAssembling_ExpectSizedZeroMatrix)
{
   auto mesh = make_unit_cube_mesh();

   std::vector<Tetrahedron> tets;
   std::vector<Eigen::Matrix<double, 12, 12>> elementStiffnesses;

   const auto globalStiffness =
       StructuralSolverHelpers::assemble_global_stiffness_matrix(
           *mesh, tets, elementStiffnesses);

   EXPECT_EQ(globalStiffness.rows(), 24);
   EXPECT_EQ(globalStiffness.cols(), 24);
   EXPECT_EQ(globalStiffness.nonZeros(), 0);
}

TEST(GlobalStiffnessMatrix, GivenSymmetricElementMatrix_WhenAssembling_ExpectGlobalMatrixToBeSymmetric)
{
   auto mesh = make_unit_cube_mesh();
   const auto& nodes = mesh->get_point_cloud();

   Tetrahedron tet{std::vector<std::shared_ptr<Point>>{
       nodes[0], nodes[1], nodes[2], nodes[4]
   }};

   Eigen::Matrix<double, 12, 12> elementStiffness;
   for (int row = 0; row < 12; ++row) {
       for (int col = 0; col < 12; ++col) {
           elementStiffness(row, col) = row + col + 1.0;
       }
   }

   std::vector<Tetrahedron> tets{tet};
   std::vector<Eigen::Matrix<double, 12, 12>> elementStiffnesses{
       elementStiffness
   };

   const auto globalStiffness =
       StructuralSolverHelpers::assemble_global_stiffness_matrix(
           *mesh, tets, elementStiffnesses);

   Eigen::SparseMatrix<double> transposed = globalStiffness.transpose();
   EXPECT_TRUE((globalStiffness - transposed).norm() < 1e-12);
}

TEST(GlobalStiffnessMatrix, GivenMismatchedTetrahedronAndMatrixCounts_WhenAssembling_ExpectInvalidArgument)
{
   auto mesh = make_unit_cube_mesh();
   const auto& nodes = mesh->get_point_cloud();

   Tetrahedron tet{std::vector<std::shared_ptr<Point>>{
       nodes[0], nodes[1], nodes[2], nodes[4]
   }};

   Eigen::Matrix<double, 12, 12> elementStiffness;
   elementStiffness.setZero();

   std::vector<Tetrahedron> tets{tet, tet};
   std::vector<Eigen::Matrix<double, 12, 12>> elementStiffnesses{
       elementStiffness
   };

   EXPECT_THROW(
       StructuralSolverHelpers::assemble_global_stiffness_matrix(
           *mesh, tets, elementStiffnesses),
       std::invalid_argument
   );
}

TEST(GlobalStiffnessMatrix, GivenLargerMesh_WhenAssembling_ExpectMatrixSizedForThreeDofsPerNode)
{
   Cube cube{2.0, 1.0, 1.0};
   Mesher mesher;
   auto mesh = mesher.create_mesh(cube, 1.0, 1.0, 1.0);

   ASSERT_EQ(mesh->get_point_cloud().size(), 12);

   const auto& nodes = mesh->get_point_cloud();
   Tetrahedron tet{std::vector<std::shared_ptr<Point>>{
       nodes[1], nodes[2], nodes[4], nodes[7]
   }};

   Eigen::Matrix<double, 12, 12> elementStiffness;
   elementStiffness.setZero();
   elementStiffness(0, 0) = 5.0;

   std::vector<Tetrahedron> tets{tet};
   std::vector<Eigen::Matrix<double, 12, 12>> elementStiffnesses{
       elementStiffness
   };

   const auto globalStiffness =
       StructuralSolverHelpers::assemble_global_stiffness_matrix(
           *mesh, tets, elementStiffnesses);

   EXPECT_EQ(globalStiffness.rows(), 36);
   EXPECT_EQ(globalStiffness.cols(), 36);
   EXPECT_DOUBLE_EQ(globalStiffness.coeff(3, 3), 5.0);
}