#include "imgbit.h"
#include <QMouseEvent>
#include <QDebug>

ImgBit::ImgBit(QPixmap img, int newX, int newY, int oldX, int oldY, QWidget *parent) : QLabel(parent)
{
  setPixmap(img);
	this->newX = newX;
	this->newY = newY;

	this->oldX = oldX;
	this->oldY = oldY;
}

void ImgBit::mousePressEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    this->raise();
    dragging = true;
    dragOffset = event->pos();
    setCursor(Qt::ClosedHandCursor);
  }
}

void ImgBit::mouseMoveEvent(QMouseEvent *event)
{
  if (dragging && (event->buttons() & Qt::LeftButton)) {
    QPoint globalPos = event->globalPos();
    this->move(globalPos - dragOffset);
  }
}

void ImgBit::mouseReleaseEvent(QMouseEvent *event)
{
  dragging = false;
	setCursor(Qt::ArrowCursor);
	const int RAD = 50;

	if (this->pos().x() < oldX + RAD && this->pos().x() > oldX - RAD && this->pos().y() < oldY + RAD
			&& this->pos().y() > oldY - RAD) {
		this->lower();
		this->move(oldX, oldY);
		emit moveImgBit();
	}
}

