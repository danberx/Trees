#include "tree.h"
#include "avl.h"
#include "cart.h"
#include "splay-tree.h"
#include "rb-tree.h"

QGraphicsScene* scene;
AVLTree avl;
Treap treap;
SplayTree splay;
RBTree rbtree;
char tip = 0;

bool check(std::string s) {
	if (s == "") {
		throw std::string("Enter the number");
	}
	if (s[0] == '-' && s.size() == 1) {
		throw std::string("Enter the number");
	}
	int indx = 0;
	if (s[0] == '-') {
		indx++;
	}
	for (indx; indx < s.size(); ++indx) {
		if (!(s[indx] >= '0' && s[indx] <= '9')) {
			throw std::string("This is not a number");
		}
	}
	return 1;
}

MainWindow::MainWindow(QWidget* parent)
	: QMainWindow(parent)
{
	this->setStyleSheet("background-color:#000000;");
	scene = new QGraphicsScene(this);
	view = new QGraphicsView(scene);
	view->setGeometry(425, 100, 900, 600);
	view->setStyleSheet("background-color:#aaaaaa;");
	QFont f;
	txt = new QLabel("Select tree type", this);
	txt->setGeometry(30, 0, 300, 50);
	f = txt->font();
	f.setBold(1);
	f.setFamily("Calibri");
	f.setPointSize(25);
	txt->setFont(f);
	txt->setStyleSheet("color:rgb(255, 255, 255)");
	error = new QLabel(this);
	error->setGeometry(25, 300, 300, 25);
	f = error->font();
	f.setBold(1);
	f.setFamily("Calibri");
	f.setPointSize(15);
	error->setFont(f);
	error->setStyleSheet("color:red");
	error->setVisible(0);
	minus = new QPushButton("-", this);
	minus->setGeometry(175, 50, 25, 25);
	minus->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	plus = new QPushButton("+", this);
	plus->setGeometry(150, 50, 25, 25);
	plus->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	plus->setVisible(0);
	minus->setVisible(0);
	back = new QPushButton("Back", this);
	back->setGeometry(25, 50, 100, 50);
	back->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");

	f = back->font();
	f.setPointSize(20);
	f.setFamily("Calibri");
	f.setBold(1);
	back->setFont(f);
	back->setVisible(0);
	connect(plus, SIGNAL(released()), this, SLOT(plus_scale()));
	connect(minus, SIGNAL(released()), this, SLOT(minus_scale()));
	connect(back, SIGNAL(released()), this, SLOT(go_back()));
	avl_b = new QPushButton("AVL-Tree", this);
	avl_b->setGeometry(50, 50, 200, 50);
	avl_b->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	f = avl_b->font();
	f.setPointSize(20);
	f.setFamily("Calibri");
	f.setBold(1);
	avl_b->setFont(f);
	connect(avl_b, SIGNAL(released()), this, SLOT(make_avl()));
	rb_b = new QPushButton("RB-Tree", this);
	rb_b->setGeometry(50, 125, 200, 50);
	rb_b->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	f = rb_b->font();
	f.setPointSize(20);
	f.setFamily("Calibri");
	f.setBold(1);
	rb_b->setFont(f);
	connect(rb_b, SIGNAL(released()), this, SLOT(make_rb()));
	tr_b = new  QPushButton("Cartesian-Tree", this);
	tr_b->setGeometry(50, 200, 200, 50);
	tr_b->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	f = tr_b->font();
	f.setPointSize(20);
	f.setFamily("Calibri");
	f.setBold(1);
	tr_b->setFont(f);
	connect(tr_b, SIGNAL(released()), this, SLOT(make_tr()));
	sp_b = new QPushButton("Splay-Tree", this);
	sp_b->setGeometry(50, 275, 200, 50);
	sp_b->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	f = sp_b->font();
	f.setFamily("Calibri");
	f.setBold(1);
	f.setPointSize(20);
	sp_b->setFont(f);
	connect(sp_b, SIGNAL(released()), this, SLOT(make_sp()));
	insert = new QPushButton("Insert:", this);
	insert->setGeometry(25, 125, 150, 50);
	insert->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	insert->setVisible(0);
	connect(insert, SIGNAL(released()), this, SLOT(insert_one()));
	f = insert->font();
	f.setPointSize(20);
	f.setFamily("Calibri");
	f.setBold(1);
	insert->setFont(f);
	insert->setVisible(0);
	ins_key = new QLineEdit(this);
	ins_key->setGeometry(180, 135, 100, 30);
	ins_key->setVisible(0);
	ins_key->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	f = ins_key->font();
	f.setPointSize(15);
	f.setFamily("Calibri");
	f.setBold(1);
	ins_key->setFont(f);
	del_key = new QLineEdit(this);
	del_key->setGeometry(180, 285, 100, 30);
	del_key->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	n = new QLineEdit(this);
	f = del_key->font();
	f.setPointSize(15);
	f.setFamily("Calibri");
	f.setBold(1);
	del_key->setFont(f);
	del_key->setVisible(0);
	n->setGeometry(180, 210, 100, 30);
	n->setVisible(0);
	n->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	f = n->font();
	f.setPointSize(15);
	f.setFamily("Calibri");
	f.setBold(1);
	n->setFont(f);
	insert_n_rand = new QPushButton("Insert n random: ", this);
	insert_n_rand->setGeometry(25, 200, 150, 50);
	insert_n_rand->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	insert_n_rand->setVisible(0);
	del = new QPushButton("Delete:", this);
	del->setGeometry(25, 275, 150, 50);
	del->setVisible(0);
	del->setStyleSheet("background-color:#ffffff; color:#000000;border-radius: 20px;border: 2px solid #008a03;");
	connect(insert_n_rand, SIGNAL(released()), this, SLOT(add_n()));
	connect(del, SIGNAL(released()), this, SLOT(delete_one()));
	f = insert_n_rand->font();
	f.setPointSize(15);
	f.setFamily("Calibri");
	f.setBold(1);
	insert_n_rand->setFont(f);
	insert_n_rand->setVisible(0);
	f = del->font();
	f.setPointSize(15);
	f.setFamily("Calibri");
	f.setBold(1);
	del->setFont(f);

	type = new QLabel(this);
	type->setVisible(0);
	type->setGeometry(75, 0, 200, 30);
	f = type->font();
	f.setBold(1);
	f.setFamily("Calibri");
	f.setPointSize(25);
	type->setFont(f);
	type->setStyleSheet("color:rgb(255, 255, 255)");
}

