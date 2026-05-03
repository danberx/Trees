#include <iostream>
#include <queue>
#include <cstdlib>
#include <stack>
#include <random>

std::mt19937 mt(time(0));

struct tr_node {
	long long key;
	long long priority;
	tr_node* left;
	tr_node* right;
	int height;
	tr_node(int val) {
		height = 0;
		key = val;
		priority = mt() % (long long)(1e6);
		left = nullptr;
		right = nullptr;
	}
	int size;
};

void recalc_size(tr_node*& t) {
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

int get_height(tr_node*& t) {
	if (t == nullptr) return 0;
	return t->height;
}

void recalc(tr_node*& t) {
	if (t == nullptr) return;
	t->height = std::max(get_height(t->left), get_height(t->right)) + 1;
}

void level_order(tr_node*& L) {
	std::queue<tr_node*> p;
	p.push(L);
	while (!p.empty()) {
		tr_node* cur = p.front();
		p.pop();
		if (cur == nullptr) {
			continue;
		}
		std::cout << cur->key << " " << cur->priority << "; ";
		p.push(cur->left);
		p.push(cur->right);
	}
}

void split(tr_node* tt, long long xx, tr_node*& tl, tr_node*& tr) {
	if (tt == nullptr) {
		tl = nullptr;
		tr = nullptr;
		return;
	}
	if (tt->key == xx) {
		tl = tt->left;
		tr = tt->right;
		delete tt;
		return;
	}
	if (tt->key > xx) {
		split(tt->left, xx, tl, tt->left);
		tr = tt;
		recalc(tt);
		return;
	}
	split(tt->right, xx, tt->right, tr);
	tl = tt;
	recalc(tt);
	return;
}

void merge(tr_node* tl, tr_node* tr, tr_node*& tt) {
	if (tl == nullptr) {
		tt = tr;
		recalc(tt);
		return;
	}
	if (tr == nullptr) {
		tt = tl;
		recalc(tt);
		return;
	}
	if (tl->priority < tr->priority) {
		merge(tl->right, tr, tl->right);
		tt = tl;
		recalc(tt);
		return;
	}
	merge(tl, tr->left, tr->left);
	tt = tr;
	recalc(tt);
	return;
}

class Treap {
public:
	Treap() { root = nullptr; };
	void del(long long);
	void insert(long long);
	~Treap();
	void print();
	void insert_n_random(int);
	void clear();
	tr_node* get_tree() { 
		recalc_size(root);
		return root; 
	};
private:
	tr_node* root;
};

void Treap::insert(long long keyadd) {
	tr_node* tl;
	tr_node* tr;
	split(root, keyadd, tl, tr);
	merge(tl, new tr_node(keyadd), root);
	merge(root, tr, root);
	return;

}

void Treap::del(long long keydel) {
	tr_node* t1, * t2;
	split(root, keydel, t1, t2);
	merge(t1, t2, root);
	return;
}

void Treap::insert_n_random(int n) {
	for (int i = 0; i < n; ++i) {
		insert(rand() % (long long)(1e9));
	}
}

Treap::~Treap() {
	std::stack<tr_node*> p;
	p.push(root);
	while (!p.empty()) {
		tr_node* cur = p.top();
		p.pop();
		if (cur == nullptr) {
			continue;
		}
		p.push(cur->left);
		p.push(cur->right);
		delete cur;
	}
}

void Treap::print() {
	level_order(root);
	std::cout << "\n";
}

void Treap::clear() {
	std::stack<tr_node*> p;
	p.push(root);
	while (!p.empty()) {
		tr_node* cur = p.top();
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