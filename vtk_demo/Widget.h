#ifndef WIDGET_H
#define WIDGET_H

#include <QVTKOpenGLNativeWidget.h>

#include <QPointer>
#include <QWidget>

class Widget : public QWidget {
  Q_OBJECT

 public:
  Widget(QWidget *parent = nullptr);
  ~Widget();

 public slots:
  void SlotExit();

 private:
  void InitUi();

 private:
  QPointer<QVTKOpenGLNativeWidget> qvtk_widget_;
  QPointer<QAction> action_open_file_;
  QPointer<QAction> action_exit_;
  QPointer<QAction> action_print_;
  QPointer<QAction> action_save_;
};
#endif  // WIDGET_H
