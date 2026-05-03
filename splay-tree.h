#include <queue>
#include <stack>
#include <cstdlib>
#include <iostream>

struct spl_node {
	spl_node* left;
	spl_node* right;
	long long key;
	spl_node* parent;
	int height;
	int size;
};

void recalc_size(spl_node*& t) {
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

void recalc(spl_node*& t) {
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

class SplayTree {
public:
	SplayTree() { root = nullptr; };
	void insert(long long);
	void del(long long keydel);
	spl_node* get_tree() {
		recalc(root);
		recalc_size(root);
		return root;
	}
	void add_n_random(int);
	void clear();
private:
	spl_node* root;
	spl_node* splaying;
	void add(long long, spl_node*&, spl_node*&);
	void splay(spl_node*& L);
};

void SplayTree::splay(spl_node*& L) {
	if (L == nullptr) return;
	if (L->parent == nullptr);// root
	else if (L->parent->parent == nullptr) { //zig
		if (L->key < L->parent->key) {
			L->parent->left = L->right;
			if (L->right != nullptr) L->right->parent = L->parent;
			L->right = L->parent;
			L->parent->parent = L;
			L->parent = nullptr;
		}
		else {
			L->parent->right = L->left;
			if (L->left != nullptr) L->left->parent = L->parent;
			L->left = L->parent;
			L->parent->parent = L;
			L->parent = nullptr;
		}
		root = L;
	} //zig-zig 
	else if (L->parent->parent->left != nullptr && L->parent->parent->left->left == L ||
		L->parent->parent->right != nullptr && L->parent->parent->right->right == L) {
		if (L->key < L->parent->parent->key) {
			spl_node* p = L->parent->parent->parent;
			L->parent->parent->left = L->parent->right;
			if (L->parent->right != nullptr) L->parent->right->parent = L->parent->parent;
			L->parent->right = L->parent->parent;
			L->parent->left = L->right;
			if (L->right != nullptr) L->right->parent = L->parent;
			L->parent->parent->parent = L->parent;
			L->parent->parent = L;
			L->right = L->parent;
			L->parent = p;
		}
		else {
			spl_node* p = L->parent->parent->parent;
			L->parent->parent->right = L->parent->left;
			if (L->parent->left != nullptr) L->parent->left->parent = L->parent->parent;
			L->parent->left = L->parent->parent;
			L->parent->right = L->left;
			if (L->left != nullptr) L->left->parent = L->parent;
			L->parent->parent->parent = L->parent;
			L->parent->parent->parent = L->parent;
			L->parent->parent = L;
			L->left = L->parent;
			L->parent = p;
		}
		if (L->parent == nullptr) {
			root = L;
		}
		else {
			if (L->key < L->parent->key) {
				L->parent->left = L;
			}
			else {
				L->parent->right = L;
			}
		}
		splay(L);
	}
	else { //zig-zag
		if (L->key > L->parent->parent->key) {
			spl_node* p = L->parent->parent->parent;
			L->parent->parent->right = L->left;
			if (L->left != nullptr) L->left->parent = L->parent->parent;
			L->left = L->parent->parent;
			L->parent->parent->parent = L;
			L->parent->left = L->right;
			if (L->right != nullptr) L->right->parent = L->parent;
			L->right = L->parent;
			L->parent->parent = L;
			L->parent = p;
		}
		else {
			spl_node* p = L->parent->parent->parent;
			L->parent->parent->left = L->right;
			if (L->right != nullptr) L->right->parent = L->parent->parent;
			L->right = L->parent->parent;
			L->parent->parent->parent = L;
			L->parent->right = L->left;
			if (L->left != nullptr) L->left->parent = L->parent;
			L->left = L->parent;
			L->parent->parent = L;
			L->parent = p;
		}
		if (L->parent == nullptr) {
			root = L;
		}
		else {
			if (L->key < L->parent->key) {
				L->parent->left = L;
			}
			else {
				L->parent->right = L;
			}
		}
		splay(L);
	}
	return;
}

void SplayTree::add(long long keyadd, spl_node*& t, spl_node*& prev) {
	if (t == nullptr) {
		t = new spl_node;
		t->key = keyadd;
		t->left = nullptr;
		t->right = nullptr;
		if (t == root) {
			t->parent = nullptr;
		}
		else {
			t->parent = prev;
		}
		splaying = t;
		return;
	}
	if (t->key == keyadd) {
		splaying = root;
		return;
	}
	if (keyadd < t->key) {
		add(keyadd, t->left, t);
	}
	else {
		add(keyadd, t->right, t);
	}
}

void SplayTree::insert(long long keyadd) {
	add(keyadd, root, root);
	splay(splaying);
}

void SplayTree::add_n_random(int n) {
	for (int i = 0; i < n; ++i) {
		insert(rand() % (long long)(1e6));
	}
}

void SplayTree::del(long long keydell) {
	spl_node* q = root;
	while (q->key != keydell) {
		if (keydell < q->key) {
			q = q->left;
		}
		else {
			q = q->right;
		}
	}
	splay(q);
	SplayTree left, right;
	left.root = root->left;
	right.root = root->right;
	if (left.root == nullptr && right.root == nullptr) {
		root = nullptr;
		return;
	}
	if (left.root == nullptr) {
		spl_node* r = root;
		root = right.root;
		root->parent = nullptr;
		delete r;
		return;
	}
	if (right.root != nullptr)right.root->parent = nullptr;
	left.root->parent = nullptr;
	spl_node* r = left.root;
	spl_node* u = root;
	while (r->right != nullptr) {
		r = r->right;
	}
	left.splay(r);
	left.root->right = right.root;
	if (right.root != nullptr) right.root->parent = left.root;
	root = left.root;
	return;
}

void SplayTree::clear() {
	std::stack<spl_node*> p;
	p.push(root);
	while (!p.empty()) {
		spl_node* cur = p.top();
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