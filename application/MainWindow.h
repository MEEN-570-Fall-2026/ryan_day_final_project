#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVTKOpenGLNativeWidget.h>
#include <vtkSmartPointer.h>
#include <vtkConeSource.h>
#include <QGridLayout>
#include "Parser.hpp"
#include "Interpreter.hpp"
#include "Context.hpp"
#include "VtkSceneRenderer.hpp"
#include "ConsoleLogger.hpp"
#include <memory>
#include <string>
#include "Mesher.hpp"

namespace Ui {
  class MainWindow;
}

class vtkDataObject;
class vtkDataSet;
class vtkDataSetMapper;
class vtkLookupTable;
class vtkUnstructuredGrid;

class MainWindow : public QMainWindow
{
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = 0);
  ~MainWindow();

private:
  void setup_vtk_pipeline(VtkSceneRenderer* viewer);
  void add_scene_to_renderer(vtkDataSet* scene, bool& displacementLegendAdded, bool& stressLegendAdded);
  void add_mesh_edges(vtkUnstructuredGrid* grid);
  bool configure_displacement_result(vtkUnstructuredGrid* grid, vtkDataSetMapper* mapper, bool& legendAdded);
  bool configure_stress_result(vtkUnstructuredGrid* grid, vtkDataSetMapper* mapper, bool& legendAdded);
  void add_scalar_legend(vtkLookupTable* lookupTable, const std::string& title);
  void setup_menu_bar();
  void setup_connections();
  void open_sample(const QString& filename);
  void open_file();
  void display_file(QString filename);
  void new_file();
  void run_code();
  void save_as();
  void save_file();
  Ui::MainWindow* ui;
  QVTKOpenGLNativeWidget* mQVtkWidget;

  vtkSmartPointer<vtkPolyData> mConeSource;
  vtkSmartPointer<vtkRenderer> mRenderer;
  QString openedFile;

  Parser parser;
  std::unique_ptr<Context> context = std::make_unique<Context>(
      std::make_shared<VtkSceneRenderer>(), std::make_shared<Mesher>());
  Interpreter interpreter{context.get()};

  std::unique_ptr<ConsoleLogger> logger;
};

#endif // MAINWINDOW_H
