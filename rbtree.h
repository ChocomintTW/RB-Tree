#ifndef _RB_TREE_H_
#define _RB_TREE_H_

#include <iostream>
#include <string>
using namespace std;

#define BLACK 0
#define RED 1
#define NOT_FOUND 2

#define LEFT true
#define RIGHT false
#define DONTCARE false

#define LL 0
#define RR 1
#define LR 2
#define RL 3

class TreeNode;
TreeNode* minimum(TreeNode* node);

class TreeNode {
   public:
    int k;
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    int color;

    TreeNode(int k, TreeNode* parent = nullptr, int color = RED) : k(k), left(nullptr), right(nullptr), parent(parent), color(color) {};

    bool is_root() {
        return this->parent == nullptr;
    }

    bool is_left() {
        if (is_root())
            return false;
        return parent->left == this;
    }

    bool has_child() {
        return (right != nullptr) || (left != nullptr);
    }

    bool has_only_child() {
        return (right != nullptr) ^ (left != nullptr);
    }

    TreeNode* only_child() {
        // assert has_only_child() == true
        return left == nullptr ? right : left;
    }

    TreeNode* external_child() {
        return is_left() ? left : right;
    }

    TreeNode* internal_child() {
        return is_left() ? right : left;
    }

    TreeNode* grandpa() {
        if (parent == nullptr)
            return nullptr;
        return parent->parent;
    }

    TreeNode* brother() {
        return is_left() ? parent->right : parent->left;
    }

    TreeNode* uncle() {
        return parent->brother();
    }

    // next large node
    TreeNode* successor() {
        if (right)
            return minimum(right);

        // if no child, it's first right ancestor
        TreeNode* node = this;
        TreeNode* p = parent;
        while (p != nullptr && node == p->right) {
            node = p;
            p = p->parent;
        }
        if (p == nullptr)
            return nullptr;  // this node is maximum node

        // node == p->left
        return node;
    }

    void detached_from_parent() {
        if (is_root()) return;  // invalid operation

        if (is_left()) {
            parent->left = nullptr;
        } else {
            parent->right = nullptr;
        }
    }
};

ostream& operator<<(ostream& _os, const TreeNode* node) {
    if (node == nullptr) {
        _os << "NULL";
        return _os;
    }
    _os << node->k << " (" << (node->color == RED ? "R" : "B") << ")";
    return _os;
}

// return null is nothing is found
TreeNode* search_node(TreeNode* node, int k) {
    if (node == nullptr)
        return nullptr;

    if (node->k == k)
        return node;

    if (k < node->k)
        return search_node(node->left, k);
    else
        return search_node(node->right, k);
}

TreeNode* right_rotate(TreeNode* node) {
    TreeNode* pivot = node->left;
    TreeNode* p = node->parent;
    TreeNode* b = pivot->right;
    bool is_left = node->is_left();
    bool is_root = node->is_root();

    node->left = b;
    if (b != nullptr) b->parent = node;
    pivot->right = node;
    node->parent = pivot;

    if (!is_root) {
        if (is_left)
            p->left = pivot;
        else
            p->right = pivot;
    }

    pivot->parent = p;

    return is_root ? pivot : nullptr;
}

TreeNode* left_rotate(TreeNode* node) {
    TreeNode* pivot = node->right;
    TreeNode* p = node->parent;
    TreeNode* b = pivot->left;
    bool is_left = node->is_left();
    bool is_root = node->is_root();

    node->right = b;
    if (b != nullptr) b->parent = node;
    pivot->left = node;
    node->parent = pivot;

    if (!is_root) {
        if (is_left)
            p->left = pivot;
        else
            p->right = pivot;
    }

    pivot->parent = p;

    return is_root ? pivot : nullptr;
}

int color(TreeNode* node) {
    if (node == nullptr)
        return BLACK;
    return node->color;
}

void invert_color(TreeNode* node) {
    if (node != nullptr) {
        if (node->color == RED)
            node->color = BLACK;
        else
            node->color = RED;
    }
}

int position(TreeNode* node) {
    if (node->is_left()) {
        if (node->parent->is_left())
            return LL;
        else
            return RL;
    } else {
        if (node->parent->is_left())
            return LR;
        else
            return RR;
    }
}

// return new root of tree if any change; else nullptr
TreeNode* check_ins(TreeNode* node) {
    if (node->is_root()) {
        node->color = BLACK;
        return nullptr;
    }

    if (color(node) == RED && color(node->parent) == RED) {  // against "red doesn't have red child"
        int uncle_color = color(node->uncle());
        // assert grandpa exists
        if (uncle_color == RED) {
            invert_color(node->parent);
            invert_color(node->uncle());
            invert_color(node->grandpa());

            return check_ins(node->grandpa());
        } else {
            // rotate + coloring
            TreeNode* p = node->parent;
            TreeNode* gp = node->grandpa();
            switch (position(node)) {
                case LL:
                    invert_color(p);
                    invert_color(gp);
                    return right_rotate(gp);
                case RR:
                    invert_color(p);
                    invert_color(gp);
                    return left_rotate(gp);
                case LR:
                    invert_color(node);
                    invert_color(gp);
                    left_rotate(p);
                    return right_rotate(gp);
                case RL:
                    invert_color(node);
                    invert_color(gp);
                    right_rotate(p);
                    return left_rotate(gp);
            }
        }
    }

    return nullptr;
}

