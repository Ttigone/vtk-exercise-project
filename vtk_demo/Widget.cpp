#include "Widget.h"

#include <vtkAxis.h>
#include <vtkChartXY.h>
#include <vtkContextView.h>
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkIntArray.h>
#include <vtkNamedColors.h>
#include <vtkNew.h>
#include <vtkPlot.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkTable.h>
#include <vtkTextProperty.h>
#include <vtkVersion.h>

#include <QAction>
#include <QToolBar>
#include <QVBoxLayout>
#include <array>
#include <iostream>
#include <string>

#include "./ui_Widget.h"

#if VTK_VERSION_NUMBER >= 90000000000ULL
#define VTK900 1
#endif

namespace {
// 12 个数据
// Monthly circulation data.
int data_2008[] = {10822, 10941, 9979,  10370, 9460, 11228,
                   15093, 12231, 10160, 9816,  9384, 7892};
int data_2009[] = {9058,  9474,  9979,  9408, 8900, 11569,
                   14688, 12231, 10294, 9585, 8957, 8590};
int data_2010[] = {9058,  10941, 9979,  10270, 8900, 11228,
                   14688, 12231, 10160, 9585,  9384, 8590};
}  // namespace

Widget::Widget(QWidget* parent) : QWidget(parent) {
  InitUi();
  vtkNew<vtkGenericOpenGLRenderWindow> render_window;

  qvtk_widget_->setRenderWindow(render_window);

  vtkNew<vtkNamedColors> colors;
  vtkColor3d backgroundColor = colors->GetColor3d("Seashell");
  vtkColor3d axisColor = colors->GetColor3d("Black");
  vtkColor3d titleColor = colors->GetColor3d("MidnightBlue");

  vtkNew<vtkChartXY> chart;
  // x 轴
  vtkAxis* xAxis = chart->GetAxis(vtkAxis::BOTTOM);
  xAxis->SetTitle("Monthly");
  xAxis->GetTitleProperties()->SetColor(axisColor.GetData());
  xAxis->GetTitleProperties()->SetFontSize(16);
  xAxis->GetTitleProperties()->ItalicOn();
  xAxis->GetLabelProperties()->SetColor(axisColor.GetData());
  xAxis->SetGridVisible(true);
  xAxis->GetGridPen()->SetColor(colors->GetColor4ub("Black"));

  // y 轴
  vtkAxis* yAxis = chart->GetAxis(vtkAxis::LEFT);
  yAxis->SetTitle("Circulation");
  yAxis->GetTitleProperties()->SetColor(axisColor.GetData());
  yAxis->GetTitleProperties()->SetFontSize(16);
  yAxis->GetTitleProperties()->ItalicOn();
  yAxis->GetLabelProperties()->SetColor(axisColor.GetData());
  yAxis->SetGridVisible(true);
  yAxis->GetGridPen()->SetColor(colors->GetColor4ub("Black"));

  // 图表标题
  chart->SetTitle("Circulation 2008, 2009, 2010");
  chart->GetTitleProperties()->SetFontSize(24);
  chart->GetTitleProperties()->SetColor(titleColor.GetData());
  chart->GetTitleProperties()->BoldOn();

  vtkNew<vtkContextView> view;
  view->SetRenderWindow(render_window);  // 设置渲染的窗口
  view->GetRenderer()->SetBackground(backgroundColor.GetData());
  view->GetRenderWindow()->SetSize(640, 480);
  view->GetScene()->AddItem(chart);  // 场景上添加图表

  // 表格数据
  vtkNew<vtkTable> table;

  vtkNew<vtkIntArray> arrMonth;
  arrMonth->SetName("Month");
  table->AddColumn(arrMonth);  // 添加 Month 列

  vtkNew<vtkIntArray> arr2008;
  arr2008->SetName("2008");
  table->AddColumn(arr2008);

  vtkNew<vtkIntArray> arr2009;
  arr2009->SetName("2009");
  table->AddColumn(arr2009);

  vtkNew<vtkIntArray> arr2010;
  arr2010->SetName("2010");
  table->AddColumn(arr2010);

  table->SetNumberOfRows(12);
  for (int i = 0; i < 12; i++) {
    table->SetValue(i, 0, i + 1);  // 月
    table->SetValue(i, 1, data_2008[i]);
    table->SetValue(i, 2, data_2009[i]);
    table->SetValue(i, 3, data_2010[i]);
  }

  // 添加线的颜色
  vtkPlot* line = 0;

  line = chart->AddPlot(vtkChart::BAR);
  line->SetInputData(table, 0, 1);
  auto rgba = colors->GetColor4ub("YellowGreen");
  line->SetColor(rgba[0], rgba[1], rgba[2], rgba[3]);

  line = chart->AddPlot(vtkChart::BAR);
  line->SetInputData(table, 0, 2);
  rgba = colors->GetColor4ub("Salmon");
  line->SetColor(rgba[0], rgba[1], rgba[2], rgba[3]);

  line = chart->AddPlot(vtkChart::BAR);
  line->SetInputData(table, 0, 3);
  rgba = colors->GetColor4ub("CornflowerBlue");
  line->SetColor(rgba[0], rgba[1], rgba[2], rgba[3]);

  view->GetRenderWindow()->SetMultiSamples(0);

  view->SetInteractor(qvtk_widget_->interactor());
  qvtk_widget_->setRenderWindow(view->GetRenderWindow());

  // Set up action signals and slots.
  connect(action_exit_, &QAction::triggered, this, &Widget::SlotExit);
}

Widget::~Widget() {}

void Widget::SlotExit() { qDebug() << "Exiting"; }

void Widget::InitUi() {
  QPointer<QVBoxLayout> main_layout = new QVBoxLayout;

  action_open_file_ = new QAction("打开");
  action_exit_ = new QAction("退出");
  action_print_ = new QAction("打印");
  action_save_ = new QAction("保存");

  QPointer<QHBoxLayout> action_layout = new QHBoxLayout;

  QPointer<QToolBar> toolbar = new QToolBar;

  toolbar->addAction(action_open_file_);
  toolbar->addAction(action_exit_);
  toolbar->addAction(action_print_);
  toolbar->addAction(action_save_);

  action_layout->addWidget(toolbar);

  main_layout->addLayout(action_layout);

  qvtk_widget_ = new QVTKOpenGLNativeWidget();
  main_layout->addWidget(qvtk_widget_);

  this->setLayout(main_layout);

  this->resize(800, 480);
}
