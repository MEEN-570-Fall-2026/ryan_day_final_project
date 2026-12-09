#include "VtkSceneRenderer.hpp"
#include "Point.hpp"
#include "SurfaceTriangle.hpp"
#include "Mesh.hpp"
#include "Point.hpp"
#include "TetrahedraCube.hpp"
#include "solutions/StructuralSolution.hpp"
#include <vtkDoubleArray.h>
#include <vtkPointData.h>
#include <cmath>
#include <stdexcept>
#include <vtkCellData.h>
#include <Eigen/Eigenvalues>

VtkSceneRenderer::VtkSceneRenderer()
{
}

std::vector<vtkSmartPointer<vtkDataSet>> VtkSceneRenderer::render_scene() const
{
    std::vector<vtkSmartPointer<vtkDataSet>> sceneVector;
    for (const auto& sceneObject : sceneObjects)
    {
        renderObject3d(sceneObject.get(), sceneVector);
    }
    for (const auto& meshPtr : meshObjects)
    {
        if (meshPtr)
        {
            sceneVector.push_back(convert_mesh(*meshPtr));
        }
    }
    for (const auto& solution : solutionObjects)
    {
        if (!solution) {
            continue;
        }

        auto structural =
            std::dynamic_pointer_cast<StructuralSolution>(solution);

        if (structural) {
            sceneVector.push_back(renderSolution(*structural));
        }
    }
    return sceneVector;
}

void VtkSceneRenderer::add_objects(const std::vector<RuntimeValue> &args)
{
    for (auto arg : args)
    {
        if (arg.is<RuntimeValue::CADObjectPointer>())
        {
            auto retrieved = arg.as<RuntimeValue::CADObjectPointer>();
            auto storedObject = std::dynamic_pointer_cast<Object3d>(retrieved);
            if (storedObject)
            {
                sceneObjects.push_back(storedObject);
            }
        }
        else if (arg.is<RuntimeValue::MeshPointer>())
        {
            auto retrieved = arg.as<RuntimeValue::MeshPointer>();
            meshObjects.push_back(retrieved);
        }
        else if (arg.is<RuntimeValue::SolutionPointer>())
        {
            auto retrieved = arg.as<RuntimeValue::SolutionPointer>();
            solutionObjects.push_back(retrieved);
        }
        else if (arg.is<RuntimeValue::SolutionsPointers>())
        {
            auto retrieved = arg.as<RuntimeValue::SolutionsPointers>();
            for (std::shared_ptr<Solution> solution : retrieved)
            {
                solutionObjects.push_back(solution);
            }            
        }
    }
}

void VtkSceneRenderer::renderObject3d(Object3d* sceneObject, std::vector<vtkSmartPointer<vtkDataSet>>& sceneVector) const
{
    vtkNew<vtkPoints> vtkPoints;
    vtkNew<vtkCellArray> vtkTriangles;
    for (Point vertex : sceneObject->get_vertices())
    {
        vtkPoints->InsertNextPoint(vertex.x(), vertex.y(), vertex.z());
    }
    for (auto triangleIndices : sceneObject->getSurfaceTriangleIndices())
    {
        vtkTriangles->InsertNextCell(3);
        vtkTriangles->InsertCellPoint(static_cast<vtkIdType>(triangleIndices[0]));
        vtkTriangles->InsertCellPoint(static_cast<vtkIdType>(triangleIndices[1]));
        vtkTriangles->InsertCellPoint(static_cast<vtkIdType>(triangleIndices[2]));
    }
    auto polyData = vtkSmartPointer<vtkPolyData>::New();
    polyData->SetPoints(vtkPoints);
    polyData->SetPolys(vtkTriangles);
    sceneVector.push_back(polyData);
}