void MainWindow::make_avl() {
	del_key->setVisible(1);
	del->setVisible(1);
	scene->setFocus();
	view->centerOn(QPoint(0, 0));
	tip = 1;
	view->resetTransform();
	type->setText("AVL");
	type->setVisible(1);
	avl.clear();
	scene->clear();
	view->setVisible(1);
	txt->setVisible(0);
	avl_b->setVisible(0);
	rb_b->setVisible(0);
	tr_b->setVisible(0);
	sp_b->setVisible(0);
	back->setVisible(1);
	insert->setVisible(1);
	ins_key->setVisible(1);
	insert_n_rand->setVisible(1);
	n->setVisible(1);
	plus->setVisible(1);
	minus->setVisible(1);
}

void MainWindow::make_rb() {
	del_key->setVisible(1);
	del->setVisible(1);
	view->centerOn(QPoint(0, 0));
	plus->setVisible(1);
	minus->setVisible(1);
	tip = 2;
	rbtree.clear();
	view->resetTransform();
	type->setText("Red-Black");
	type->setVisible(1);
	scene->clear();
	view->setVisible(1);
	txt->setVisible(0);
	avl_b->setVisible(0);
	rb_b->setVisible(0);
	tr_b->setVisible(0);
	sp_b->setVisible(0);
	back->setVisible(1);
	insert->setVisible(1);
	ins_key->setVisible(1);
	insert_n_rand->setVisible(1);
	n->setVisible(1);
}

