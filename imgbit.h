#ifndef IMGBIT_H
#define IMGBIT_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>

class ImgBit : public QLabel
{
  Q_OBJECT

public:
	explicit ImgBit(QPixmap img, int newX, int newY, int oldX, int oldY, QWidget *parent = nullptr);

protected:
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;

private:
  QPixmap img;
	int newX;
	int newY;

	int oldX;
	int oldY;

  bool dragging = false;
	QPoint dragOffset;

signals:
	void moveImgBit();
};

#endif // IMGBIT_H