vtkSmartPointer<vtkUnstructuredGrid> VtkSceneRenderer::convert_mesh(const Mesh& mesh) const
{
    auto grid = vtkSmartPointer<vtkUnstructuredGrid>::New();
    vtkNew<vtkPoints> vtkPoints;
    std::unordered_map<const Point*, vtkIdType> pointIds;
    for (const auto& point : mesh.get_point_cloud())
    {
        const vtkIdType id =
            vtkPoints->InsertNextPoint(point->x(), point->y(), point->z());
        pointIds.emplace(point.get(), id);
    }
    grid->SetPoints(vtkPoints);
    for (const auto& cube : mesh.get_tetrahedra_cubes())
    {
        for (const auto& tet : cube->get_tetrahedra())
        {
            const auto tetPoints = tet.get_vertices();
            vtkIdType ids[4];
            for (int i = 0; i < 4; ++i)
            {
                ids[i] = pointIds.at(tetPoints[i].get());
            }
            grid->InsertNextCell(VTK_TETRA, 4, ids);
        }
    }
    return grid;
}

vtkSmartPointer<vtkUnstructuredGrid> VtkSceneRenderer::renderSolution(const StructuralSolution& solution) const
{   
    switch (solution.get_display_type()){
        default:
            return render_displacement_magnitude(solution);
        case StructuralSolution::SolutionDisplayType::STRESS_XX:
            return render_stress_xx(solution);
        case StructuralSolution::SolutionDisplayType::STRESS_YY:
            return render_stress_component(solution, 1, "StressYY");
        case StructuralSolution::SolutionDisplayType::STRESS_ZZ:
            return render_stress_component(solution, 2, "StressZZ");
        case StructuralSolution::SolutionDisplayType::MAX_PRINCIPAL:
            return render_max_principal_stress(solution);
    };
}

vtkSmartPointer<vtkUnstructuredGrid> VtkSceneRenderer::render_displacement_magnitude(const StructuralSolution& solution) const
{
    std::shared_ptr<Mesh> mesh = solution.get_mesh();
    double deformationScale = solution.get_deformation_scale();
    const auto& nodes = mesh->get_point_cloud();
    vtkNew<vtkPoints> deformedPoints;
    deformedPoints->SetNumberOfPoints(static_cast<vtkIdType>(nodes.size()));
    auto grid = convert_mesh(*mesh);
    const Eigen::VectorXd displacements = solution.get_displacements();
    vtkNew<vtkDoubleArray> displacementMagnitude;
    displacementMagnitude->SetName("Displacement Magnitude");
    displacementMagnitude->SetNumberOfComponents(1);
    displacementMagnitude->SetNumberOfTuples(
        static_cast<vtkIdType>(nodes.size()));

    for (std::size_t i = 0; i < nodes.size(); ++i)
    {
        const Eigen::Index dof = static_cast<Eigen::Index>(3 * i);
        const double ux = displacements[dof];
        const double uy = displacements[dof + 1];
        const double uz = displacements[dof + 2];

        deformedPoints->SetPoint(
            static_cast<vtkIdType>(i),
            nodes[i]->x() + deformationScale * ux,
            nodes[i]->y() + deformationScale * uy,
            nodes[i]->z() + deformationScale * uz);

        displacementMagnitude->SetValue(
            static_cast<vtkIdType>(i),
            std::sqrt(ux * ux + uy * uy + uz * uz));
    }
    grid->SetPoints(deformedPoints);
    grid->GetPointData()->SetScalars(displacementMagnitude);
    return grid;
}

vtkSmartPointer<vtkUnstructuredGrid> VtkSceneRenderer::render_stress_xx(const StructuralSolution &solution) const
{
    return render_stress_component(solution, 0, "StressXX");
}

