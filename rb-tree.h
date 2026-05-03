#include <iostream>
#include <cstdlib>
#include <queue>
#include <stack>

struct rb_node {
	long long key;
	rb_node* left;
	rb_node* right;
	rb_node* parent;
	bool is_red;
	int height;
	int size;
};

void recalc_size(rb_node*& t) {
	if (t == nullptr) return;
	if (t->left == nullptr && t->right == nullptr) {
		t->size = 1;
		return;
	}
	recalc_size(t->left);
	recalc_size(t->right);
	t->size = 1;
	if (t->left != nullptr) t->size += t->left->size;
	if (t->right != nullptr) t->size += t->right->size;
}

void print(rb_node*& t) {
	if (t == nullptr) return;
	std::queue<rb_node*> p;
	p.push(t);
	while (!p.empty()) {
		rb_node* cur = p.front();
		p.pop();
		if (cur == nullptr) continue;
		char color = 'B';
		if (cur->is_red) color = 'R';
		p.push(cur->left);
		p.push(cur->right);
		std::cout << cur->key << " " << color << " " << cur->height << ";   ";
	}
	std::cout << "\n";
}

void recalc(rb_node*& t) {
	if (t == nullptr) return;
	if (t->right == nullptr && t->left == nullptr) {
		t->height = 1;
		return;
	}
	recalc(t->left);
	recalc(t->right);
	if (t->left == nullptr) {
		t->height = t->right->height + 1;
		return;
	}
	if (t->right == nullptr) {
		t->height = t->left->height + 1;
		return;
	}
	t->height = std::max(t->left->height, t->right->height) + 1;
	return;
}

class RBTree {
public:
	RBTree() { root = nullptr; }
	rb_node* get_tree() {
		recalc(root);
		recalc_size(root);
		return root;
	}
	void insert(long long keyadd);
	void clear();
	void printl() {
		recalc(root);
		recalc_size(root);
		print(root);
	}
	void del(long long keydel);
	void insert_n_random(int);
private:
	rb_node* root;
	void add(rb_node*&, rb_node*&, long long);
	void balance_add(rb_node*&);
	void balance_del(rb_node*&);
	long long del_leaf(rb_node*&);
	void del_elem(rb_node*&, long long);
};

void RBTree::balance_add(rb_node*& t) {
	if (t == nullptr) return;
	if (t == root) { //root
		t->is_red = 0;
		return;
	}
	if (!t->parent->is_red) { // black parent
		return;
	}
	rb_node* p = t->parent;
	rb_node* g = t->parent->parent;
	rb_node* u = nullptr;
	if (g != nullptr) {
		if (t->key < g->key) {
			u = g->right;
		}
		else {
			u = g->left;
		}
	}
	if (u != nullptr && u->is_red) { // red uncle
		p->is_red = 0;
		u->is_red = 0;
		g->is_red = 1;
		balance_add(g);
		return;
	}
	if (g->left != nullptr && g->left->left == t || g->right != nullptr && g->right->right == t) { //prophase
		if (t->key < g->key) {
			g->left = p->right;
			if (g->left != nullptr) g->left->parent = g;
			p->parent = g->parent;
			g->parent = p;
			p->right = g;
			g->is_red = 1;
			p->is_red = 0;
		}
		else {
			g->right = p->left;
			if (g->right != nullptr) g->right->parent = g;
			p->parent = g->parent;
			g->parent = p;
			p->left = g;
			g->is_red = 1;
			p->is_red = 0;
		}
		if (p->parent == nullptr) {
			root = p;
		}
		else {
			if (p->key < p->parent->key) {
				p->parent->left = p;
			}
			else {
				p->parent->right = p;
			}
		}
	}
	else { //antiphase
		if (t->key < g->key) {
			rb_node* y = t->right;
			g->left = t;
			t->parent = g;
			p->parent = t;
			t->left = p;
			p->right = y;
			if (y != nullptr) y->parent = p;
		}
		else {
			rb_node* y = t->left;
			g->right = t;
			t->parent = g;
			p->parent = t;
			t->right = p;
			p->left = y;
			if (y != nullptr) y->parent = p;
		}
		balance_add(p);
	}
}

void RBTree::add(rb_node*& t, rb_node*& prev, long long keyadd) {
	if (t == nullptr) {
		t = new rb_node;
		t->key = keyadd;
		t->left = nullptr;
		t->right = nullptr;
		if (t == root) {
			t->parent = nullptr;
		}
		else {
			t->parent = prev;
		}
		t->is_red = 1;
		balance_add(t);
		return;
	}
	if (t->key == keyadd) return;
	if (keyadd < t->key) {
		add(t->left, t, keyadd);
	}
	else {
		add(t->right, t, keyadd);
	}
	return;
}