void MainWindow::make_tr() {
	del_key->setVisible(1);
	del->setVisible(1);
	plus->setVisible(1);
	minus->setVisible(1);
	view->centerOn(QPoint(0, 0));
	tip = 3;
	treap.clear();
	view->resetTransform();
	type->setText("Treap");
	type->setVisible(1);
	scene->clear();
	view->setVisible(1);
	txt->setVisible(0);
	avl_b->setVisible(0);
	rb_b->setVisible(0);
	tr_b->setVisible(0);
	sp_b->setVisible(0);
	back->setVisible(1);
	insert->setVisible(1);
	ins_key->setVisible(1);
	insert_n_rand->setVisible(1);
	n->setVisible(1);
}

void MainWindow::make_sp() {
	del_key->setVisible(1);
	del->setVisible(1);
	plus->setVisible(1);
	minus->setVisible(1);
	tip = 4;
	view->resetTransform();
	type->setText("Splay");
	type->setVisible(1);
	scene->clear();
	splay.clear();
	view->setVisible(1);
	txt->setVisible(0);
	avl_b->setVisible(0);
	rb_b->setVisible(0);
	tr_b->setVisible(0);
	sp_b->setVisible(0);
	back->setVisible(1);
	insert->setVisible(1);
	ins_key->setVisible(1);
	insert_n_rand->setVisible(1);
	n->setVisible(1);
}

void MainWindow::go_back() {
	del_key->setVisible(0);
	del->setVisible(0);
	plus->setVisible(0);
	minus->setVisible(0);
	view->centerOn(QPoint(0, 0));
	type->setText("");
	type->setVisible(0);
	view->setVisible(0);
	scene->clear();
	txt->setVisible(1);
	avl_b->setVisible(1);
	rb_b->setVisible(1);
	tr_b->setVisible(1);
	sp_b->setVisible(1);
	back->setVisible(0);
	insert->setVisible(0);
	ins_key->setText("");
	del_key->setText("");
	ins_key->setVisible(0);
	insert_n_rand->setVisible(0);
	n->setVisible(0);
	n->setText("");
	error->setVisible(0);
	view->resetTransform();
	tip = 0;
}

void show_avl(avl_node* t, long long x, long long y) {
	if (avl.get_tree() == nullptr) {
		scene->clear();
		return;
	}
	if (t == nullptr) {
		return;
	}
	if (t == avl.get_tree()) {
		scene->clear();
	}
	QGraphicsTextItem* textItem = new QGraphicsTextItem(QString::number(t->key));
	scene->addEllipse(x, y, 50, 50, QPen(Qt::blue, 3), QBrush(QColor(0, 0, 0)));
	textItem->setPos(x + 12.5, y + 18);
	textItem->setScale(0.6);
	scene->addItem(textItem);
	if (t->left != nullptr) {
		long long lx = x - (t->left->right != nullptr ? t->left->right->size : 0) * 52 - 52;
		scene->addLine(x, y + 25, lx + 25, y + 102, QPen(Qt::blue, 3));
		show_avl(t->left, lx, y + 104);
	}
	if (t->right != nullptr) {
		long long rx = x + (t->right->left != nullptr ? t->right->left->size : 0) * 52 + 52;
		scene->addLine(x + 50, y + 25, rx + 25, y + 102, QPen(Qt::blue, 3));
		show_avl(t->right, rx, y + 104);
	}
}

void show_treap(tr_node* t, long long x, long long y) {
	if (treap.get_tree() == nullptr) {
		scene->clear();
		return;
	}
	if (t == nullptr) {
		return;
	}
	if (t == treap.get_tree()) {
		scene->clear();
	}
	scene->addEllipse(x, y, 50, 50, QPen(Qt::blue, 3), QBrush(QColor(0, 0, 0)));
	std::string inf = std::to_string(t->key) + '\n' + std::to_string(t->priority);
	QGraphicsTextItem* textItem = new QGraphicsTextItem(QString::fromUtf8(inf));
	textItem->setPos(x + 8, y + 18);
	textItem->setScale(0.6);
	scene->addItem(textItem);
	scene->addItem(textItem);
	if (t->left != nullptr) {
		long long lx = x - (t->left->right != nullptr ? t->left->right->size : 0) * 52 - 52;
		scene->addLine(x, y + 25, lx + 25, y + 102, QPen(Qt::blue, 3));
		show_treap(t->left, lx, y + 104);
	}
	if (t->right != nullptr) {
		long long rx = x + (t->right->left != nullptr ? t->right->left->size : 0) * 52 + 52;
		scene->addLine(x + 50, y + 25, rx + 25, y + 102, QPen(Qt::blue, 3));
		show_treap(t->right, rx, y + 104);
	}
}