// return new root of tree if any change; else nullptr
TreeNode* ins(TreeNode* node, int k, bool is_left, TreeNode* prev) {
    if (node == nullptr) {
        TreeNode* ins_node = new TreeNode(k, prev);
        if (is_left)
            prev->left = ins_node;
        else
            prev->right = ins_node;

        return check_ins(ins_node);
    }

    if (k < node->k)
        return ins(node->left, k, LEFT, node);
    else
        return ins(node->right, k, RIGHT, node);
}

// minimum of the subtree rooted as `node`
TreeNode* minimum(TreeNode* node) {
    if (node->left == nullptr)
        return node;
    return minimum(node->left);
}

// return new root of tree if any change; else nullptr
TreeNode* fix_double_black(TreeNode* node) {
    if (color(node) == RED || node->is_root()) {
        node->color = BLACK;
        return nullptr;
    }

    // a black node must have brother,
    // or it must be against "same black height"
    TreeNode* br = node->brother();
    TreeNode* p = node->parent;

    if (color(br) == BLACK) {
        if (color(br->left) == BLACK && color(br->right) == BLACK) {
            br->color = RED;
            return fix_double_black(p);
        } else {  // at least one red child
            TreeNode* external = br->external_child();
            TreeNode* internal = br->internal_child();
            TreeNode* ref = (color(external) == RED) ? external : internal;
            // ref -> br -> p (node -> p)
            switch (position(ref)) {
                case LL:
                    ref->color = BLACK;  // br's color
                    br->color = p->color;
                    p->color = BLACK;
                    return right_rotate(p);
                case RR:
                    ref->color = BLACK;
                    br->color = p->color;
                    p->color = BLACK;
                    return left_rotate(p);
                case LR:
                    ref->color = p->color;
                    p->color = BLACK;
                    left_rotate(br);
                    return right_rotate(p);
                case RL:
                    ref->color = p->color;
                    p->color = BLACK;
                    right_rotate(br);
                    return left_rotate(p);
            }
        }
    } else {  // br->color == RED
        br->color = BLACK;
        p->color = RED;
        if (node->is_left())
            left_rotate(p);
        else
            right_rotate(p);
        // here might change root?
        return fix_double_black(node);
    }

    return nullptr;  // unreachable
}

// return new root of tree if any change; else nullptr
TreeNode* del(TreeNode* node, int k, bool is_left) {
    if (node == nullptr) {
        return new TreeNode(0, nullptr, NOT_FOUND);
    }

    if (node->k == k) {
        TreeNode* p = node->parent;

        // only one child:
        // replace directly + change to BLACK
        if (node->has_only_child()) {
            TreeNode* child = node->only_child();

            if (!node->is_root()) {
                if (is_left)
                    p->left = child;
                else
                    p->right = child;
            }

            child->parent = p;
            child->color = BLACK;

            delete node;
            return node->is_root() ? child : nullptr;
        }

        // no child
        if (!node->has_child()) {
            if (color(node) == RED) {
                // red node is never root
                if (is_left)
                    p->left = nullptr;
                else
                    p->right = nullptr;

                delete node;
                return nullptr;  // won't change root
            }

            // The deletion of BLACK node without child
            // change to double-black null
            TreeNode* new_root = fix_double_black(node);
            node->detached_from_parent();
            delete node;
            return new_root;
        }

        // two child -> find successor to replace
        TreeNode* suc = minimum(node->right);
        node->k = suc->k;
        return del(suc, suc->k, suc->is_left());
    }

    if (k < node->k)
        return del(node->left, k, LEFT);
    else
        return del(node->right, k, RIGHT);
}

string red_int(int k) {
    return "\033[31m" + std::to_string(k) + "\033[0m";
}

string gray(string str) {
    return "\033[90m" + str + "\033[0m";
}

void print_node(const string& prefix, const TreeNode* node, bool is_left, bool colorful, bool is_root = false) {
    if (node != nullptr) {
        cout << gray(is_root ? "" : prefix);
        cout << (is_root ? "root: " : gray(is_left ? "|-- " : "\\-- "));
        if (colorful)
            cout << (node->color == RED ? red_int(node->k) : std::to_string(node->k)) << "\n";
        else
            cout << node->k << " (" << (node->color == RED ? "R" : "B") << ")" << "\n";

        print_node(prefix + (is_left ? "|   " : "    "), node->left, LEFT, colorful);
        print_node(prefix + (is_left ? "|   " : "    "), node->right, RIGHT, colorful);
    }
    return;
}

class RBTree {
   public:
    TreeNode* root;
    RBTree() : root(nullptr) {};

    // return null if nothing is found
    TreeNode* search(int k) {
        return search_node(root, k);
    }

    void insert(int k) {
        if (root == nullptr) {
            root = new TreeNode(k, nullptr, BLACK);  // root is BLACK
            return;
        }
        TreeNode* new_root = ins(root, k, DONTCARE, nullptr);
        if (new_root) root = new_root;
    }

    // return `-1` if delete fail; else `0`
    int rb_delete(int k) {
        TreeNode* new_root = del(root, k, DONTCARE);
        if (new_root) {
            if (new_root->color == NOT_FOUND)
                return -1;

            root = new_root;
        }
        return 0;
    }

    void print(bool colorful = false) {
        print_node("  ", root, DONTCARE, colorful, true);
    }
};

#endif