void RBTree::balance_del(rb_node*& t) {
	std::cout << "node:" << t->key << "\n";
	if (t == nullptr) return;
	if (t == root) {
		return;
	}
	if (t->left == nullptr && t->right == nullptr && t->is_red) {
		if (t->key < t->parent->key) {
			t->parent->left = nullptr;
		}
		else {
			t->parent->right = nullptr;
		}
		return;
	}
	if (t->left == nullptr && t->right != nullptr || t->right == nullptr && t->left != nullptr) {
		if (t->left != nullptr) {
			t->left->is_red = 0;
			t->left->parent = t->parent;
		}
		else {
			t->right->is_red = 0;
			t->right->parent = t->parent;
		}
		t->is_red = 0;
		return;
	}
	rb_node* p = t->parent;
	rb_node* s = nullptr;
	if (t->key < t->parent->key) {
		s = t->parent->right;
	}
	else {
		s = t->parent->left;
	}
	rb_node* sl = s->left;
	rb_node* sr = s->right;
	if (!p->is_red && !s->is_red && (sl == nullptr || !sl->is_red) && (sr == nullptr || !sr->is_red)) {
		s->is_red = 1;
		balance_del(p);
		return;
	}
	if (p->is_red && (sl == nullptr || !sl->is_red) && (sr == nullptr || !sr->is_red)) {
		p->is_red = 0;
		s->is_red = 1;
		return;
	}
	if (t->key < p->key && sr != nullptr && sr->is_red || t->key > p->key && sl != nullptr && sl->is_red) {
		rb_node* g = p->parent;
		if (t->key < p->key) {
			p->right = sl;
			if (sl != nullptr) sl->parent = p;
			p->parent = s;
			s->left = p;
			s->is_red = p->is_red;
			p->is_red = 0;
			sr->is_red = 0;
		}
		else {
			p->left = sr;
			if (sr != nullptr) sr->parent = p;
			p->parent = s;
			s->right = p;
			s->is_red = p->is_red;
			p->is_red = 0;
			sl->is_red = 0;
		}
		if (g == nullptr) {
			root = s;
			s->parent = nullptr;
		}
		else {
			s->parent = g;
			if (s->key < g->key) {
				g->left = s;
			}
			else {
				g->right = s;
			}
		}
		return;
	}
	if (t->key < p->key && (sr == nullptr || !sr->is_red) && sl != nullptr && sl->is_red) {
		s->left = sl->right;
		if (s->left != nullptr) s->left->parent = s;
		sl->right = s;
		s->parent = sl;
		p->left = sl;
		sl->parent = p;
		sl->is_red = 0;
		s->is_red = 1;
		balance_del(t);
		return;
	}
	if (t->key > p->key && (sl == nullptr || !sl->is_red) && sr != nullptr && sr->is_red) {
		s->right = sr->left;
		if (s->right != nullptr) s->right->parent = s;
		sr->left = s;
		s->parent = sr;
		p->right = sr;
		sr->parent = p;
		sr->is_red = 0;
		s->is_red = 1;
		balance_del(t);
		return;
	}
	if (s->is_red) {
		rb_node* g = p->parent;
		if (t->key < p->key) {
			p->right = sl;
			if (sl != nullptr) sl->parent = p;
			s->left = p;
			p->parent = s;
			balance_del(sl);
		}
		else {
			p->left = sr;
			if (sr != nullptr) sr->parent = p;
			s->right = p;
			p->parent = s;
			balance_del(sr);
		}
		s->is_red = 0;
		p->is_red = 1;
		if (g == nullptr) {
			root = s;
			s->parent = nullptr;
		}
		else {
			s->parent = g;
			if (s->key < g->key) {
				g->left = s;
			}
			else {
				g->right = s;
			}
		}
	}
}

long long RBTree::del_leaf(rb_node*& t) {
	if (t->right == nullptr) {
		long long r = t->key;
		rb_node* q = t;
		t = t->left;
		balance_del(q);
		delete q;
		return r;
	}
	long long r = del_leaf(t->right);
	return r;
}

void RBTree::del_elem(rb_node*& t, long long e) {
	if (t == nullptr) return;
	if (e < t->key) {
		del_elem(t->left, e);
		return;
	}
	if (e > t->key) {
		del_elem(t->right, e);
		return;
	}
	if (t->left == nullptr) {
		rb_node* q = t;
		t = t->right;
		balance_del(q);
		delete q;
		return;
	}
	t->key = del_leaf(t->left);
	return;
}

void RBTree::insert(long long keyadd) {
	add(root, root, keyadd);
}

void RBTree::del(long long keydell) {
	if (root->key == keydell) {
		root = nullptr;
		return;
	}
	del_elem(root, keydell);
}

void RBTree::insert_n_random(int n) {
	srand(time(0));
	for (int i = 0; i < n; ++i) {
		insert(rand() % int(1e6));
	}
}

void RBTree::clear() {
	root = nullptr;
	std::stack<rb_node*> p;
	p.push(root);
	while (!p.empty()) {
		rb_node* cur = p.top();
		p.pop();
		if (cur == nullptr) {
			continue;
		}
		p.push(cur->left);
		p.push(cur->right);
		delete cur;
	}
	root = nullptr;
}