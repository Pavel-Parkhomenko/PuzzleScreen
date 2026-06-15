#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QScreen>
#include <QPixmap>
#include <QDateTime>
#include <QDir>
#include <QDebug>
#include <QVector>

#include <imgbit.h>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
  Q_OBJECT

  public:
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

  private:
  Ui::MainWindow *ui;
  QVector<ImgBit*> imgBitsS;
  QVector<QPoint> oldPoints;
  QVector<QPoint> newPoints;
	QPixmap screenshot;
	QVector<ImgBit *> imgBitsSCopy;

	private slots:
	void moveImgBit_slot();
};
#endif // MAINWINDOW_H
