# AI Development Log

---

The general purpose of AI in this project was as a faster google search for learning the math behind solvers. At the end of the project AI was used to adjust my code to fit the Clean Code guidelines outlined by the course and to check for memory leaks.

Initially, I wrote all tests, however, about halfway through this project, I realized that I was spending a significant amount of time writing unit tests that AI could write perfectly well. I began to make a shift towards writing a few tests myself, then having AI write additional unit tests. I found that as AI wrote unit tests it was able to cover more cases that I would alone and it helped my code be more robust when I implemented it do to the increased number of cases tested. Below is a list of the following tests files where AI was used to generate some of the tests:

* StructuralSolver_unittests.cpp
* StructuralSolver_integrationtests.cpp
* SolverTests/
    * Barycentric_unittests.cpp
    * DegreesOfFreedom_unittests.cpp
    * DistributedVector_unittests.cpp
    * ElementStiffnessMatrix_unittests.cpp
    * FreeAndConstrainedStiffnessMatrix_unitests.cpp
    * FreeAndFullDisplacements_unittests.cpp
    * GlobalDegreesOfFreedom_unittests.cpp
    * GlibalForceVector_unittests.cpp
    * GlobalStiffnessMatrix_unittests.cpp
    * StrainDisplacementMatrix_unittests.cpp
    * StressStrainAndRecations_unittests.cpp
    * TetPointExcapsulation_unittests.cpp

The output of any AI generated code or tests was extensively checked to ensure code accuracy. For tests, the math itself was checked. For code quality changes, tests were run to verify that code functionality did not change.