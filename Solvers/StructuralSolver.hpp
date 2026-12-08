#ifndef STRUCTURALSOLVER
#define STRUCTURALSOLVER

#include "Solver.hpp"
#include "Mesher.hpp"
#include "loads/PointLoad.hpp"
#include <Eigen/Dense>
#include <Eigen/Sparse>

class StructuralSolver : public Solver {
    public:
        StructuralSolver(Mesher mesher);

        void add_load_to_mesh(std::shared_ptr<Mesh> meshSharedPtr, const PointLoad& load);
        std::vector<PointLoad> get_loads_from_mesh(std::shared_ptr<Mesh> meshSharedPtr);

        enum class StructuralValue 
        {
            STRAIN,
            STRESS
        };

        std::vector<std::unique_ptr<Solution>> solve();

    private:
        std::map<std::shared_ptr<Mesh>, std::vector<PointLoad>> meshLoads;
        


};

#endif