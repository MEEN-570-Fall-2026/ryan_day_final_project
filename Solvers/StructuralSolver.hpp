#ifndef STRUCTURALSOLVER
#define STRUCTURALSOLVER

#include "Solver.hpp"
#include "Mesher.hpp"
#include "loads/PointLoad.hpp"
#include <Eigen/Dense>
#include <Eigen/Sparse>

class StructuralSolver : public Solver {
    public:
        StructuralSolver(Mesher& mesher);

        void add_load_to_mesh(std::shared_ptr<Mesh> meshSharedPtr, const PointLoad& load);
        std::vector<PointLoad> get_loads_from_mesh(std::shared_ptr<Mesh> meshSharedPtr);
        std::vector<std::shared_ptr<Solution>> solve();

        RuntimeValue invoke(const std::string& method, const std::vector<RuntimeValue>& args);

    private:
        std::map<std::shared_ptr<Mesh>, std::vector<PointLoad>> meshLoads;
        std::shared_ptr<Solution> solve_single_mesh(std::shared_ptr<Mesh> mesh);
        


};

#endif