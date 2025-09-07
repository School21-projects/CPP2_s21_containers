#ifndef S21_CONTAINERS_BINARYTREE_H
#define S21_CONTAINERS_BINARYTREE_H

#include <iostream>
#include <limits>
#include <memory>
#include <vector>

namespace s21 {

template <typename Key, typename Value, typename Compare = std::less<Key>>
class RBTree {
 private:
  enum Color { RED, BLACK };

  struct Node;
  using NodePtr = std::shared_ptr<Node>;
  using WeakNodePtr = std::weak_ptr<Node>;

  struct Node {
    Value data;
    NodePtr left = nullptr;
    NodePtr right = nullptr;
    WeakNodePtr parent;
    Color color = RED;
    explicit Node(const Value &val) : data(val) {}
  };

 public:
  class iterator {
   public:
    iterator() = default;
    iterator(NodePtr node, NodePtr root, const RBTree *tree_ptr = nullptr)
        : current(node), root_(root), tree(tree_ptr) {}

    Value &operator*() const { return current->data; }

    iterator &operator++() {
      if (!current) return *this;
      if (current->right) {
        current = tree->min(current->right);
      } else {
        NodePtr p = current;
        while (auto up = p->parent.lock()) {
          if (up->left == p) {
            current = up;
            return *this;
          }
          p = up;
        }
        current = nullptr;
      }
      return *this;
    }

    iterator &operator--() {
      if (!current && root_) {
        current = tree->max(root_);
      } else if (current->left) {
        current = tree->max(current->left);
      } else {
        NodePtr p = current;
        while (auto up = p->parent.lock()) {
          if (up->right == p) {
            current = up;
            return *this;
          }
          p = up;
        }
        current = nullptr;
      }
      return *this;
    }

    bool operator!=(const iterator &other) const {
      return current != other.current;
    }
    bool operator==(const iterator &other) const {
      return current == other.current;
    }
    NodePtr get_node() const { return current; }

   private:
    NodePtr current = nullptr;
    NodePtr root_ = nullptr;
    const RBTree *tree = nullptr;
  };

  using key_type = Key;
  using value_type = Value;
  using size_type = std::size_t;
  using reference = Value &;
  using const_reference = const Value &;

  RBTree() = default;
  RBTree(const RBTree &other) {
    root_ = copy_tree(other.root_, nullptr);
    size_ = other.size_;
  }
  RBTree(RBTree &&other) noexcept
      : root_(std::move(other.root_)), size_(other.size_) {
    other.size_ = 0;
  }

  RBTree &operator=(const RBTree &other) {
    if (this != &other) {
      clear();
      root_ = copy_tree(other.root_, nullptr);
      size_ = other.size_;
    }
    return *this;
  }

  RBTree &operator=(RBTree &&other) noexcept {
    if (this != &other) {
      clear();
      root_ = std::move(other.root_);
      size_ = other.size_;
      other.size_ = 0;
    }
    return *this;
  }

  ~RBTree() = default;

  bool empty() const noexcept { return size_ == 0; }
  size_type size() const noexcept { return size_; }

  iterator begin() const { return iterator(min(root_), root_, this); }
  iterator end() const { return iterator(nullptr, root_, this); }

  std::pair<iterator, bool> insert(const value_type &val) {
    NodePtr node = std::make_shared<Node>(val);
    node->color = RED;
    bool inserted = bst_insert(node);
    if (inserted) fix_insert(node);
    return {iterator(node, root_, this), inserted};
  }

  iterator insert_non_unique(const value_type &val) {
    NodePtr node = std::make_shared<Node>(val);
    node->color = RED;
    bst_insert_force(node);
    fix_insert(node);
    return iterator(node, root_, this);
  }

  template <typename... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args &&...args) {
    std::vector<std::pair<iterator, bool>> result;
    (result.push_back(insert(std::forward<Args>(args))), ...);
    return result;
  }

  iterator find(const key_type &key) const {
    NodePtr node = root_;
    while (node) {
      if (comp(key, node->data.first))
        node = node->left;
      else if (comp(node->data.first, key))
        node = node->right;
      else
        return iterator(node, root_, this);
    }
    return end();
  }

  bool contains(const key_type &key) const { return find(key) != end(); }

  void erase(iterator pos) {
    NodePtr z = pos.get_node();
    if (!z) return;

    NodePtr y = z;
    NodePtr x = nullptr;
    Color y_original_color = y->color;

    if (!z->left) {
      x = z->right;
      transplant(z, z->right);
    } else if (!z->right) {
      x = z->left;
      transplant(z, z->left);
    } else {
      y = min(z->right);
      y_original_color = y->color;
      x = y->right;
      if (y->parent.lock() != z) {
        transplant(y, y->right);
        y->right = z->right;
        if (y->right) y->right->parent = y;
      }
      transplant(z, y);
      y->left = z->left;
      if (y->left) y->left->parent = y;
      y->color = z->color;
    }
    --size_;
    if (y_original_color == BLACK && x) fix_erase(x);
  }

  void clear() {
    clear_node(root_);
    root_ = nullptr;
    size_ = 0;
  }

