#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QGridLayout>
#include <random>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
	ui->setupUi(this);
	this->setMenuBar(nullptr);
	this->setStatusBar(nullptr);
	//  setAttribute(Qt::WA_TranslucentBackground);
	this->setStyleSheet("background-color: green;");

  QGridLayout* grid = new QGridLayout;
  grid->setSpacing(0);
	grid->setMargin(0);

  QScreen *screen = QGuiApplication::primaryScreen();
  screenshot = screen->grabWindow(0);

  const int CNT_BITS = 24; // 4 на 6
  const int SCREEN_W = screenshot.width();
  const int SCREEN_H = screenshot.height();

  int w = SCREEN_W / 6;
  int h = SCREEN_H / 4;

  int px = 0;
  int py = 0;

	for (int i = 0; i < CNT_BITS; i++) {
		QPixmap img = screenshot.copy(px, py, w, h);
		ImgBit *imgBit = new ImgBit(img, 0, 0, px, py);
		connect(imgBit, &ImgBit::moveImgBit, this, &MainWindow::moveImgBit_slot);
		imgBitsS.push_back(imgBit);

		oldPoints.push_back(QPoint(px, py));
    px += w;
		if (px >= SCREEN_W) {
			py += h;
			px = 0;
		}
	}

	imgBitsSCopy = imgBitsS;
	std::random_device rd;
	std::mt19937 g(rd());
	std::shuffle(imgBitsSCopy.begin(), imgBitsSCopy.end(), g);

  int cols = 6;
	for (int i = 0; i < imgBitsSCopy.size(); ++i) {
    int row = i / cols;
    int col = i % cols;
		grid->addWidget(imgBitsSCopy[i], row, col);
	}

	centralWidget()->setLayout(grid);
	showFullScreen();
}

MainWindow::~MainWindow()
{
	delete ui;
}

void MainWindow::moveImgBit_slot()
{
	QObject *s = sender();
	if (auto *imgBit = qobject_cast<ImgBit *>(s)) {
		for (auto &img : imgBitsSCopy) {
			if (img->pos().x() == imgBit->pos().x() && img->pos().y() == imgBit->pos().y()) {
				if (s == img) {
					continue;
				}

				img->move(img->pos().x() + 100, img->pos().y() - 100);
			}
		}
	}
}