void show_splay(spl_node* t, int x, int y) {
	if (splay.get_tree() == nullptr) {
		scene->clear();
		return;
	}
	if (t == nullptr) {
		return;
	}
	if (t == splay.get_tree()) {
		scene->clear();
	}
	scene->addEllipse(x, y, 50, 50, QPen(Qt::blue, 3), QBrush(QColor(0, 0, 0)));
	QGraphicsTextItem* textItem = new QGraphicsTextItem(QString::number(t->key));
	textItem->setPos(x + 12.5, y + 18);
	textItem->setScale(0.6);
	scene->addItem(textItem);
	if (t->left != nullptr) {
		long long lx = x - (t->left->right != nullptr ? t->left->right->size : 0) * 52 - 52;
		scene->addLine(x, y + 25, lx + 25, y + 102, QPen(Qt::blue, 3));
		show_splay(t->left, lx, y + 104);
	}
	if (t->right != nullptr) {
		long long rx = x + (t->right->left != nullptr ? t->right->left->size : 0) * 52 + 52;
		scene->addLine(x + 50, y + 25, rx + 25, y + 102, QPen(Qt::blue, 3));
		show_splay(t->right, rx, y + 104);
	}
}

void show_rb(rb_node* t, int x, int y) {
	if (rbtree.get_tree() == nullptr) {
		scene->clear();
		return;
	}
	if (t == nullptr) {
		return;
	}
	if (t == rbtree.get_tree()) {
		scene->clear();
	}
	if (t->is_red) {
		scene->addEllipse(x, y, 50, 50, QPen(Qt::red, 5), QBrush(QColor(0, 0, 0)));
	}
	else {
		scene->addEllipse(x, y, 50, 50, QPen(Qt::black, 5), QBrush(QColor(0, 0, 0)));
	}
	QGraphicsTextItem* textItem = new QGraphicsTextItem(QString::number(t->key));
	textItem->setPos(x + 12.5, y + 18);
	textItem->setScale(0.6);
	scene->addItem(textItem);
	if (t->left != nullptr) {
		long long lx = x - (t->left->right != nullptr ? t->left->right->size : 0) * 52 - 52;
		scene->addLine(x, y + 25, lx + 25, y + 102, QPen(Qt::blue, 3));
		show_rb(t->left, lx, y + 104);
	}
	if (t->right != nullptr) {
		long long rx = x + (t->right->left != nullptr ? t->right->left->size : 0) * 52 + 52;
		scene->addLine(x + 50, y + 25, rx + 25, y + 102, QPen(Qt::blue, 3));
		show_rb(t->right, rx, y + 104);
	}
}

void MainWindow::insert_one() {
	if (tip == 1) {
		try {
			error->setVisible(0);
			check(ins_key->text().toStdString());
			avl.insert(std::stoll(ins_key->text().toStdString()));
			scene->clear();
			show_avl(avl.get_tree(), 0, 0);
			ins_key->setText("");
		}
		catch (const std::string& serr) {
			error->setVisible(1);
			error->setText(QString::fromUtf8(serr));
		}
	}
	else if (tip == 2) {
		try {
			error->setVisible(0);
			check(ins_key->text().toStdString());
			rbtree.insert(std::stoll(ins_key->text().toStdString()));
			scene->clear();
			show_rb(rbtree.get_tree(), 0, 0);
			ins_key->setText("");
		}
		catch (const std::string& serr) {
			error->setVisible(1);
			error->setText(QString::fromUtf8(serr));
		}
	}
	else if (tip == 3) {
		try {
			error->setVisible(0);
			check(ins_key->text().toStdString());
			treap.insert(std::stoll(ins_key->text().toStdString()));
			scene->clear();
			show_treap(treap.get_tree(), 0, 0);
			ins_key->setText("");
		}
		catch (const std::string& serr) {
			error->setVisible(1);
			error->setText(QString::fromUtf8(serr));
		}
	}
	else if (tip == 4) {
		try {
			error->setVisible(0);
			check(ins_key->text().toStdString());
			splay.insert(std::stoll(ins_key->text().toStdString()));
			scene->clear();
			show_splay(splay.get_tree(), 0, 0);
			ins_key->setText("");
		}
		catch (const std::string& serr) {
			error->setVisible(1);
			error->setText(QString::fromUtf8(serr));
		}
	}
}