 private:
  NodePtr root_ = nullptr;
  size_type size_ = 0;
  Compare comp;
  void clear_node(NodePtr node) {
    if (!node) return;
    clear_node(node->left);
    clear_node(node->right);
    node->left = nullptr;
    node->right = nullptr;
    node->parent.reset();
  }
  NodePtr min(NodePtr n) const {
    while (n && n->left) n = n->left;
    return n;
  }

  NodePtr max(NodePtr n) const {
    while (n && n->right) n = n->right;
    return n;
  }

  NodePtr copy_tree(NodePtr node, NodePtr parent) {
    if (!node) return nullptr;
    NodePtr new_node = std::make_shared<Node>(node->data);
    new_node->color = node->color;
    new_node->parent = parent;
    new_node->left = copy_tree(node->left, new_node);
    new_node->right = copy_tree(node->right, new_node);
    return new_node;
  }

  void rotate_left(NodePtr x) {
    NodePtr y = x->right;
    x->right = y->left;
    if (y->left) y->left->parent = x;
    y->parent = x->parent;
    if (auto xp = x->parent.lock()) {
      if (xp->left == x)
        xp->left = y;
      else
        xp->right = y;
    } else {
      root_ = y;
    }
    y->left = x;
    x->parent = y;
  }

  void rotate_right(NodePtr x) {
    NodePtr y = x->left;
    x->left = y->right;
    if (y->right) y->right->parent = x;
    y->parent = x->parent;
    if (auto xp = x->parent.lock()) {
      if (xp->right == x)
        xp->right = y;
      else
        xp->left = y;
    } else {
      root_ = y;
    }
    y->right = x;
    x->parent = y;
  }

  void fix_insert(NodePtr z) {
    while (auto p = z->parent.lock()) {
      if (p->color == BLACK) break;
      auto g = p->parent.lock();
      if (!g) break;
      if (p == g->left) {
        NodePtr u = g->right;
        if (u && u->color == RED) {
          p->color = BLACK;
          u->color = BLACK;
          g->color = RED;
          z = g;
        } else {
          if (z == p->right) {
            z = p;
            rotate_left(z);
            p = z->parent.lock();
          }
          if (p) p->color = BLACK;
          g->color = RED;
          rotate_right(g);
        }
      } else {
        NodePtr u = g->left;
        if (u && u->color == RED) {
          p->color = BLACK;
          u->color = BLACK;
          g->color = RED;
          z = g;
        } else {
          if (z == p->left) {
            z = p;
            rotate_right(z);
            p = z->parent.lock();
          }
          if (p) p->color = BLACK;
          g->color = RED;
          rotate_left(g);
        }
      }
    }
    root_->color = BLACK;
  }

  void transplant(NodePtr u, NodePtr v) {
    auto up = u->parent.lock();
    if (!up)
      root_ = v;
    else if (up->left == u)
      up->left = v;
    else
      up->right = v;
    if (v) v->parent = up;
  }

  void fix_erase(NodePtr x) {
    while (x != root_ && get_color(x) == BLACK) {
      auto xp = x->parent.lock();
      if (x == xp->left) {
        NodePtr w = xp->right;
        if (get_color(w) == RED) {
          w->color = BLACK;
          xp->color = RED;
          rotate_left(xp);
          w = xp->right;
        }
        if (get_color(w->left) == BLACK && get_color(w->right) == BLACK) {
          w->color = RED;
          x = xp;
        } else {
          if (get_color(w->right) == BLACK) {
            if (w->left) w->left->color = BLACK;
            w->color = RED;
            rotate_right(w);
            w = xp->right;
          }
          w->color = xp->color;
          xp->color = BLACK;
          if (w->right) w->right->color = BLACK;
          rotate_left(xp);
          x = root_;
        }
      } else {
        NodePtr w = xp->left;
        if (get_color(w) == RED) {
          w->color = BLACK;
          xp->color = RED;
          rotate_right(xp);
          w = xp->left;
        }
        if (get_color(w->right) == BLACK && get_color(w->left) == BLACK) {
          w->color = RED;
          x = xp;
        } else {
          if (get_color(w->left) == BLACK) {
            if (w->right) w->right->color = BLACK;
            w->color = RED;
            rotate_left(w);
            w = xp->left;
          }
          w->color = xp->color;
          xp->color = BLACK;
          if (w->left) w->left->color = BLACK;
          rotate_right(xp);
          x = root_;
        }
      }
    }
    if (x) x->color = BLACK;
  }

  Color get_color(NodePtr n) const { return n ? n->color : BLACK; }

  bool bst_insert(NodePtr node) {
    NodePtr *curr = &root_;
    NodePtr parent = nullptr;
    while (*curr) {
      parent = *curr;
      if (comp(node->data.first, (*curr)->data.first))
        curr = &((*curr)->left);
      else if (comp((*curr)->data.first, node->data.first))
        curr = &((*curr)->right);
      else
        return false;
    }
    *curr = node;
    node->parent = parent;
    ++size_;
    return true;
  }

  void bst_insert_force(NodePtr node) {
    NodePtr *curr = &root_;
    NodePtr parent = nullptr;
    while (*curr) {
      parent = *curr;
      if (comp(node->data.first, (*curr)->data.first))
        curr = &((*curr)->left);
      else
        curr = &((*curr)->right);
    }
    *curr = node;
    node->parent = parent;
    ++size_;
  }
};

}  // namespace s21

#endif  // S21_CONTAINERS_BINARYTREE_H
