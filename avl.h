#include <ctime>;
#include <cstdlib>
#include <queue>
#include <stack>
#include <iostream>

struct avl_node {
	avl_node* left;
	avl_node* right;
	long long key;
	int height;
	int size;
};

void recalc_size(avl_node*& t) {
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

void level_order(avl_node* L) {
	std::queue<avl_node*> p;
	p.push(L);
	while (!p.empty()) {
		avl_node* cur = p.front();
		p.pop();
		if (cur == nullptr) {
			continue;
		}
		std::cout << cur->key << " " << cur->height << "; ";
		p.push(cur->left);
		p.push(cur->right);
	}
}

long long get_hight(avl_node*& L) {
	if (L == nullptr) {
		return 0;
	}
	return L->height;
}

void balance(avl_node*& L) {
	if (L == nullptr) return;
	L->height = std::max(get_hight(L->left), get_hight(L->right)) + 1;
	if (abs(get_hight(L->left) - get_hight(L->right)) <= 1) return;
	if (get_hight(L->left) < get_hight(L->right)) {
		if (get_hight(L->right->left) <= get_hight(L->right->right)) {
			avl_node* p = L->right;
			L->right = p->left;
			p->left = L;
			L->height = std::max(get_hight(L->right), get_hight(L->left)) + 1;
			p->height = std::max(get_hight(p->right), get_hight(p->left)) + 1;
			L = p;
		}
		else {
			avl_node* p = L->right;
			avl_node* q = p->left;
			L->right = q->left;
			p->left = q->right;
			q->left = L;
			q->right = p;
			L->height = std::max(get_hight(L->right), get_hight(L->left)) + 1;
			p->height = std::max(get_hight(p->right), get_hight(p->left)) + 1;
			q->height = std::max(get_hight(q->left), get_hight(q->right)) + 1;
			L = q;
		}
		return;
	}
	if (get_hight(L->right) < get_hight(L->left)) {
		if (get_hight(L->left->right) <= get_hight(L->left->left)) {
			avl_node* p = L->left;
			L->left = p->right;
			p->right = L;
			L->height = std::max(get_hight(L->right), get_hight(L->left)) + 1;
			p->height = std::max(get_hight(p->right), get_hight(p->left)) + 1;
			L = p;
		}
		else {
			L->height -= 2;
			avl_node* p = L->left;
			avl_node* q = p->right;
			p->height -= 1;
			q->height += 1;
			L->left = q->right;
			p->right = q->left;
			q->right = L;
			q->left = p;
			L->height = std::max(get_hight(L->right), get_hight(L->left)) + 1;
			p->height = std::max(get_hight(p->right), get_hight(p->left)) + 1;
			q->height = std::max(get_hight(q->left), get_hight(q->right)) + 1;
			L = q;
		}
	}
}

long long del_leaf(avl_node*& t) {
	if (t->right == nullptr) {
		long long r = t->key;
		avl_node* q = t;
		t = t->left;
		delete q;
		balance(t);
		return r;
	}
	long long r = del_leaf(t->right);
	balance(t);
	return r;
}

void del_elem(avl_node*& t, int e) {
	if (t == nullptr) return;
	if (e < t->key) {
		del_elem(t->left, e);
		balance(t);
		return;
	}
	if (e > t->key) {
		del_elem(t->right, e);
		balance(t);
		return;
	}
	if (t->left == nullptr) {
		avl_node* q = t;
		t = t->right;
		delete q;
		balance(t);
		return;
	}
	t->key = del_leaf(t->left);
	balance(t);
	return;
}

class AVLTree {
public:
	AVLTree() { root = nullptr; };
	void del(long long);
	void insert_n_random(int);
	void print();
	~AVLTree();
	void insert(long long);
	void clear();
	avl_node* get_tree();
private:
	avl_node* root;
	void add(long long, avl_node*&);
};

avl_node* AVLTree::get_tree() {
	recalc_size(root);
	return root;
}

void AVLTree::add(long long keyadd, avl_node*& t) {
	if (t == nullptr) {
		t = new avl_node;
		t->key = keyadd;
		t->left = nullptr;
		t->right = nullptr;
		t->height = 1;
		return;
	}
	if (t->key == keyadd) return;
	if (keyadd < t->key) {
		add(keyadd, t->left);
		balance(t);
		return;
	}
	add(keyadd, t->right);
	balance(t);
	return;
}

void AVLTree::insert(long long keyadd) {
	add(keyadd, root);
}

void AVLTree::del(long long keydel) {
	del_elem(root, keydel);
}

void AVLTree::insert_n_random(int n) {
	srand(time(0));
	for (int i = 0; i < n; ++i) {
		insert(rand() % (long long)(1e6));
	}
}

void AVLTree::print() {
	level_order(root);
	std::cout << "\n";
}

void AVLTree::clear() {
	std::stack<avl_node*> p;
	p.push(root);
	while (!p.empty()) {
		avl_node* cur = p.top();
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

AVLTree::~AVLTree() {
	std::stack<avl_node*> p;
	p.push(root);
	while (!p.empty()) {
		avl_node* cur = p.top();
		p.pop();
		if (cur == nullptr) {
			continue;
		}
		p.push(cur->left);
		p.push(cur->right);
		delete cur;
	}
}