void MainWindow::add_n() {
	if (tip == 1) {
		try {
			error->setVisible(0);
			check(n->text().toStdString());
			avl.insert_n_random(std::stoll(n->text().toStdString()));
			scene->clear();
			show_avl(avl.get_tree(), 0, 0);
			n->setText("");
		}
		catch (const std::string& serr) {
			error->setVisible(1);
			error->setText(QString::fromUtf8(serr));
		}
	}
	else if (tip == 2) {
		try {
			error->setVisible(0);
			check(n->text().toStdString());
			rbtree.insert_n_random(std::stoll(n->text().toStdString()));
			scene->clear();
			show_rb(rbtree.get_tree(), 0, 0);
			n->setText("");
		}
		catch (const std::string& serr) {
			error->setVisible(1);
			error->setText(QString::fromUtf8(serr));
		}
	}
	else if (tip == 3) {
		try {
			error->setVisible(0);
			check(n->text().toStdString());
			treap.insert_n_random(std::stoll(n->text().toStdString()));
			scene->clear();
			show_treap(treap.get_tree(), 0, 0);
			n->setText("");
		}
		catch (const std::string& serr) {
			error->setVisible(1);
			error->setText(QString::fromUtf8(serr));
		}
	}
	else if (tip == 4) {
		try {
			error->setVisible(0);
			check(n->text().toStdString());
			splay.add_n_random(std::stoll(n->text().toStdString()));
			scene->clear();
			show_splay(splay.get_tree(), 0, 0);
			n->setText("");
		}
		catch (const std::string& serr) {
			error->setVisible(1);
			error->setText(QString::fromUtf8(serr));
		}
	}
}



void MainWindow::keyPressEvent(QKeyEvent* ev) {
	if (ev->key() == Qt::Key_Equal) {
		view->scale(1.2, 1.2);
	}
	else if (ev->key() == Qt::Key_Minus) {
		view->scale(1 / 1.2, 1 / 1.2);
	}
}

void MainWindow::plus_scale() {
	view->scale(1.2, 1.2);
}

void MainWindow::minus_scale() {
	view->scale(1 / 1.2, 1 / 1.2);
}

void QGraphicsView::keyPressEvent(QKeyEvent* ev) {
	if (ev->key() == Qt::Key_Equal) {
		this->scale(1.2, 1.2);
	}
	else if (ev->key() == Qt::Key_Minus) {
		this->scale(1 / 1.2, 1 / 1.2);
	}
}

void MainWindow::delete_one() {
	std::string txt = del_key->text().toStdString();
	check(txt);
	del_key->setText("");
	if (tip == 1) {
		avl.del(stoll(txt));
		show_avl(avl.get_tree(), 0, 0);
	}
	else if (tip == 3) {
		treap.del(std::stoll(txt));
		show_treap(treap.get_tree(), 0, 0);
	}
	else if (tip == 4) {
		splay.del(stoll(txt));
		show_splay(splay.get_tree(), 0, 0);
	}
}


void QGraphicsTextItem::mousePressEvent(QGraphicsSceneMouseEvent* event) {
	if (tip == 1) {
		avl.del(stoll(toPlainText().toStdString()));
		show_avl(avl.get_tree(), 0, 0);
	}
	else if (tip == 2) {

	}
	else if (tip == 3) {
		std::string inf = toPlainText().toStdString();
		std::string dig = "";
		for (auto el : inf) {
			if (el == '\n') break;
			dig += el;
		}
		treap.del(std::stoll(dig));
		show_treap(treap.get_tree(), 0, 0);
	}
	else if (tip == 4) {
		splay.del(stoll(toPlainText().toStdString()));
		show_splay(splay.get_tree(), 0, 0);
	}
}