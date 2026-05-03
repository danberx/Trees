#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QPushButton>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsItem>
#include <QLabel>
#include <QPalette>
#include <QLineEdit>
#include <QWidget>
#include <string>
#include <QKeyEvent>
#include <QGraphicsSceneEvent>
namespace Ui {
	class MainWindow;
}

class MainWindow : public QMainWindow
{
	Q_OBJECT
public:
	explicit MainWindow(QWidget* parent = nullptr);

private slots:
	void make_avl();
	void make_rb();
	void make_tr();
	void make_sp();
	void go_back();
	void insert_one();
	void add_n();
	void plus_scale();
	void minus_scale();
	void delete_one();

 protected:
	 void keyPressEvent(QKeyEvent* ev);
	
private:
	QGraphicsView* view;
	QLabel* txt;
	QPushButton* avl_b, * rb_b, * tr_b, * sp_b;
	QPushButton* plus, *minus;
	QPushButton* del;
	QPushButton* back;
	QPushButton* insert;
	QPushButton* insert_n_rand;
	QLineEdit* ins_key;
	QLineEdit* del_key;
	QLineEdit* n;
	QLabel* type;
	QLabel* error;
};

#endif // MAINWINDOW_H