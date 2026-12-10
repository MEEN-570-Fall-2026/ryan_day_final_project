#include "Mesher.hpp"
#include "Mesh.hpp"
#include "Point.hpp"
#include <memory>

std::shared_ptr<Mesh> Mesher::create_mesh(Object3d& geometry, double elementSizeX, double elementSizeY, double elementSizeZ)
{
    std::vector<Point> geometry_vertices = geometry.get_vertices();
    std::vector<std::shared_ptr<Point>> vertexPointers;
    for (Point& vertex : geometry_vertices)
    {
        vertexPointers.push_back(std::make_shared<Point>(vertex));
    }
    MeshPointer meshPtr = std::make_shared<Mesh>(std::move(vertexPointers), elementSizeX, elementSizeY, elementSizeZ);
    meshes.push_back(std::move(meshPtr));
    return meshes.back();
}

RuntimeValue Mesher::invoke(const std::string& method, const std::vector<RuntimeValue>& args)
{
    if (method == "create_mesh" && args.size() == 5)
    {
        auto retrieved = args[1].as<RuntimeValue::CADObjectPointer>();
        auto geometry = std::dynamic_pointer_cast<Object3d>(retrieved);
        if (!geometry)
        {
            throw std::runtime_error("create_mesh expects a 3D geometry object");
        }
        create_mesh(*geometry, args[2].as_number(), args[3].as_number(), args[4].as_number());
        return RuntimeValue{meshes.back()};
    }
    throw std::runtime_error("Unknown Mesher method " + method + " with supplied arguments!");
}

const std::vector<Mesher::MeshPointer> &Mesher::get_meshes() const
{
    return meshes;
}