vtkSmartPointer<vtkUnstructuredGrid> VtkSceneRenderer::render_stress_component(
    const StructuralSolution& solution, int component, const char* name) const
{
    const auto mesh = solution.get_mesh();
    const auto& nodes = mesh->get_point_cloud();
    const double deformationScale = solution.get_deformation_scale();
    const Eigen::VectorXd displacements = solution.get_displacements();
    const auto stresses = solution.get_stresses();

    auto grid = convert_mesh(*mesh);

    if (stresses.size() != static_cast<std::size_t>(grid->GetNumberOfCells()))
    {
        throw std::runtime_error(
            "The number of stress vectors must match the number of mesh cells.");
    }
    vtkNew<vtkPoints> deformedPoints;
    deformedPoints->SetNumberOfPoints(static_cast<vtkIdType>(nodes.size()));

    for (std::size_t i = 0; i < nodes.size(); ++i)
    {
        const Eigen::Index dof = static_cast<Eigen::Index>(3 * i);
        const double ux = displacements[dof];
        const double uy = displacements[dof + 1];
        const double uz = displacements[dof + 2];

        deformedPoints->SetPoint(
            static_cast<vtkIdType>(i),
            nodes[i]->x() + deformationScale * ux,
            nodes[i]->y() + deformationScale * uy,
            nodes[i]->z() + deformationScale * uz);
    }

    grid->SetPoints(deformedPoints);

    vtkNew<vtkDoubleArray> stressXX;
    stressXX->SetName(name);
    stressXX->SetNumberOfComponents(1);
    stressXX->SetNumberOfTuples(grid->GetNumberOfCells());

    for (vtkIdType cellId = 0; cellId < grid->GetNumberOfCells(); ++cellId)
    {
        stressXX->SetValue(
            cellId,
            stresses[static_cast<std::size_t>(cellId)](component));
    }
    grid->GetCellData()->SetScalars(stressXX);
    return grid;
}

vtkSmartPointer<vtkUnstructuredGrid> VtkSceneRenderer::render_max_principal_stress(
    const StructuralSolution& solution) const
{
    const auto stresses = solution.get_stresses();
    std::vector<Eigen::Matrix<double, 6, 1>> maxPrincipalStresses;
    maxPrincipalStresses.reserve(stresses.size());

    for (const auto& stress : stresses)
    {
        Eigen::Matrix3d tensor;
        tensor << stress(0), stress(3), stress(5),
                  stress(3), stress(1), stress(4),
                  stress(5), stress(4), stress(2);
        Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> solver(tensor, Eigen::EigenvaluesOnly);
        if (solver.info() != Eigen::Success)
        {
            throw std::runtime_error("Could not calculate principal stress values.");
        }
        Eigen::Matrix<double, 6, 1> principal = Eigen::Matrix<double, 6, 1>::Zero();
        principal(0) = solver.eigenvalues()(2);
        maxPrincipalStresses.push_back(principal);
    }
    const auto mesh = solution.get_mesh();
    const auto& nodes = mesh->get_point_cloud();
    const double deformationScale = solution.get_deformation_scale();
    const Eigen::VectorXd displacements = solution.get_displacements();
    auto grid = convert_mesh(*mesh);
    if (maxPrincipalStresses.size() != static_cast<std::size_t>(grid->GetNumberOfCells()))
    {
        throw std::runtime_error("The number of stress vectors must match the number of mesh cells.");
    }
    vtkNew<vtkPoints> deformedPoints;
    deformedPoints->SetNumberOfPoints(static_cast<vtkIdType>(nodes.size()));
    for (std::size_t i = 0; i < nodes.size(); ++i)
    {
        const Eigen::Index dof = static_cast<Eigen::Index>(3 * i);
        deformedPoints->SetPoint(static_cast<vtkIdType>(i),
            nodes[i]->x() + deformationScale * displacements[dof],
            nodes[i]->y() + deformationScale * displacements[dof + 1],
            nodes[i]->z() + deformationScale * displacements[dof + 2]);
    }
    grid->SetPoints(deformedPoints);

    vtkNew<vtkDoubleArray> maxPrincipal;
    maxPrincipal->SetName("MaxPrincipalStress");
    maxPrincipal->SetNumberOfComponents(1);
    maxPrincipal->SetNumberOfTuples(grid->GetNumberOfCells());
    for (vtkIdType cellId = 0; cellId < grid->GetNumberOfCells(); ++cellId)
    {
        maxPrincipal->SetValue(cellId, maxPrincipalStresses[static_cast<std::size_t>(cellId)](0));
    }
    grid->GetCellData()->SetScalars(maxPrincipal);
    return grid;
}
